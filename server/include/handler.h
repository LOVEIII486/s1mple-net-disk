#ifndef __HANDLER_H
#define __HANDLER_H

#include "utils.h"
#include "command.h"
#include "thread_pool.h"
#include "network.h"
#include "transfile.h"
#include "epoll.h"
#include "basic_command.h"

int handleCommand(ThreadPool_t *pool, Client_t *client);
void handleEpollEvent(int epoll_fd, ThreadPool_t *pool, Server_t *server, ClientList_t *client_list);

#endif /* __HANDLE_H */
