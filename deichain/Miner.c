#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <sys/msg.h>
#include "pow.h"
#include "deichain.h"
#include "funcoes.h"
#include "ipc.h"

#define LOG_FILE "DEIChain_log.txt"

extern int msg_queue_id;
extern size_t transactions_per_block;
extern SharedMemoryResources *shared;

static int prepare_block(TransactionBlock *block, int id, int sequence) {
    PoolShared *pool = shared->tx_pool;
    int ready = 0;

    memset(block, 0, sizeof(*block));
    snprintf(block->txb_id, TXB_ID_LEN, "BLOCK-%d-%d", id, sequence);

    lock_shared(&pool->ledger_mutex);
    lock_shared(&pool->mutex);

    if (pool->pool_size >= (int)transactions_per_block && pool->block_count < pool->blockchain_capacity) {
        // Copia as transações da pool partilhada
        for (size_t i = 0; i < transactions_per_block; ++i) {
            block->transactions[i] = pool->pool[i];
        }

        if (pool->block_count == 0) {
            strcpy(block->previous_block_hash, INITIAL_HASH);
        } else {
            compute_sha256(&shared->blockchain[pool->block_count - 1], block->previous_block_hash);
        }

        block->timestamp = time(NULL);
        ready = 1;
    }

    unlock_shared(&pool->mutex);
    unlock_shared(&pool->ledger_mutex);
    return ready;
}

// Função da thread de mineração
void *miner_thread(void *arg) {
    int id = *(int *)arg;
    int sequence = 0;
    free(arg);

    log_event_miner("Thread de minerador iniciada", id);

    while (shared->tx_pool->running) {
        TransactionBlock block;

        // Espera por transações suficientes na pool
        while (!prepare_block(&block, id, sequence)) {
            usleep(100000); // Espera 100ms
            if (!shared->tx_pool->running) return NULL;
        }
        sequence++;

        log_event_miner("Iniciando Proof of Work...", id);
        PoWResult result = proof_of_work(&block);

        if (result.error == 0) {
            log_event_miner("Bloco minerado com sucesso!", id);

            // Prepara e envia o bloco via fila de mensagens
            BlockMessage msg;
            msg.mtype = MSG_TYPE_BLOCK;
            msg.miner_id = id;
            msg.block = block;

            if (msgsnd(msg_queue_id, &msg, sizeof(BlockMessage) - sizeof(long), 0) == -1) {
                perror("Erro ao enviar bloco para validador");
            } else {
                log_event_miner("Bloco enviado ao validador com sucesso", id);
            }

        } else {
            log_event_miner("Falha no Proof of Work", id);
        }

        sleep(1);  // Pausa antes de tentar novamente
    }

    return NULL;
}

// Função de inicialização dos mineradores
void inicializar_miner() {
    miners = malloc(num_miners * sizeof(pthread_t));
    miner_ids = malloc(num_miners * sizeof(int));

    if (!miners || !miner_ids) {
        perror("Erro ao alocar memória para miners");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_miners; i++) {
        miner_ids[i] = i + 1;

        int *arg = malloc(sizeof(int));
        if (!arg) {
            perror("Erro ao alocar memória para argumento da thread");
            exit(EXIT_FAILURE);
        }
        *arg = miner_ids[i];

        if (pthread_create(&miners[i], NULL, miner_thread, arg) != 0) {
            perror("Erro ao criar thread de miner");
            free(arg);
            exit(EXIT_FAILURE);
        }
    }

    log_event_controller("Todas as threads de mineradores foram criadas!");
}
