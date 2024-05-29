#include "handler/handler.h"
#include "logger.h"

#include <sys/socket.h>
#include <sys/time.h>

static void set_socket_timeout(int sockfd, int timeout_sec, int timeout_usec)
{
    struct timeval timeout;
    timeout.tv_sec = timeout_sec;
    timeout.tv_usec = timeout_usec;

    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0)
    {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }
}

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
        free(cmd);
        return -1;
    }
    if (bytes_received == 0)
    {
        PRINT_INFO("Client disconnected");
        LOG_INFO("handleCommand", "Client disconnected");
        free(cmd);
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
        // 在此构造一个file_info结构体作为参数传入,传入client结构体而不是cmd结构体
        submitTask(pool, clientDownloadFile, (void *)client);
    }
    else if (cmd->type == CMD_UPLOAD)
    {
        PRINT_INFO("recvfile from client");
        // 在此构造一个file_info结构体作为参数传入
        submitTask(pool, clientUploadFile, (void *)client);
    }
    else
    {
        Response_t resp;
        memset(&resp, 0, sizeof(Response_t));
        switch (cmd->type)
        {
        case CMD_QUIT:
            // PRINT_INFO("quit");
            // sleep(1);
            closeConnection(client);
            resp.if_success = true;
            break;
        case CMD_LS:
            lsCmd(&resp, client, conn);
            break;
        case CMD_LL:
            llCmd(&resp, client, conn);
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

    free(cmd);
    return 0;
}

int handleUser(Client_t *client, MYSQL *conn)
{
    Response_t resp;
    memset(&resp, 0, sizeof(Response_t));

    // 创建用户
    UserInfo_t user;

    // 超时断开
    if (recvuser(&user, client) == -1)
    {
        resp.if_success = false;
        sendAll(client->socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
        return -1;
    }

    if (user.if_login)
    {
        int ret_auth = authUser(conn, &user);
        // -1 验证失败：找不到对应用户、密码错误
        if (ret_auth == -1 || ret_auth == -2)
        {
            resp.if_success = false;
            sendAll(client->socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
            return -1;
        }
        memcpy(&client->user_info, &user, sizeof(UserInfo_t));
    }
    else
    {
        int ret_insert = insertUsers(conn, &user);
        // -2 注册失败
        if (ret_insert != 0)
        {
            resp.if_success = false;
            sendAll(client->socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);
            return -2;
        }
        memcpy(&client->user_info, &user, sizeof(UserInfo_t));
        inserthome(conn, client);
    }

    resp.if_success = true;
    sendAll(client->socket_fd, &resp, sizeof(Response_t) - sizeof(char *), 0);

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
                        // 设置超时时间为15s
                        set_socket_timeout(client_list->clients[n].socket_fd, 15, 0);

                        if (handleUser(&client_list->clients[n], conn) == 0)
                        {
                            // 发送新的隧道连接，现在默认发送第一个隧道
                            sendAll(client_list->clients[n].socket_fd, &cluster->tunnel[0], sizeof(Tunnel_t), 0);
                            // 接收隧道连接
                            acceptTunnelConnection(&cluster->tunnel[0], &client_list->clients[n]);
                            epollAdd(epoll_fd, client_list->clients[n].socket_fd);
                        }
                        else
                        {
                            // closeConnection(&client_list->clients[n]);
                        }

                        break;
                    }
                }
            }
            else if (cfd == STDIN_FILENO) // 接收服务端输入指令
            {
                char input[256];
                if (fgets(input, sizeof(input), stdin) != NULL)
                {
                    // 去除换行符
                    size_t len = strlen(input);
                    if (len > 0 && input[len - 1] == '\n')
                    {
                        input[len - 1] = '\0';
                    }

                    if (strcmp(input, "shutdown") == 0)
                    {
                        PRINT_INFO("Server shutting down...");
                        LOG_INFO("Handler", "Server shutting down...");
                        return;
                    }
                    else
                    {
                        PRINT_INFO("Invalid command! %s", input);
                    }
                }
                else
                {
                    perror("Error reading input");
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
    }
}
