#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include "funcoes.h"
#include "deichain.h"
#include "ipc.h"

static int read_value(const char *prompt, int min, int max) {
    int value;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        int parsed = scanf("%d", &value);
        if (parsed == EOF) {
            fprintf(stderr, "Entrada terminada antes de ler os parâmetros\n");
            exit(EXIT_FAILURE);
        }
        if (parsed == 1 && value >= min && value <= max) return value;

        int character;
        while ((character = getchar()) != '\n' && character != EOF);
    }
}

void *gerar_transacoes(void *arg) {
    ArgsTxGen *args = (ArgsTxGen *)arg;
    int recompensa = args->recompensa;
    int sleep_time = args->sleep_time;
    PoolShared *pool = args->pool_ptr;

    int transaction_id = 0;
    char buffer[100];

    while (pool->running) {
        Transaction tx;
        memset(&tx, 0, sizeof(tx));
        snprintf(tx.tx_id, TX_ID_LEN, "TX-%d-%d", getpid(), transaction_id);
        tx.reward = recompensa;
        tx.value = 100.0;
        tx.timestamp = time(NULL);

        lock_shared(&pool->mutex);
        int added = pool->pool_size < pool->pool_capacity;
        if (added) pool->pool[pool->pool_size++] = tx;
        unlock_shared(&pool->mutex);

        if (added) {

            snprintf(buffer, sizeof(buffer), "Gerando transação %d com recompensa %d...", transaction_id, recompensa);
            log_event_txgen(buffer);

            transaction_id++;
        } else {
            snprintf(buffer, sizeof(buffer), "Pool cheia! Esperando para adicionar transação %d", transaction_id);
            log_event_txgen(buffer);
        }

        usleep(sleep_time * 1000);
    }
    return NULL;
}

void inicializar_txgen(int recompensa, int tempo_espera, PoolShared *shared_pool) {
    ArgsTxGen *args = malloc(sizeof(ArgsTxGen));
    if (!args) {
        perror("Erro ao alocar memória para argumentos do TxGen");
        exit(EXIT_FAILURE);
    }
    args->recompensa = recompensa;
    args->sleep_time = tempo_espera;
    args->pool_ptr = shared_pool;

    pthread_t txgen_thread;
    if (pthread_create(&txgen_thread, NULL, gerar_transacoes, (void *)args) != 0) {
        perror("Erro ao criar thread do TxGen");
        exit(EXIT_FAILURE);
    }
    pthread_detach(txgen_thread);

    printf("TxGen iniciado com recompensa %d e tempo de espera %d ms\n", recompensa, tempo_espera);
}

int main(int argc, char *argv[]) {
    int recompensa, tempo_espera;
    int interactive = argc != 3;

    if (interactive) {
        recompensa = read_value("Digite a recompensa (1 a 3): ", 1, 3);
        tempo_espera = read_value("Digite o tempo de espera (200 a 2000 ms): ", 200, 2000);
    } else {
        recompensa = atoi(argv[1]);
        tempo_espera = atoi(argv[2]);
        if (recompensa < 1 || recompensa > 3 || tempo_espera < 200 || tempo_espera > 2000) {
            fprintf(stderr, "Uso: %s <recompensa 1-3> <tempo de espera 200-2000 ms>\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    int shmid = shmget(SHM_KEY_TX_POOL, sizeof(PoolShared), 0666);
    if (shmid < 0) {
        perror("Erro ao acessar memória partilhada da transaction pool");
        exit(EXIT_FAILURE);
    }

    PoolShared *shared_pool = (PoolShared *)shmat(shmid, NULL, 0);
    if (shared_pool == (void *)-1) {
        perror("Erro ao ligar à memória partilhada");
        exit(EXIT_FAILURE);
    }

    // CUIDADO: só zera pool_size se tiver certeza que mais ninguém está a usar ainda!
    // shared_pool->pool_size = 0;

    inicializar_txgen(recompensa, tempo_espera, shared_pool);

    if (interactive) {
        printf("Pressione ENTER para terminar o TxGen...\n");
        getchar(); getchar();
    } else {
        while (shared_pool->running) usleep(100000);
    }

    return 0;
}
