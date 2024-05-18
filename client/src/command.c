#include "command.h"

command_t command_recognition(char *command)
{
    if (memcmp(command, "cd", 2) == 0)
    {
        return CD;
    }
    else if (memcmp(command, "ls", 2) == 0)
    {
        return LS;
    }
    else if (memcmp(command, "puts", 4) == 0)
    {
        return PUTS;
    }
    else if (memcmp(command, "gets", 4) == 0)
    {
        return GETS;
    }
    else if (memcmp(command, "remove", 6) == 0)
    {
        return REMOVE;
    }
    else if (memcmp(command, "pwd", 3) == 0)
    {
        return PWD;
    }
    else if (memcmp(command, "mkdir", 5) == 0)
    {
        return MKDIR;
    }
    else if (memcmp(command, "download", 8) == 0)
    {
        return DOWNLOAD;
    }
    return ILLEGAL;
}