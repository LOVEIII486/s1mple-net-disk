#include "utils.h"
#include "command.h"
#include "cli_network.h"
#include "cli_transfile.h"
#include "cli_handler.h"
#include "cli_auth.h"

#define TEST

int main(int argc, char *argv[])
{

#ifndef TEST
    if (argc != 3)
    {
        PRINT_INFO("Usage: %s <server_ip> <server_port>", argv[0]);
        return 1;
    }
    const char *server_ip = argv[1];
    int server_port = atoi(argv[2]);
#else
    const char *server_ip = "127.0.0.1";
    int server_port = 8080;
#endif

    chdir("./storage");

    int socket_fd = initClientTcp(server_ip, server_port);

    UserInfo_t user;
    Tunnel_t tunnel;
    int tunnel_fd = -1;
    if (authMenu(socket_fd, &user) == 0)
    {
        tunnel_fd = connectTunnel(socket_fd, &tunnel);
        handleCommand(&user, socket_fd, tunnel_fd);
    }

    closeClientTcp(socket_fd);
    if (tunnel_fd != -1)
    {
        closeClientTcp(tunnel_fd);
    }
    PRINT_INFO("Bye!");

    return 0;
}