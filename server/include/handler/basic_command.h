#ifndef __BASIC_COMMAND_H
#define __BASIC_COMMAND_H

#include "network.h"
#include "utils.h"
#include "handler/command.h"
#include "db/db.h"

typedef struct
{
    bool if_success;
    char pwd[MAX_PATH_LEN];
    int resp_len;
    char *resp;
} Response_t;

int lsCmd(Response_t *resp, Client_t *cli, MYSQL *conn);
int llCmd(Response_t *resp, Client_t *cli, MYSQL *conn);

/**
 * @brief 
 * @todo 解决cd后无参数会导致服务端崩溃的问题，至少是报错而不是直接服务端崩溃
 * 
 * @param resp 
 * @param dir_path 
 * @param cli 
 * @return int 
 */
int cdCmd(Response_t *resp, char *dir_path, Client_t *cli, MYSQL *conn);
int pwdCmd(Response_t *resp, Client_t *cli);
/**
 * @brief 
 * @todo 分离rmdir和rm 文件？还是在remove内部去做判断
 * 
 * @param resp 
 * @param cmd 
 * @param cli 
 * @return int 
 */
int removeCmd(Response_t *resp, Command_t *cmd, Client_t *cli,  MYSQL *conn);
int mkdirCmd(Response_t *resp, char *dir_name, Client_t *cli, MYSQL *conn);

#endif /* __BASIC_COMMAND_H */