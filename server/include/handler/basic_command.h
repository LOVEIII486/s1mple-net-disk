#ifndef __BASIC_COMMAND_H
#define __BASIC_COMMAND_H

#include "network.h"
#include "utils.h"
#include "handler/command.h"

typedef struct
{
    bool if_success;
    char pwd[MAX_PATH_LEN];
    char msg[512];
} Response_t;

void mkdirCmd(Response_t *resp, char *dirname, Client_t cli);
void pwdCmd(Response_t *resp, Client_t cli);
void cdCmd(Response_t *resp, char *dirpath, Client_t *cli);
void lsCmd(Response_t *resp, Client_t cli);
void removeCmd(Response_t *resp, Command_t *cmd, Client_t cli);

#endif /* __BASIC_COMMAND_H */