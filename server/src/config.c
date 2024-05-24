#include "config.h"
#include "utils.h"

static void removeSpaces(char *str)
{
    char *src = str;
    char *dst = str;
    while (*src != '\0')
    {
        if (!isspace(*src))
        {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

void loadServerConfig(const char *file_path, ServerConfig_t *config)
{
    FILE *fp = fopen(file_path, "r");
    if (fp == NULL)
    {
        PRINT_ERROR("Can't find config file");
        exit(EXIT_FAILURE);
    }

    char line[512];
    // 逐行读取配置文件
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        removeSpaces(line);
        char *token = strtok(line, "=");
        if (token != NULL)
        {
            if (strcmp(token, "ip") == 0)
            {
                strcpy(config->ip, strtok(NULL, "\n"));
            }
            else if (strcmp(token, "port") == 0)
            {
                strcpy(config->port, strtok(NULL, "\n"));
            }
            else if (strcmp(token, "max_connections") == 0)
            {
                config->max_connections = atoi(strtok(NULL, "\n"));
            }
            else if (strcmp(token, "task_queue_size") == 0)
            {
                config->task_queue_size = atoi(strtok(NULL, "\n"));
            }
            else if (strcmp(token, "thread_pool_size") == 0)
            {
                config->thread_pool_size = atoi(strtok(NULL, "\n"));
            }
            else if (strcmp(token, "storage_path") == 0)
            {
                strcpy(config->storage_path, strtok(NULL, "\n"));
            }
            else if (strcmp(token, "log_path") == 0)
            {
                strcpy(config->log_path, strtok(NULL, "\n"));
            }
            else if (strcmp(token, "mysql_user") == 0)
            {
                strcpy(config->mysql_user, strtok(NULL, "\n"));
            }
            else if (strcmp(token, "mysql_password") == 0)
            {
                strcpy(config->mysql_password, strtok(NULL, "\n"));
            }
        }
    }

    fclose(fp);
}
