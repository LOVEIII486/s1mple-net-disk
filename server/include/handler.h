#ifndef __HANDLER_H
#define __HANDLER_H

#include "utils.h"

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

void task_function(void *arg);

void handleCommand(void *arg);

#endif /* __HANDLE_H */
