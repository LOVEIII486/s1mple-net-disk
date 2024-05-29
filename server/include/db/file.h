#ifndef __FILE_H
#define __FILE_H

#include "db/db.h"

/**
 * @brief 插入文件信息
 * 向数据库的虚拟文件森林表中插入文件信息
 * @param client 客户端结构体
 * @param conn 数据库连接
 * @param file_name 文件名
 * @param type 文件类型
 * @param size 文件大小
 * @param hash 文件哈希值
 */
void insertfiles(Client_t *client, MYSQL *conn, char *file_name, int type, long size, char *hash);

#endif /* __FILE_H */