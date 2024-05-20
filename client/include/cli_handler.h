#ifndef __CLI_HANDLER_H
#define __CLI_HANDLER_H

#include "cli_utils.h"
#include "cli_command.h"
#include "cli_transfile.h"
#include <sys/epoll.h>
#include <sys/socket.h>

int epollAdd(int epoll_fd, int add_fd);
int epollDel(int epoll_fd, int del_fd);
void handleCommand(void *arg);

#endif /* __CLI_HANDLER_H */
