#ifndef __COMMAND_H
#define __COMMAND_H

#include <string.h>

typedef enum command_s
{
    ILLEGAL,
    CD,
    LS,
    PUTS,
    GETS,
    REMOVE,
    PWD,
    MKDIR,
    DOWNLOAD
} command_t;

command_t command_recognition(char *command);

#endif
