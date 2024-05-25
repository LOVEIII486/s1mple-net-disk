#include "database/db.h"



void exitError(MYSQL *conn)
{
    fprintf(stderr, "%s\n", mysql_error(conn));
    mysql_close(conn);
    exit(1);
}

void initDB(MYSQL *conn, const ServerConfig_t *config)
{
    conn = mysql_init(conn);

    if (conn == NULL)
    {
        fprintf(stderr, "mysql_init() failed\n");
        exit(1);
    }

    mysql_real_connect(conn, "127.0.0.1", "netdisk",
                       "netdiskwangdao", "simple_netdisk", 0, NULL, 0);
}

void closeDB(MYSQL *conn)
{
    mysql_close(conn);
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
