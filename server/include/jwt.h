#ifndef __JWT_H
#define __JWT_H

#include <l8w8jwt/encode.h>
#include <l8w8jwt/decode.h>

/**
 * @brief 生成JWT
 * 生成一个JWT字符串。
 * @param payload 载荷
 * @param secret 密钥
 * @param jwt 用于存储生成的JWT字符串
 * @return 返回是否生成成功
 *  @retval 0 生成成功
 *  @retval -1 生成失败
 */
int generateJWT(const char *payload, const char *secret, char *jwt);

#endif /* __JWT_H */