#include "cli_utils.h"
#include "cli_network.h"
#include "transfer_file.h"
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

    int socket_fd = initClientTcp(server_ip, server_port);
    if (socket_fd == -1)
    {
        PRINT_INFO("Failed to connect to server %s:%s\n", server_ip, server_port);
        return 1;
    }

    uploadFile(socket_fd, "./file1", "./file1");
    sleep(1);
    downloadFile(socket_fd,"./file2");

    while (1)
    {
        handleCommand();
    }

    return 0;
}