#ifndef __BEAUTIFY_H
#define __BEAUTIFY_H

void showWelcome();
void showCat();
void showGod();

/**
 * @brief 打印信息到终端，末尾自动加换行
 *
 */
#define CAT_MSG(fmt, ...) fprintf(stderr, "\033[1m\033[33m[CAT-😺]\033[0m " fmt "\n", ##__VA_ARGS__)

#endif /* __BEAUTIFY_H */