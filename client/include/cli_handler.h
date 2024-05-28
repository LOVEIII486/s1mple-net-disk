#ifndef __CLI_HANDLER_H
#define __CLI_HANDLER_H

#include "utils.h"
#include "command.h"
#include "cli_transfile.h"
#include "cli_auth.h"

typedef struct
{
    bool if_success;
    char pwd[MAX_PATH_LEN];
    int resp_len;
    char *resp;
} Response_t;

int epollAdd(int epoll_fd, int add_fd);
int epollDel(int epoll_fd, int del_fd);
void handleCommand(UserInfo_t *user, int socket_fd, int tunnel_fd);

#endif /* __CLI_HANDLER_H */
