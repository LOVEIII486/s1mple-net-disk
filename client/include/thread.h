#ifndef __THREAD_H
#define __THREAD_H

#include <pthread.h>

pthread_t createThread(void *func, void *arg);
int threadJoin(pthread_t tid);


#endif /* __THREAD_H */