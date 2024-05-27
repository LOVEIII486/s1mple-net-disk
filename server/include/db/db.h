#ifndef __DB_H
#define __DB_H

#include "utils.h"
#include "network.h"
#include <mysql/mysql.h>

/**
 * @brief 初始化数据库连接
 * 
 * @param config 服务器配置信息，用于设置数据库连接参数
 * @return MYSQL* 返回一个指向MYSQL结构体的指针，表示成功创建的数据库连接
 */
MYSQL *initDB(const ServerConfig_t *config);
void closeDB(MYSQL *conn);
void exitError(MYSQL *conn);
void recvuser(UserInfo_t *user, Client_t *cli);

void selectUsers(MYSQL *conn);

MYSQL_RES *excutesql(const char *sel, MYSQL *conn);
#endif /* __DB_H */