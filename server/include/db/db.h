#ifndef __DB_H
#define __DB_H

#include "utils.h"
#include <mysql/mysql.h>

MYSQL *initDB(const ServerConfig_t *config);
void closeDB(MYSQL *conn);
void insertUsers(MYSQL *conn);
void exitError(MYSQL *conn);
void selectUsers(MYSQL *conn);

#endif /* __DB_H */
