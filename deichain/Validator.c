#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <pthread.h>
#include <string.h>
#include "funcoes.h"
#include "deichain.h"
#include <openssl/sha.h>
#include "pow.h"
#include <errno.h>
#include <signal.h>
#include "ipc.h"


typedef struct {
    SharedMemoryResources *shared;
    int msg_queue_id;
} ValidatorArgs;

pthread_t validator_thread_id;
SharedMemoryResources *shared;
size_t transactions_per_block;

static volatile sig_atomic_t running = 1;

static void handle_sigterm(int sig) {
    (void)sig;
    running = 0;
}

static void remove_transactions(PoolShared *pool, const TransactionBlock *block) {
    time_t now = time(NULL);

    lock_shared(&pool->mutex);
    for (size_t i = 0; i < transactions_per_block; i++) {
        for (int j = 0; j < pool->pool_size; j++) {
            if (strcmp(pool->pool[j].tx_id, block->transactions[i].tx_id) == 0) {
                pool->total_validation_seconds += (long)(now - pool->pool[j].timestamp);
                pool->validated_transactions++;
                memmove(&pool->pool[j], &pool->pool[j + 1],
                        (pool->pool_size - j - 1) * sizeof(Transaction));
                pool->pool_size--;
                break;
            }
        }
    }
    unlock_shared(&pool->mutex);
}

static int sum_rewards(const TransactionBlock *block) {
    int total = 0;
    for (size_t i = 0; i < transactions_per_block; i++) {
        total += block->transactions[i].reward;
    }
    return total;
}

int validar_bloco(TransactionBlock *block) {
    // Verificar se o `previous_block_hash` corresponde ao hash do bloco anterior
    if (shared->tx_pool->block_count == 0) {
        // Primeiro bloco - verificar se está usando o hash inicial
        if (strcmp(block->previous_block_hash, INITIAL_HASH) != 0) {
            printf("Erro: Primeiro bloco deve referenciar o hash inicial.\n");
            return 0;
        }
    } else {
        // Encontrar o último bloco válido
        int last_block_index = shared->tx_pool->block_count - 1;

        char last_block_hash[SHA256_DIGEST_LENGTH * 2 + 1];
        compute_sha256(&shared->blockchain[last_block_index], last_block_hash);
        
        if (strcmp(block->previous_block_hash, last_block_hash) != 0) {
            printf("Erro: Hash do bloco anterior não corresponde.\n");
            return 0;
        }
    }

    // Verificar se o timestamp é válido
    time_t now = time(NULL);
    if (difftime(now, block->timestamp) < 0 || difftime(now, block->timestamp) > 3600) {
        printf("Erro: Timestamp inválido.\n");
        return 0;  // Bloco inválido
    }

    // Validar transações dentro do bloco
    for (size_t i = 0; i < transactions_per_block; i++) {
        if (block->transactions[i].value <= 0) {
            printf("Erro: Transação inválida no bloco.\n");
            return 0;  // Bloco inválido
        }
    }

    // Verificar Proof of Work (PoW) - Verificar o nonce
    if (!verify_nonce(block)) {
        printf("Erro: Proof of Work falhou. Nonce inválido.\n");
        return 0;  // Bloco inválido
    }

    // Se todas as validações passaram, o bloco é válido
    return 1;
}

void *validator_thread(void *args) {
    ValidatorArgs *vargs = (ValidatorArgs *) args;
    SharedMemoryResources *shared = vargs->shared;
    int msg_queue_id = vargs->msg_queue_id;

    BlockMessage msg;

    while (running) {
        if (msgrcv(msg_queue_id, &msg, sizeof(BlockMessage) - sizeof(long), MSG_TYPE_BLOCK, IPC_NOWAIT) == -1) {
            if (errno == EIDRM || errno == EINVAL) break;
            if (errno != ENOMSG && errno != EINTR) perror("Erro ao receber mensagem");
            usleep(100000);
            continue;
        }

        PoolShared *pool = shared->tx_pool;
        if (msg.miner_id < 1 || msg.miner_id > pool->num_miners) continue;
        MinerStats *stats = &pool->miner_stats[msg.miner_id - 1];

        log_event_validator("Bloco recebido para validação");

        lock_shared(&pool->ledger_mutex);

        if (validar_bloco(&msg.block)) {
            // Encontrar o próximo índice vazio na blockchain
            int index = pool->block_count;

            if (index < pool->blockchain_capacity) {
                shared->blockchain[index] = msg.block;
                pool->block_count++;
                stats->valid_blocks++;
                stats->credits += sum_rewards(&msg.block);
                remove_transactions(pool, &msg.block);
                log_event_validator("Bloco validado e adicionado à blockchain");
            } else {
                log_event_validator("Blockchain cheia! Bloco descartado.");
            }
        } else {
            stats->invalid_blocks++;
            log_event_validator("Bloco inválido! Descartado.");
        }

        unlock_shared(&pool->ledger_mutex);
    }

    return NULL;
}

void inicializar_validator() {
    // Alocar recursos partilhados
    shared = malloc(sizeof(SharedMemoryResources));
    if (!shared) {
        perror("Erro a alocar memória para recursos partilhados");
        exit(EXIT_FAILURE);
    }

    if (attach_shared_memory(shared) == -1) {
        perror("Erro ao obter memória partilhada");
        exit(EXIT_FAILURE);
    }
    transactions_per_block = shared->tx_pool->transactions_per_block;

    // Inicializar fila de mensagens
    int msg_queue_id = open_message_queue();
    if (msg_queue_id == -1) {
        perror("Erro ao criar/aceder à fila de mensagens");
        exit(EXIT_FAILURE);
    }

    ValidatorArgs *vargs = malloc(sizeof(ValidatorArgs));
    if (!vargs) {
        perror("Erro a alocar memória para argumentos do Validator");
        exit(EXIT_FAILURE);
    }
    vargs->shared = shared;
    vargs->msg_queue_id = msg_queue_id;

    if (pthread_create(&validator_thread_id, NULL, validator_thread, vargs) != 0) {
        perror("Erro ao criar thread do Validator");
        exit(EXIT_FAILURE);
    }

    log_event_validator("Thread do validador iniciada");
}

int main() {
    signal(SIGINT, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    install_signal_handler(SIGTERM, handle_sigterm);

    inicializar_validator();
    pthread_join(validator_thread_id, NULL);

    log_event_validator("Processo Validator terminado");
    return 0;
}
