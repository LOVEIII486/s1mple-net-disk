#ifndef __COMMAND_H
#define __COMMAND_H

#include <stdbool.h>

#define MAX_CMD_ARG_LEN 256

typedef enum
{
    CMD_LS,
    CMD_CD,
    CMD_PWD,
    CMD_REMOVE,
    CMD_MV,
    CMD_MKDIR,
    CMD_DOWNLOAD,
    CMD_UPLOAD,
    CMD_INVALID,
} CommandType_t;

typedef struct
{
    CommandType_t type;
    char arg[MAX_CMD_ARG_LEN];
} Command_t;

Command_t parseCommand(const char *input);

bool isValidCommand(CommandType_t cmd_type);

void handleCommand(int socket_fd);

#endif
