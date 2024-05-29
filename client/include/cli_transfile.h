#ifndef __CLI_TRANSFILE_H
#define __CLI_TRANSFILE_H

#include "utils.h"

#define BUFFER_SIZE 4096 ///< 缓冲区大小

/**
 * @brief 文件信息结构体
 *
 */
typedef struct
{
    char file_name[MAX_PATH_LEN]; /**< 文件名 */
    long file_size;               /**< 文件大小 */
    char md5[33];                 /**< 文件MD5值 */
    bool is_complete;             /**< 是否传输完成 */
    long offset;                  /**< 文件偏移量 */
} FileInfo_t;

/**
 * @brief 上传文件
 *
 * @param socket_fd 套接字
 * @param file_path 文件路径
 * @param dest_path 目标路径
 * @return int
 *  @retval 0 成功
 *  @retval -1 失败
 */
int uploadFile(int socket_fd, const char *file_path, const char *dest_path);

/**
 * @brief 下载文件
 *
 * @param socket_fd 套接字
 * @param file_path 文件路径
 * @param save_path 保存路径
 * @return int
 *  @retval 0 成功
 *  @retval -1 失败
 */
int downloadFile(int socket_fd, const char *file_path, const char *save_path);

#endif /* __CLI_TRANSFILE_H */