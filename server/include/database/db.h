#ifndef __DB_H
#define __DB_H

#include "utils.h"
#include <mysql/mysql.h>

void initDB(MYSQL *conn, const ServerConfig_t *config);
void closeDB(MYSQL *conn);
void insertUsers(MYSQL *conn);
void exitError(MYSQL *conn);

#endif /* __DB_H */
