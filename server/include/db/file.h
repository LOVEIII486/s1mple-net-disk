#ifndef __FILE_H
#define __FILE_H

#include "db.h"


void insertfiles(Client_t *client, MYSQL *conn, char *file_name, int type, char *hash);
#endif /* __FILE_H */