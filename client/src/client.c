#include "cli_utils.h"
#include "cli_network.h"
#include "command.h"

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        PRINT_INFO("Usage: %s <server_ip> <server_port>", argv[0]);
        return 1;
    }

    const char *server_ip = argv[1];
    const char *server_port = argv[2];
    if (!initClientTcp(server_ip, server_port))
    {
        PRINT_INFO("Failed to connect to server %s:%s\n", server_ip, server_port);
        return 1;
    }

    

    return 0;
}