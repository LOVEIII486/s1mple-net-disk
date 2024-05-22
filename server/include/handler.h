#ifndef __HANDLER_H
#define __HANDLER_H

#include "utils.h"
#include "command.h"
#include "thread_pool.h"
#include "network.h"
#include "transfile.h"

void handleCommand(ThreadPool_t *pool, Client_t *client);

#endif /* __HANDLE_H */
