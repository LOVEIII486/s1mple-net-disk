#include "db/db.h"
#include "logger.h"

MYSQL *initDB(const ServerConfig_t *config)
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL)
    {
        PRINT_ERROR("initDB failed");
        LOG_ERROR("MYSQL", "initDB failed");
        exit(EXIT_FAILURE);
    }

    unsigned int timeout = 5; // 设置超时时间
    mysql_options(conn, MYSQL_OPT_CONNECT_TIMEOUT, &timeout);
    if (mysql_real_connect(conn, config->mysql_host, config->mysql_user,
                           config->mysql_password, config->mysql_db,
                           config->mysql_port, NULL, 0) == NULL)
    {
        exitError(conn);
    }
    else
    {
        PRINT_INFO("Connected to mysql %s:%s", config->mysql_host, config->mysql_db);
        LOG_INFO("MYSQL", "Connected to mysql %s:%s", config->mysql_host, config->mysql_db);
    }

    return conn;
}

void closeDB(MYSQL *conn)
{
    mysql_close(conn);
}

void exitError(MYSQL *conn)
{
    PRINT_ERROR(mysql_error(conn));
    LOG_ERROR("MYSQL", "%s", mysql_error(conn));
    mysql_close(conn);
    exit(EXIT_FAILURE);
}

void insertUsers(MYSQL *conn)
{
    const char *queries[] = {
        "INSERT INTO users (username, password_hash, salt, email) VALUES('alice', 'hash_of_alice_password', 'alice_salt', 'alice@example.com')",
        "INSERT INTO users (username, password_hash, salt, email) VALUES('bob', 'hash_of_bob_password', 'bob_salt', 'bob@example.com')",
        "INSERT INTO users (username, password_hash, salt, email) VALUES('charlie', 'hash_of_charlie_password', 'charlie_salt', 'charlie@example.com')"};

    for (int i = 0; i < 3; i++)
    {
        if (mysql_query(conn, queries[i]))
        {
            exitError(conn);
        }
    }
}

void selectUsers(MYSQL *conn)
{
    if (mysql_query(conn, "SELECT user_id, username, email, created_time FROM users"))
    {
        exitError(conn);
    }

    MYSQL_RES *result = mysql_store_result(conn);
    if (result == NULL)
    {
        exitError(conn);
    }

    int num_fields = mysql_num_fields(result);
    MYSQL_ROW row;
    MYSQL_FIELD *fields = mysql_fetch_fields(result);

    for (int i = 0; i < num_fields; i++)
    {
        printf("%s ", fields[i].name);
    }
    printf("\n");

    while ((row = mysql_fetch_row(result)))
    {
        for (int i = 0; i < num_fields; i++)
        {
            printf("%s ", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(result);
}
