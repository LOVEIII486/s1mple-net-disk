#ifndef __COMMAND_H
#define __COMMAND_H

#include <stdbool.h>

#define MAX_CMD_ARG_LEN 256

typedef enum
{
    CMD_LOGIN,
    CMD_QUIT,
    CMD_LS,
    CMD_LL,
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
    char name[10];
    int client_fd;
    char arg1[MAX_CMD_ARG_LEN];
    char arg2[MAX_CMD_ARG_LEN];
} Command_t;

Command_t parseCommand(const char *input);

bool isValidCommand(CommandType_t cmd_type);

#endif /* __COMMAND_H */
