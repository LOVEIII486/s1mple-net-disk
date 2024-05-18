#ifndef __UTILS_H
#define __UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

// 求数组长度
#define ARR_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

// 检查命令行参数数量是否符合预期，错误退出
#define ARGS_CHECK(argc, expected)                                 \
    do                                                             \
    {                                                              \
        if ((argc) != (expected))                                  \
        {                                                          \
            fprintf(stderr, "Expected %d arguments.\n", expected); \
            exit(EXIT_FAILURE);                                    \
        }                                                          \
    } while (0)

// 检查返回值是否是错误标记，若是则打印func_name和错误信息，不退出
#define ERROR_CHECK(ret, error_flag, func_name) \
    do                                          \
    {                                           \
        if ((ret) == (error_flag))              \
        {                                       \
            perror(func_name);                  \
        }                                       \
    } while (0)

// 线程函数错误处理
#define THREAD_ERROR_CHECK(ret, msg)                         \
    do                                                       \
    {                                                        \
        if (ret != 0)                                        \
        {                                                    \
            fprintf(stderr, "%s:%s \n", msg, strerror(ret)); \
        }                                                    \
    } while (0)

#endif /* __UTILS_H */