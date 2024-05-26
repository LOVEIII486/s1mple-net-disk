#ifndef __USER_H
#define __USER_H

#include "utils.h"
#include "network.h"
#include <mysql/mysql.h>

void recvuser(UserInfo_t *user, Client_t *cli);
void insertUsers(MYSQL *conn, UserInfo_t *user);

#endif /* __USER_H */