#ifndef __CLI_AUTH_H
#define __CLI_AUTH_H

#include "utils.h"
#include "cli_network.h"

/**
 * @brief 用户信息结构体
 *
 */
typedef struct
{
    char pwd[MAX_PATH_LEN]; /**< 用户当前工作目录 */
    char name[256];         /**< 用户名 */
    char password[256];     /**< 密码 */
    bool if_login;          /**< 是否是请求登录 */
} UserInfo_t;

/**
 * @brief 用户登录菜单
 *
 * @param socket_fd 套接字
 * @param user 用户信息
 * @return int
 *  @retval 0 成功
 *  @retval -1 登录失败
 *  @retval -2 注册失败
 */
int authMenu(int socket_fd, UserInfo_t *user);

#endif /* __CLI_AUTH_H */