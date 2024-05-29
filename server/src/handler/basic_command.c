#include "handler/basic_command.h"
#include "ds/path_stack.h"
#include "db/file.h"

#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

// 在字符串前面拼接指定字符串的函数
static void prependString(char *original, const char *toPrepend)
{
    if (toPrepend == NULL)
    {
        return;
    }
    size_t original_len = strlen(original);
    size_t toPrepend_len = strlen(toPrepend);

    // 将原始字符串右移，腾出空间来插入要拼接的字符串
    memmove(original + toPrepend_len, original, original_len + 1);

    // 将要拼接的字符串复制到原始字符串的开头
    memcpy(original, toPrepend, toPrepend_len);
}

static char *file_type_to_str(mode_t mode, char *filename, char *str)
{
    switch (mode & __S_IFMT)
    {
    case __S_IFDIR:
        snprintf(str, 1024, "%s/", filename);
        break; // 目录
    case __S_IFLNK:
        snprintf(str, 1024, "%s@", filename);
        break; // 符号链接
    case __S_IFREG:
        if (mode & S_IXUSR)
            snprintf(str, 1024, "%s*", filename);
        else
            snprintf(str, 1024, "%s", filename);
        break; // 常规文件
    default:
        snprintf(str, 1024, "%s", filename);
        break;
    }
    return str;
}

static char *time_to_str(time_t mtime, char str[12])
{
    const char *month[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    struct tm *time = localtime(&mtime);
    sprintf(str, "%s %02d %02d:%02d", month[time->tm_mon], time->tm_mday, time->tm_hour, time->tm_min);
    return str;
}

int lsCmd(Response_t *resp, Client_t *cli, MYSQL *conn)
{
    char cur_path[256] = {0};
    strcpy(cur_path, cli->cur_path);

    char sql_select[512] = {0};
    size_t capacity = 1024; // 初始容量，按需扩展
    resp->resp = (char *)calloc(1, capacity);
    if (resp->resp == NULL)
    {
        PRINT_ERROR("calloc resp");
        return -1;
    }

    MYSQL_RES *result = NULL;
    MYSQL_ROW row;
    // 获取用户id
    sprintf(sql_select, "select user_id from users where username = '%s'", cli->user_info.name);
    PRINT_DEBUG("sql = %s", sql_select);

    // PRINT_DEBUG("before sql cur_path = %s; len: %ld ", cli->cur_path, sizeof(cli->cur_path));
    result = excutesql(sql_select, conn);
    // PRINT_DEBUG("after sql cur_path = %s; len: %ld ", cli->cur_path, sizeof(cli->cur_path));

    row = mysql_fetch_row(result);
    int user_id = atoi(row[0]);
    mysql_free_result(result);

    // 获取父目录id
    memset(sql_select, 0, sizeof(sql_select));
    sprintf(sql_select, "select file_id from files where file_path = '%s'", cur_path);
    result = excutesql(sql_select, conn);

    row = mysql_fetch_row(result);
    int parent_id = atoi(row[0]);
    mysql_free_result(result);

    // 查询当前目录的所有文件
    memset(sql_select, 0, sizeof(sql_select));
    sprintf(sql_select, "select file_name, file_type from files where parent_id = %d and is_del = 0 and user_id = %d", parent_id, user_id);
    result = excutesql(sql_select, conn);
    if (result == NULL)
    {
        exitError(conn);
    }

    // 后期记得改成用row进行判空处理
    //  判空处理
    while ((row = mysql_fetch_row(result)))
    {
        if (strcmp(row[1], "dir") == 0)
        {
            strcat(resp->resp, "\033[1m\033[34m");
            strcat(resp->resp, row[0]);
            strcat(resp->resp, "/\t\033[0m");
        }
        else if (strcmp(row[1], "file") == 0)
        {
            strcat(resp->resp, "\033[37m");
            strcat(resp->resp, row[0]);
            strcat(resp->resp, "\t\033[0m");
        }
    }

    mysql_free_result(result);
    resp->if_success = true;
    resp->resp_len = strlen(resp->resp); // 重新计算长度

    strcpy(cli->cur_path, cur_path);
    // PRINT_INFO("clipath = %s", cli->cur_path);

    return 0;
}

int llCmd(Response_t *resp, Client_t *cli)
{
    DIR *dirp = opendir(cli->cur_path);
    if (dirp == NULL)
    {
        PRINT_ERROR("opendir");
        return -1;
    }

    struct dirent *pdirent;
    size_t capacity = 2048; // 初始容量，按需扩展
    resp->resp = (char *)malloc(capacity);
    if (resp->resp == NULL)
    {
        PRINT_ERROR("malloc resp");
        closedir(dirp);
        return -1;
    }
    resp->resp[0] = '\0'; // 初始化为空字符串

    while ((pdirent = readdir(dirp)) != NULL)
    {
        if (strcmp(pdirent->d_name, ".") != 0 && strcmp(pdirent->d_name, "..") != 0)
        {
            char path[1024];
            snprintf(path, sizeof(path), "%s/%s", cli->cur_path, pdirent->d_name);

            struct stat statbuf;
            if (stat(path, &statbuf) == -1)
            {
                PRINT_ERROR("stat");
                closedir(dirp);
                free(resp->resp);
                return -1;
            }

            char time_str[20];
            time_to_str(statbuf.st_ctime, time_str);

            char file_name_with_type[1024];
            file_type_to_str(statbuf.st_mode, pdirent->d_name, file_name_with_type);

            char type[10] = {0};
            switch (statbuf.st_mode & __S_IFMT)
            {
            case __S_IFDIR:
                strcpy(type, "dir");
                break;
            case __S_IFLNK:
                strcpy(type, "link");
                break;
            case __S_IFREG:
                strcpy(type, "file");
                break;
            default:
                strcpy(type, "unknown");
                break;
            }

            char line[2048];
            int line_len = snprintf(line, sizeof(line), "%s\t %6.2lfK %s %s\n",
                                    type,
                                    (double)statbuf.st_size / 1024,
                                    time_str,
                                    file_name_with_type);

            if (line_len < 0 || line_len >= sizeof(line))
            {
                PRINT_ERROR("snprintf line");
                closedir(dirp);
                free(resp->resp);
                return -1;
            }

            if (strlen(resp->resp) + line_len >= capacity)
            {
                capacity *= 2;
                char *new_resp = (char *)realloc(resp->resp, capacity);
                if (new_resp == NULL)
                {
                    PRINT_ERROR("realloc resp");
                    closedir(dirp);
                    free(resp->resp);
                    return -1;
                }
                resp->resp = new_resp;
            }

            strcat(resp->resp, line);
        }
    }

    closedir(dirp);

    resp->if_success = true;
    resp->resp_len = strlen(resp->resp); // 重新计算长度

    return 0;
}

int cdCmd(Response_t *resp, char *dir_path, Client_t *cli, MYSQL *conn)
{
    char *p_curr_path;
    char *p_cli_path;
    char str_cpy[256] = {0};
    strcpy(str_cpy, dir_path);
    p_cli_path = strtok(str_cpy, "/");
    if (!strcmp(p_cli_path, ".."))
    {
        Stack *stack = stack_create();
        p_curr_path = strtok(cli->cur_path, "/");
        while (p_curr_path)
        {
            stack_push(stack, p_curr_path);
            p_curr_path = strtok(NULL, "/");
        }
        p_cli_path = strtok(dir_path, "/");
        while (p_cli_path)
        {
            if (!strcmp(p_cli_path, ".."))
            {
                stack_pop(stack);
                p_cli_path = strtok(NULL, "/");
            }
            else
            {
                stack_push(stack, p_cli_path);
                p_cli_path = strtok(NULL, "/");
            }
        }
        char dest[256] = {0};
        while (1)
        {
            prependString(dest, "/");
            if (is_empty(stack))
            {
                break;
            }
            char *tmp = stack_pop(stack);
            prependString(dest, tmp);
        }
        stack_destroy(stack);
        strcpy(cli->cur_path, dest);
        strcpy(resp->pwd, dest);
    }
    else if (!strcmp(p_cli_path, "."))
    {
        while (p_cli_path)
        {
            strcat(cli->cur_path, "/");
            p_cli_path = strtok(NULL, "/");
            strcat(cli->cur_path, p_cli_path);
        }
        strcpy(resp->pwd, cli->cur_path);
    }
    else
    {
        // 判断路径是否存在
        MYSQL_RES *result = NULL;
        MYSQL_ROW row;
        char sql_select[512] = {0};
        // 获取用户id
        sprintf(sql_select, "select user_id from users where username = '%s'", cli->user_info.name);
        result = excutesql(sql_select, conn);
        row = mysql_fetch_row(result);
        int user_id = atoi(row[0]);

        char sql[512] = {0};
        sprintf(sql, "select is_del from files where file_path = '%s%s/' and file_type = 1 and user_id = %d", cli->cur_path, dir_path, user_id);
        puts(sql);
        result = excutesql(sql, conn);
        memset(&row, 0, sizeof(MYSQL_ROW));
        row = mysql_fetch_row(result);
        if (row == NULL)
        {
            char *res = (char *)calloc(128, 1);
            strcpy(res, "path is not exit!");
            resp->resp = res;
            return -1;
        }

        // 虽然路径存在但已经删除
        int is_del = atoi(row[0]);
        if (is_del)
            return -1;
        strcat(cli->cur_path, dir_path);
        strcat(cli->cur_path, "/");
        strcpy(resp->pwd, cli->cur_path);
    }
    // 做两次strtok是因为存的当前路径开头以“/”开头
    resp->if_success = true;
    return 0;
}

int pwdCmd(Response_t *resp, Client_t *cli)
{
    strcpy(resp->pwd, cli->cur_path);
    resp->if_success = true;
    return 0;
}

int removeCmd(Response_t *resp, Command_t *cmd, Client_t *cli, MYSQL *conn)
{
    char sql_select[512] = {0};
    char sql_update[512] = {0};
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;

    sprintf(sql_select, "select file_id from files where file_name = '%s'", cmd->arg1);
    puts(sql_select);
    result = excutesql(sql_select, conn);
    memset(&row, 0, sizeof(MYSQL_ROW));
    row = mysql_fetch_row(result);
    if (row == NULL)
    {

        char *res = (char *)calloc(128, 1);
        strcpy(res, "path is not exit!");
        puts(res);
        resp->resp = res;
        return 0;
    }

    sprintf(sql_update, "update files set is_del = 1 where file_name = '%s'", cmd->arg1);
    excutesql(sql_update, conn);
    resp->if_success = true;
    return 0;
}

int mkdirCmd(Response_t *resp, char *dir_name, Client_t *cli, MYSQL *conn)
{
    insertfiles(cli, conn, dir_name, 1, 0, NULL);
    resp->if_success = true;
    return 0;
}
