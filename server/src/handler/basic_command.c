#include "handler/basic_command.h"
#include "ds/path_stack.h"
#include <sys/mman.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "utils.h"
#include <dirent.h>

void mkdirCmd(Response_t *resp, char *dirname, Client_t cli)
{
    mode_t mode = 0777;

    char des_path[256];
    // 错误处理
    strcpy(des_path, cli.cur_path);
    // 错误处理
    strcat(des_path, "/");
    strcat(des_path, dirname);
    int ret = mkdir(des_path, mode);
    if (ret == -1)
    {
        perror("mkdir");
        // strcpy(resp->msg, "dir is already exited!");
        return;
    }
    mkdir(des_path, mode);
    resp->if_success = 1;
    strcpy(resp->pwd, cli.cur_path);
}

void pwdCmd(Response_t *resp, Client_t cli)
{
    resp->if_success = 1;
    strcpy(resp->pwd, cli.cur_path);
}

void lsCmd(Response_t *resp, Client_t cli)
{
    DIR *dirp = opendir(cli.cur_path);
    if (dirp == NULL)
    {
        perror("opendir");
        return;
    }
    // dirent结构体指针，用于存放目录项信息
    struct dirent *pdirent;
    // 读取目录中的每个目录项
    while ((pdirent = readdir(dirp)) != NULL)
    {
        if (strcmp(pdirent->d_name, ".") != 0 && strcmp(pdirent->d_name, "..") != 0)
        {
            strcat(resp->msg, pdirent->d_name);
            strcat(resp->msg, "\t");
        }
    }
    resp->if_success = 1;
}

// 在字符串前面拼接指定字符串的函数
void prependString(char *original, const char *toPrepend)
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
// 未做路径不存在情况的处理，因为现在的路径和后期数据库的路径可能处理方式不同
void cdCmd(Response_t *resp, char *dirpath, Client_t *cli)
{
    char *p_curr_path;
    char *p_cli_path;
    p_cli_path = strtok(dirpath, "/");
    puts(p_cli_path);
    if (!strcmp(p_cli_path, ".."))
    {
        Stack *stack = stack_create();
        p_curr_path = strtok(cli->cur_path, "/");
        while (p_curr_path)
        {
            stack_push(stack, p_curr_path);
            p_curr_path = strtok(NULL, "/");
        }
        p_cli_path = strtok(dirpath, "/");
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
            char *tmp = stack_pop(stack);
            prependString(dest, tmp);
            if (is_empty(stack))
                break;
            prependString(dest, "/");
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
        strcat(cli->cur_path, "/");
        strcat(cli->cur_path, dirpath);
        strcpy(resp->pwd, cli->cur_path);
    }
    // 做两次strtok是因为存的当前路径开头以“/”开头
    resp->if_success = 1;
}

void removeCmd(Response_t *resp, Command_t *cmd, Client_t cli)
{
    char path[128] = "rmdir -r ";
    strcat(path, cli.cur_path);
    strcat(path, "/");
    strcat(path, cmd->arg1);
    puts(path);
    system(path);
    resp->if_success = 1;
}