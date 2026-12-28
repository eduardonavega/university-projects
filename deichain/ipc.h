#ifndef IPC_H
#define IPC_H

#include "deichain.h"

int init_shared_mutex(pthread_mutex_t *mutex);
void lock_shared(pthread_mutex_t *mutex);
void unlock_shared(pthread_mutex_t *mutex);
int attach_shared_memory(SharedMemoryResources *shm);
int open_message_queue(void);
void install_signal_handler(int signal_number, void (*handler)(int));

#endif
