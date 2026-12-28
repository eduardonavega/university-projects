#include "ipc.h"
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>

int init_shared_mutex(pthread_mutex_t *mutex) {
    pthread_mutexattr_t attributes;

    if (pthread_mutexattr_init(&attributes) != 0) return -1;

    int failed = pthread_mutexattr_setpshared(&attributes, PTHREAD_PROCESS_SHARED) != 0 ||
                 pthread_mutexattr_setrobust(&attributes, PTHREAD_MUTEX_ROBUST) != 0 ||
                 pthread_mutex_init(mutex, &attributes) != 0;

    pthread_mutexattr_destroy(&attributes);
    return failed ? -1 : 0;
}

void lock_shared(pthread_mutex_t *mutex) {
    int status = pthread_mutex_lock(mutex);

    if (status == EOWNERDEAD) {
        pthread_mutex_consistent(mutex);
    } else if (status != 0) {
        fprintf(stderr, "Erro ao bloquear mutex partilhado: %s\n", strerror(status));
        exit(EXIT_FAILURE);
    }
}

void unlock_shared(pthread_mutex_t *mutex) {
    pthread_mutex_unlock(mutex);
}

int attach_shared_memory(SharedMemoryResources *shm) {
    shm->tx_pool_shmid = shmget(SHM_KEY_TX_POOL, sizeof(PoolShared), 0666);
    if (shm->tx_pool_shmid < 0) return -1;

    shm->tx_pool = (PoolShared *)shmat(shm->tx_pool_shmid, NULL, 0);
    if (shm->tx_pool == (void *)-1) return -1;

    shm->blockchain_shmid = shmget(SHM_KEY_BLOCKCHAIN, 0, 0666);
    if (shm->blockchain_shmid < 0) return -1;

    shm->blockchain = (TransactionBlock *)shmat(shm->blockchain_shmid, NULL, 0);
    if (shm->blockchain == (void *)-1) return -1;

    return 0;
}

int open_message_queue(void) {
    return msgget(MSG_QUEUE_KEY, 0666);
}

void install_signal_handler(int signal_number, void (*handler)(int)) {
    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);

    if (sigaction(signal_number, &action, NULL) == -1) {
        perror("Erro ao registar handler de sinal");
        exit(EXIT_FAILURE);
    }
}
