#ifndef __USER_H
#define __USER_H

#include "utils.h"
#include "network.h"
#include <mysql/mysql.h>
#include "db.h"

int recvuser(UserInfo_t *user, Client_t *cli);

int insertUsers(MYSQL *conn, UserInfo_t *user);

void inserthome(MYSQL *conn, Client_t *cli);

int authUser(MYSQL *conn, UserInfo_t *user);
#endif /* __USER_H */