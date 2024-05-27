#ifndef __HANDLER_H
#define __HANDLER_H

#include "utils.h"
#include "handler/command.h"
#include "thread_pool.h"
#include "network.h"
#include "handler/transfile.h"
#include "handler/epoll.h"
#include "handler/basic_command.h"
#include "db/db.h"
#include "db/user.h"

int handleCommand(ThreadPool_t *pool, Client_t *client, MYSQL *conn);
void handleEpollEvent(ServerCluster_t *cluster, Server_t *server, ClientList_t *client_list, MYSQL *conn, ThreadPool_t *pool);

#endif /* __HANDLE_H */
