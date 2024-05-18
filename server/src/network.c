#include "network.h"
#include "logger.h"

int initTcpSocket(int *server_socket_fd, const char *ip, const char *port, int max_connections)
{
    *server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (*server_socket_fd == -1)
    {
        LOG_ERROR("Network", "Failed to create new socket");
        return -1;
    }

    int reuse = 1;
    setsockopt(*server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(port));
    addr.sin_addr.s_addr = inet_addr(ip);

    if (bind(*server_socket_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        LOG_ERROR("Network", "Failed to bind to %s on %s: %s", ip, port, strerror(errno));
        return -1;
    }

    if (listen(*server_socket_fd, max_connections) == -1)
    {
        LOG_ERROR("Network", "Failed to listen on port %s: %s", port, strerror(errno));
        return -1;
    }

    printf("Server %s listening to %d connectios on port %s\n", ip, max_connections, port);
    LOG_INFO("Network", "Server %s listening to %d connectios on port %s", ip, max_connections, port);

    return 0;
}

int acceptConnection(int server_socket_fd, Client_t *client)
{
    client->addr_len = sizeof(client->addr);
    client->socket_fd = accept(server_socket_fd, (struct sockaddr *)&client->addr, &client->addr_len);
    if(client->socket_fd==-1)
    {
        LOG_ERROR("acceptConnection", "accept failed");
    }
}

void updateActiveTime(Client_t *client)
{

    client->last_active_time = time(NULL);
}