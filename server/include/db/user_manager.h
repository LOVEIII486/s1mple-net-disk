#ifndef __USER_MANAGER_H
#define __USER_MANAGER_H

#include "utils.h"
#include "network.h"

typedef struct
{
    char pwd[MAX_PATH_LEN];
    char name[256];
    char password[256];
} UserInfo_t;

void recvuser(UserInfo_t *user, Client_t *cli);

#endif /* __USER_MANAGER_H */
