#include "db/user.h"
#include <sys/stat.h>
#include <sys/random.h>
#include <crypt.h>

void recvuser(UserInfo_t *user, Client_t *cli)
{
    recvAll(cli->socket_fd, user, sizeof(UserInfo_t), 0);
    PRINT_INFO("username = %s userpass = %s", user->name, user->password);
    // 更新当前路径并创建对应目录
    mkdir(user->name, 0777);
    strcpy(cli->cur_path, user->name);
}

void generateSalt(char *salt, size_t length)
{
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    size_t charsetSize = sizeof(charset) - 1;

    unsigned char randBytes[length];
    if (getrandom(randBytes, length, 0) == -1)
    {
        perror("getrandom");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < length; ++i)
    {
        salt[i] = charset[randBytes[i] % charsetSize];
    }
    salt[length] = '\0';
}

void insertUsers(MYSQL *conn, UserInfo_t *user)
{
    char queries[512] = {0};
    char salt[9] = {0}; // 这里必须是9
    generateSalt(salt, 8);
    char std_salt[13] = {0};
    sprintf(std_salt, "$5$%s$", salt);
    char *encrypted = crypt(user->password, std_salt);
    if (encrypted == NULL)
    {
        perror("计算失败 \n");
        return;
    }
    sprintf(queries, "insert into users (username, password_hash, salt) values ( '%.50s', '%s', '%s' )", user->name, encrypted, std_salt);
    PRINT_INFO("queries = %s", queries);
    mysql_query(conn, queries);
}
