#include "handler/handler.h"
#include "logger.h"

#include <sys/socket.h>

int handleCommand(ThreadPool_t *pool, Client_t *client, MYSQL *conn)
{

    Command_t *cmd = CALLOC(Command_t, 1); // 接收客户端发送的命令
    int bytes_received;
    // 设置MSG_NOSIGNAL避免客户端断开导致服务端结束，设置MSG_WAITALL确保完整接收到了指令结构体
    bytes_received = recvAll(client->socket_fd, cmd, sizeof(Command_t), MSG_NOSIGNAL);
    if (bytes_received < 0)
    {
        PRINT_ERROR("Error in recv");
        LOG_WARNING("handleCommand", "Error in recv");
        return -1;
    }
    if (bytes_received == 0)
    {
        PRINT_INFO("Client disconnected");
        LOG_INFO("handleCommand", "Client disconnected");
        return -1;
    }

    // 设置命令结构体里用于记录对应客户端socket_fd，要放在recv后面
    cmd->client_fd = client->socket_fd;

    PRINT_DEBUG("Received command from client: %s %s %s",
                cmd->name, cmd->arg1, cmd->arg2);
    LOG_DEBUG("Handler", "Received command from client: %s %s %s",
              cmd->name, cmd->arg1, cmd->arg2);

    if (cmd->type == CMD_DOWNLOAD)
    {
        PRINT_INFO("sendfile to client");
        // 在此构造一个file_info结构体作为参数传入
        submitTask(pool, sendFile, (void *)cmd);
    }
    else if (cmd->type == CMD_UPLOAD)
    {
        PRINT_INFO("recvfile from client");
        // 在此构造一个file_info结构体作为参数传入
        submitTask(pool, recvFile, (void *)cmd);
    }
    else
    {
        Response_t resp;
        memset(&resp, 0, sizeof(Response_t));
        switch (cmd->type)
        {
        case CMD_LOGIN:
            printf("Executing login command.\n");
            break;
        case CMD_QUIT:
            closeConnection(client);
            break;
        case CMD_LS:
            lsCmd(&resp, client, conn);
            break;
        case CMD_LL:
            llCmd(&resp, client);
            break;
        case CMD_CD:
            cdCmd(&resp, cmd->arg1, client, conn);
            break;
        case CMD_PWD:
            pwdCmd(&resp, client);
            break;
        case CMD_REMOVE:
            removeCmd(&resp, cmd, client, conn);
            break;
        case CMD_MV:
            printf("Executing mv command with argument: %s\n", cmd->arg1);
            break;
        case CMD_MKDIR:
            mkdirCmd(&resp, cmd->arg1, client, conn);
            break;
        default:
            PRINT_INFO("invalid command, how can client send that?!");
            resp.if_success = false;
            break;
        }
        // 分别发送response结构体的固定部分和可变大小部分
        sendAll(cmd->client_fd, &resp, sizeof(resp) - sizeof(char *), 0);
        sendAll(cmd->client_fd, resp.resp, resp.resp_len, 0);
        LOG_DEBUG("Handler", "resp.if_success = %d", resp.if_success);
        // 发送完信息后记得释放可变长度的结构体成员
        if (resp.resp != NULL)
        {
            free(resp.resp);
            resp.resp = NULL;
        }
    }
    return 0;
}

void handleEpollEvent(ServerCluster_t *cluster, Server_t *server, ClientList_t *client_list, MYSQL *conn, ThreadPool_t *pool)
{
    int epoll_fd = epoll_create(1);
    epollAdd(epoll_fd, server->socket_fd);
    epollAdd(epoll_fd, STDIN_FILENO);

    int tunnel_epoll_fd = epoll_create(1);
    for (int i = 0; i < cluster->tunnel_count; i++)
    {
        epollAdd(tunnel_epoll_fd, cluster->tunnel->socket_fd);
    }

    while (1)
    {
        struct epoll_event events[5];
        int event_num = epoll_wait(epoll_fd, events, 5, 10);
        for (int i = 0; i < event_num; i++)
        {
            int cfd = events[i].data.fd;  // 就绪fd
            if (cfd == server->socket_fd) // 接收新连接
            {
                for (int n = 0; n < server->max_connections; n++)
                {
                    // 找到一个空的客户端结构体接收连接
                    if (client_list->clients[n].socket_fd == -1)
                    {
                        // 接收新连接
                        acceptConnection(server, &client_list->clients[n]);

                        // 创建用户
                        UserInfo_t user;
                        recvuser(&user, &client_list->clients[n]);
                        memcpy(&client_list->clients[n].user_info, &user, sizeof(UserInfo_t));
                        insertUsers(conn, &user);
                        inserthome(conn, &client_list->clients[n]);

                        // 发送新的隧道连接，现在默认发送第一个隧道
                        Response_t resp;
                        memset(&resp, 0, sizeof(Response_t));
                        resp.if_success = true;
                        sendAll(client_list->clients[n].socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
                        sendAll(client_list->clients[n].socket_fd, &cluster->tunnel[0], sizeof(cluster->tunnel[0]), 0);

                        epollAdd(epoll_fd, client_list->clients[n].socket_fd);
                        break;
                    }
                }
            }
            else if (cfd == STDIN_FILENO) // 接收服务端输入指令
            {
                char input[256];
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0'; // 移除换行符
                if (strcmp(input, "shutdown") == 0)
                {
                    PRINT_INFO("Server shutting down...");
                    LOG_INFO("Handler", "Server shutting down...");
                    return;
                }
                else
                {
                    PRINT_INFO("Invalid command!");
                }
            }
            else // 说明有客户端的socket就绪
            {
                for (int n = 0; n < server->max_connections; n++)
                {
                    // 找到对应的客户端信息结构体
                    if (cfd == client_list->clients[n].socket_fd)
                    {
                        if (handleCommand(pool, &client_list->clients[n], conn) != 0)
                        {
                            epollDel(epoll_fd, cfd);
                            closeConnection(&client_list->clients[n]);
                        }
                        break;
                    }
                }
            }
        }

        struct epoll_event tunnel_events[5];
        int tunnel_event_num = epoll_wait(tunnel_epoll_fd, tunnel_events, 5, 10);
        for (int i = 0; i < tunnel_event_num; i++)
        {
            int tfd = tunnel_events[i].data.fd;
            /* for (int i = 0; i < cluster->tunnel_count; i++)
            {
                // 隧道就绪
                if (tfd == cluster->tunnel[i].socket_fd)
                {
                    for (int n = 0; n < server->max_connections; n++)
                    {
                        // 找到一个空的客户端结构体接收连接
                        if (client_list->clients[n].socket_fd == -1)
                        {
                            acceptConnection(&cluster->tunnel[i], &client_list->clients[n]);
                            break;
                        }
                    }
                }
            } */

            // 隧道就绪，目前暂定只是用第一个隧道
            if (tfd == cluster->tunnel[0].socket_fd)
            {
                for (int n = 0; n < server->max_connections; n++)
                {
                    // 找到一个空的客户端结构体接收连接
                    if (client_list->clients[n].socket_fd == -1)
                    {
                        acceptConnection(&cluster->tunnel[i], &client_list->clients[n]);
                        break;
                    }
                }
            }
            else // 说明有客户端的socket就绪
            {
                for (int n = 0; n < server->max_connections; n++)
                {
                    // 找到对应的客户端信息结构体
                    if (tfd == client_list->clients[n].socket_fd)
                    {
                        if (handleCommand(pool, &client_list->clients[n], conn) != 0)
                        {
                            epollDel(epoll_fd, tfd);
                            closeConnection(&client_list->clients[n]);
                        }
                        break;
                    }
                }
            }
        }
    }
}
