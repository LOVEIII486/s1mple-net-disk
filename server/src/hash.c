#include "hash.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int hashSHA256(const char *file_name, char *sha256)
{
    unsigned char c[EVP_MAX_MD_SIZE];
    unsigned int md_len;
    int i;
    FILE *file;
    EVP_MD_CTX *mdctx;
    int bytes;
    unsigned char data[1024];

    file = fopen(file_name, "rb");
    if (file == NULL)
    {
        printf("failed to open %s\n", file_name);
        return -1;
    }

    // 创建并初始化 EVP_MD_CTX
    mdctx = EVP_MD_CTX_new();
    if (mdctx == NULL)
    {
        printf("EVP_MD_CTX_new failed.\n");
        fclose(file);
        return -1;
    }

    // 初始化 SHA256
    if (EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1)
    {
        printf("EVP_DigestInit_ex failed.\n");
        EVP_MD_CTX_free(mdctx);
        fclose(file);
        return -1;
    }

    // 读取文件数据并更新 SHA256 上下文
    while ((bytes = fread(data, 1, 1024, file)) != 0)
    {
        if (EVP_DigestUpdate(mdctx, data, bytes) != 1)
        {
            printf("EVP_DigestUpdate failed.\n");
            EVP_MD_CTX_free(mdctx);
            fclose(file);
            return -1;
        }
    }

    // 计算最终的 SHA256 哈希值
    if (EVP_DigestFinal_ex(mdctx, c, &md_len) != 1)
    {
        printf("EVP_DigestFinal_ex failed.\n");
        EVP_MD_CTX_free(mdctx);
        fclose(file);
        return -1;
    }

    EVP_MD_CTX_free(mdctx);

    char buf[EVP_MAX_MD_SIZE * 2 + 1] = {0};
    for (i = 0; i < md_len; i++)
    {
        sprintf(&buf[i * 2], "%02x", c[i]);
    }
    strcpy(sha256, buf);

    fclose(file);

    return 0;
}

int hashMD5(const char *file_name, char *md5)
{
    unsigned char c[EVP_MAX_MD_SIZE];
    int i;
    FILE *file;
    EVP_MD_CTX *mdctx;
    int bytes;
    unsigned char data[1024];
    unsigned int md_len;

    file = fopen(file_name, "rb");
    if (file == NULL)
    {
        printf("%s can't be opened.\n", file_name);
        return -1;
    }

    // 创建并初始化 EVP_MD_CTX
    mdctx = EVP_MD_CTX_new();
    if (mdctx == NULL)
    {
        printf("EVP_MD_CTX_new failed.\n");
        fclose(file);
        return -1;
    }

    // 初始化 MD5
    if (EVP_DigestInit_ex(mdctx, EVP_md5(), NULL) != 1)
    {
        printf("EVP_DigestInit_ex failed.\n");
        EVP_MD_CTX_free(mdctx);
        fclose(file);
        return -1;
    }

    // 读取文件数据并更新 MD5 上下文
    while ((bytes = fread(data, 1, 1024, file)) != 0)
    {
        if (EVP_DigestUpdate(mdctx, data, bytes) != 1)
        {
            printf("EVP_DigestUpdate failed.\n");
            EVP_MD_CTX_free(mdctx);
            fclose(file);
            return -1;
        }
    }

    // 计算最终的 MD5 哈希值
    if (EVP_DigestFinal_ex(mdctx, c, &md_len) != 1)
    {
        printf("EVP_DigestFinal_ex failed.\n");
        EVP_MD_CTX_free(mdctx);
        fclose(file);
        return -1;
    }

    EVP_MD_CTX_free(mdctx);

    char buf[EVP_MAX_MD_SIZE * 2 + 1] = {0};
    for (i = 0; i < md_len; i++)
    {
        sprintf(&buf[i * 2], "%02x", c[i]);
    }
    strcpy(md5, buf);

    fclose(file);

    return 0;
}
