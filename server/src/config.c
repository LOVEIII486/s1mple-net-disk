#include "config.h"
#include "utils.h"
#include "yyjson/yyjson.h"

int loadServerConfig(const char *file_path, ServerConfig_t *config)
{
    // 读取JSON文件内容
    FILE *file = fopen(file_path, "r");
    if (!file)
    {
        perror("Unable to open config file");
        exit(EXIT_FAILURE);
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *file_content = (char *)malloc(file_size + 1);
    fread(file_content, 1, file_size, file);
    file_content[file_size] = '\0';
    fclose(file);

    // 解析JSON文件
    yyjson_doc *doc = yyjson_read(file_content, file_size, 0);
    free(file_content);

    if (!doc)
    {
        fprintf(stderr, "Error parsing JSON\n");
        exit(EXIT_FAILURE);
    }

    yyjson_val *root = yyjson_doc_get_root(doc);
    if (!yyjson_is_obj(root))
    {
        fprintf(stderr, "Invalid JSON format\n");
        yyjson_doc_free(doc);
        exit(EXIT_FAILURE);
    }

    yyjson_val *ip = yyjson_obj_get(root, "ip");
    yyjson_val *port = yyjson_obj_get(root, "port");
    yyjson_val *max_connections = yyjson_obj_get(root, "max_connections");
    yyjson_val *thread_pool_size = yyjson_obj_get(root, "thread_pool_size");
    yyjson_val *task_queue_size = yyjson_obj_get(root, "task_queue_size");
    yyjson_val *log_path = yyjson_obj_get(root, "log_path");
    yyjson_val *storage_path = yyjson_obj_get(root, "storage_path");
    yyjson_val *mysql = yyjson_obj_get(root, "mysql");

    if (!yyjson_is_str(ip) || !yyjson_is_int(port) || !yyjson_is_int(max_connections) ||
        !yyjson_is_int(thread_pool_size) || !yyjson_is_int(task_queue_size) ||
        !yyjson_is_str(log_path) || !yyjson_is_str(storage_path) || !yyjson_is_obj(mysql))
    {
        fprintf(stderr, "Invalid JSON format\n");
        yyjson_doc_free(doc);
        exit(EXIT_FAILURE);
    }

    strncpy(config->ip, yyjson_get_str(ip), sizeof(config->ip) - 1);
    config->port = (int)yyjson_get_int(port);
    config->max_connections = (int)yyjson_get_int(max_connections);
    config->thread_pool_size = (int)yyjson_get_int(thread_pool_size);
    config->task_queue_size = (int)yyjson_get_int(task_queue_size);
    strncpy(config->log_path, yyjson_get_str(log_path), sizeof(config->log_path) - 1);
    strncpy(config->storage_path, yyjson_get_str(storage_path), sizeof(config->storage_path) - 1);

    yyjson_val *mysql_host = yyjson_obj_get(mysql, "host");
    yyjson_val *mysql_port = yyjson_obj_get(mysql, "port");
    yyjson_val *mysql_db = yyjson_obj_get(mysql, "db");
    yyjson_val *mysql_user = yyjson_obj_get(mysql, "user");
    yyjson_val *mysql_password = yyjson_obj_get(mysql, "password");

    if (!yyjson_is_str(mysql_host) || !yyjson_is_int(mysql_port) || !yyjson_is_str(mysql_db) ||
        !yyjson_is_str(mysql_user) || !yyjson_is_str(mysql_password))
    {
        fprintf(stderr, "Invalid MySQL JSON format\n");
        yyjson_doc_free(doc);
        exit(EXIT_FAILURE);
    }

    strncpy(config->mysql_host, yyjson_get_str(mysql_host), sizeof(config->mysql_host) - 1);
    config->mysql_port = (int)yyjson_get_int(mysql_port);
    strncpy(config->mysql_db, yyjson_get_str(mysql_db), sizeof(config->mysql_db) - 1);
    strncpy(config->mysql_user, yyjson_get_str(mysql_user), sizeof(config->mysql_user) - 1);
    strncpy(config->mysql_password, yyjson_get_str(mysql_password), sizeof(config->mysql_password) - 1);

    yyjson_doc_free(doc);
    return 0;
}
