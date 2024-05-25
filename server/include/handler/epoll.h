#ifndef __EPOLL_H
#define __EPOLL_H

#include <sys/epoll.h>

int epollAdd(int epoll_fd, int add_fd);
int epollDel(int epoll_fd, int del_fd);

#endif /* __EPOLL_H */