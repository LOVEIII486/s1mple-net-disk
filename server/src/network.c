#include "network.h"
#include "logger.h"

#include <sys/stat.h>
#include <sys/types.h>

int initServer(Server_t *server, const ServerConfig_t *config)
{
    if (server == NULL)
    {
        PRINT_ERROR("failed to init server");
        LOG_ERROR("initServer", "failed to init server");
        return -1;
    }
    strcpy(server->ip, config->ip);
    server->port = config->port;

    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = inet_addr(config->ip);
    server->addr.sin_port = htons(config->port);
    server->addr_len = sizeof(server->addr);

    server->socket_fd = -1;
    server->max_connections = config->max_connections;

    server->if_reuse = 1;

    chdir(config->storage_path); // 修改工作目录到服务器存储文件的目录

    char cwd[1024];
    LOG_DEBUG("Network", "Current working directory: %s", getcwd(cwd, sizeof(cwd)));

    return 0;
}

int initTcpSocket(Server_t *server)
{
    server->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket_fd == -1)
    {
        LOG_ERROR("Network", "Failed to create new socket");
        return -1;
    }

    if (server->if_reuse)
    {
        setsockopt(server->socket_fd, SOL_SOCKET, SO_REUSEADDR, &server->if_reuse, sizeof(server->if_reuse));
    }

    if (bind(server->socket_fd, (struct sockaddr *)&server->addr, sizeof(server->addr)) == -1)
    {
        LOG_ERROR("Network", "Failed to bind to %s on %d: %s",
                  server->ip, server->port, strerror(errno));
        return -1;
    }

    listen(server->socket_fd, server->max_connections);
    PRINT_INFO("Server %s listening to %d connectios on port %d",
               server->ip, server->max_connections, server->port);
    LOG_INFO("Network", "Server %s listening to %d connectios on port %d",
             server->ip, server->max_connections, server->port);

    return 0;
}

ClientList_t *initClientList(int max_clients)
{
    ClientList_t *client_list = MALLOC(ClientList_t, 1);
    if (client_list == NULL)
    {
        PRINT_ERROR("failed to malloc ClientList");
        return NULL;
    }

    client_list->clients = CALLOC(Client_t, max_clients); // 参数较多，用calloc保险
    if (client_list->clients == NULL)
    {
        PRINT_ERROR("failed to malloc Client");
        free(client_list);
        return NULL;
    }

    for (int i = 0; i < max_clients; i++)
    {
        client_list->clients[i].socket_fd = -1;             // 全部置为-1标记位
        strcpy(client_list->clients[i].user_info.pwd, "."); // 工作目录设为当前路径
    }
    client_list->count = 0;
    client_list->max_clients = max_clients;

    return client_list;
}

void freeClientList(ClientList_t *client_list)
{
    if (client_list != NULL)
    {
        free(client_list->clients);
        free(client_list);
    }
}

int acceptConnection(Server_t *server, Client_t *client)
{
    client->addr_len = sizeof(client->addr);
    client->socket_fd = accept(server->socket_fd, (struct sockaddr *)&client->addr, &client->addr_len);
    if (client->socket_fd == -1)
    {
        PRINT_ERROR("accept failed");
        LOG_ERROR("acceptConnection", "accept failed");
        return -1;
    }

    strcpy(client->ip, inet_ntoa(client->addr.sin_addr));
    client->port = ntohs(client->addr.sin_port);

    client->last_active_time = time(NULL);

    PRINT_INFO("Client connected: %s:%d", client->ip, client->port);
    LOG_INFO("acceptConnection", "Client connected: %s:%d", client->ip, client->port);

    // 更新当前路径并创建对应目录
    mkdir("thb", 0777);
    strcpy(client->cur_path, "thb");

    return 0;
}

void closeConnection(Client_t *client)
{
    close(client->socket_fd);
    client->socket_fd = -1;
    PRINT_INFO("Close connection to %s:%d", client->ip, client->port);
    LOG_INFO("closeConnection", "close connection to %s:%d", client->ip, client->port);
}

void updateActiveTime(Client_t *client)
{
    client->last_active_time = time(NULL);
}