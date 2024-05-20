#include "command.h"
#include "transfer_file.h"
#include <string.h>
#include <stdio.h>

Command_t parseCommand(const char *input)
{
    Command_t command;
    char cmd[10];

    // 读取参数
    sscanf(input, "%s %255[^\n]", cmd, command.arg);

    if (strcmp(cmd, "ls") == 0)
    {
        command.type = CMD_LS;
    }
    else if (strcmp(cmd, "cd") == 0)
    {
        command.type = CMD_CD;
    }
    else if (strcmp(cmd, "pwd") == 0)
    {
        command.type = CMD_PWD;
    }
    else if (strcmp(cmd, "remove") == 0)
    {
        command.type = CMD_REMOVE;
    }
    else if (strcmp(cmd, "mv") == 0)
    {
        command.type = CMD_MV;
    }
    else if (strcmp(cmd, "mkdir") == 0)
    {
        command.type = CMD_MKDIR;
    }
    else if (strcmp(cmd, "download") == 0)
    {
        command.type = CMD_DOWNLOAD;
    }
    else if (strcmp(cmd, "upload") == 0)
    {
        command.type = CMD_UPLOAD;
    }
    else
    {
        command.type = CMD_INVALID;
    }

    return command;
}

bool isValidCommand(CommandType_t cmd_type)
{
    switch (cmd_type)
    {
    case CMD_LS:
    case CMD_CD:
    case CMD_PWD:
    case CMD_REMOVE:
    case CMD_MV:
    case CMD_MKDIR:
    case CMD_DOWNLOAD:
    case CMD_UPLOAD:
        return true;
    default:
        return false;
    }
}

void handleCommand(int socket_fd)
{
    while (1)
    {
        char input[256];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // 移除换行符
        input[strcspn(input, "\n")] = '\0';

        Command_t command = parseCommand(input);

        if (isValidCommand(command.type))
        {
            send(socket_fd, &command, sizeof(command), 0);
            switch (command.type)
            {
            case CMD_LS:
                printf("Executing ls command.\n");
                break;
            case CMD_CD:
                printf("Executing cd command with argument: %s\n", command.arg);
                break;
            case CMD_PWD:
                printf("Executing pwd command.\n");
                break;
            case CMD_REMOVE:
                printf("Executing remove command with argument: %s\n", command.arg);
                break;
            case CMD_MV:
                printf("Executing mv command with argument: %s\n", command.arg);
                break;
            case CMD_MKDIR:
                printf("Executing mkdir command with argument: %s\n", command.arg);
                break;
            case CMD_DOWNLOAD:
                printf("Executing download command with argument: %s\n", command.arg);
                break;
            case CMD_UPLOAD:
                printf("Executing upload command with argument: %s\n", command.arg);
                break;
            default:
                break;
            }
        }
        else
        {
            printf("Invalid command.\n");
        }

        Command_t command2;
        recv(socket_fd, &command2, sizeof(command2), 0);
        printf("command = %d", command2.type);
    }
}