#ifndef __DEICHAIN_H__
#define __DEICHAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define TX_ID_LEN 64
#define TXB_ID_LEN 64
#define HASH_SIZE 65  // SHA256 em hex (32 bytes * 2) + 1
#define MAX_POOL 100
#define MAX_MINERS 64
#define SHM_KEY_TX_POOL 0x1234
#define SHM_KEY_BLOCKCHAIN 0x5678
#define MSG_QUEUE_KEY 0x9ABC
#define MSG_TYPE_BLOCK 1
#define MAX_TRANSACTIONS_PER_BLOCK 10  // Pode ser definido dinamicamente em tempo de execução

/* === Variáveis globais partilhadas === */
extern size_t transactions_per_block;
extern void *tx_pool;

extern int tx_pool_shmid;
extern int blockchain_shmid;
extern int *miner_ids;
extern int num_miners;
extern pthread_t *miners;

/* === Estruturas === */

// Transação
typedef struct {
    char tx_id[TX_ID_LEN];
    int reward;
    float value;
    time_t timestamp;
} Transaction;

// Bloco de transações (com array fixo)
typedef struct {
    char txb_id[TXB_ID_LEN];
    char previous_block_hash[HASH_SIZE];
    time_t timestamp;
    Transaction transactions[MAX_TRANSACTIONS_PER_BLOCK];
    unsigned int nonce;
} TransactionBlock;

typedef struct {
    long mtype;  // deve ser > 0
    int miner_id;
    TransactionBlock block;
} BlockMessage;

typedef struct {
    int valid_blocks;
    int invalid_blocks;
    int credits;
} MinerStats;

// Pool partilhada entre processos
typedef struct {
    Transaction pool[MAX_POOL];
    int pool_size;
    pthread_mutex_t mutex;  // Proteção opcional (se usada com múltiplas threads)
    pthread_mutex_t ledger_mutex;
    int pool_capacity;
    size_t transactions_per_block;
    int blockchain_capacity;
    int block_count;
    int num_miners;
    volatile int running;
    MinerStats miner_stats[MAX_MINERS];
    long total_validation_seconds;
    int validated_transactions;
} PoolShared;

typedef struct {
    PoolShared *tx_pool;
    TransactionBlock *blockchain;
    int tx_pool_shmid;
    int blockchain_shmid;
} SharedMemoryResources;

// Argumentos para o txgen
typedef struct {
    int recompensa;
    int sleep_time;
    PoolShared *pool_ptr;
} ArgsTxGen;

extern TransactionBlock *blockchain;
extern SharedMemoryResources *shared; 
/* === Funções === */

// Thread de mineração
extern void *miner_thread(void *arg);

// Calcula o tamanho esperado do bloco
static inline size_t get_transaction_block_size() {
    if (transactions_per_block == 0 || transactions_per_block > MAX_TRANSACTIONS_PER_BLOCK) {
        fprintf(stderr, "Erro: 'transactions_per_block' inválido. Verifique a configuração.\n");
        exit(EXIT_FAILURE);
    }
    return sizeof(TransactionBlock);
}

#ifdef __cplusplus
}
#endif

#endif // __DEICHAIN_H__
