#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include "ipc.h"
#include "pow.h"
#include "funcoes.h"
#include "deichain.h"  // Incluindo a declaração das variáveis globais como blockchain

// Definições de variáveis globais
#define LOG_FILE "DEIChain_log.txt"

SharedMemoryResources *shared;
size_t transactions_per_block;

static SharedMemoryResources shared_memory;
static volatile sig_atomic_t dump_requested = 0;
static volatile sig_atomic_t running = 1;

static void handle_sigterm(int sig) {
    (void)sig;
    running = 0;
}

static void write_ledger(FILE *output) {
    PoolShared *pool = shared->tx_pool;

    fprintf(output, "=================== Start Ledger ===================\n");
    for (int i = 0; i < pool->block_count; i++) {
        const TransactionBlock *block = &shared->blockchain[i];
        char hash[HASH_SIZE];
        compute_sha256(block, hash);

        fprintf(output, "||----  Block %03d --\n", i);
        fprintf(output, "Block ID: %s\n", block->txb_id);
        fprintf(output, "Block Hash: %s\n", hash);
        fprintf(output, "Previous Hash: %s\n", block->previous_block_hash);
        fprintf(output, "Block Timestamp: %ld\n", (long)block->timestamp);
        fprintf(output, "Nonce: %u\n", block->nonce);
        fprintf(output, "Transactions:\n");
        for (size_t j = 0; j < transactions_per_block; j++) {
            const Transaction *tx = &block->transactions[j];
            fprintf(output, "  [%zu] ID: %s | Reward: %d | Value: %.2f\n", j, tx->tx_id, tx->reward, tx->value);
        }
        fprintf(output, "||------------------------------\n");
    }
    fprintf(output, "=================== End Ledger ===================\n");
}

static void write_statistics(FILE *output) {
    PoolShared *pool = shared->tx_pool;
    int valid = 0;
    int invalid = 0;

    fprintf(output, "=================== Statistics ===================\n");
    for (int i = 0; i < pool->num_miners; i++) {
        const MinerStats *stats = &pool->miner_stats[i];
        fprintf(output, "Miner %d: %d valid, %d invalid, %d credits\n",
                i + 1, stats->valid_blocks, stats->invalid_blocks, stats->credits);
        valid += stats->valid_blocks;
        invalid += stats->invalid_blocks;
    }

    double average = pool->validated_transactions > 0
        ? (double)pool->total_validation_seconds / pool->validated_transactions
        : 0.0;

    fprintf(output, "Blocks checked: %d (%d valid, %d invalid)\n", valid + invalid, valid, invalid);
    fprintf(output, "Blocks in the ledger: %d\n", pool->block_count);
    fprintf(output, "Transactions validated: %d\n", pool->validated_transactions);
    fprintf(output, "Average time to validate a transaction: %.2f s\n", average);
    fprintf(output, "==================================================\n");
}

static void dump_state(void) {
    lock_shared(&shared->tx_pool->ledger_mutex);

    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        write_ledger(log_file);
        write_statistics(log_file);
        fclose(log_file);
    } else {
        perror("Erro ao abrir ficheiro de log");
    }

    write_statistics(stdout);
    fflush(stdout);

    unlock_shared(&shared->tx_pool->ledger_mutex);
}

// Função do Handler para SIGUSR1 - Gerar e imprimir as estatísticas
void handle_sigusr1(int sig) {
    (void)sig;
    dump_requested = 1;
}

// Função de inicialização (registro do handler)
void inicializar_statistics() {
    // Registra o handler para o sinal SIGUSR1
    install_signal_handler(SIGUSR1, handle_sigusr1);
    log_event_statistics("Handler para SIGUSR1 registrado com sucesso.");
}

int main() {
    signal(SIGINT, SIG_IGN);
    install_signal_handler(SIGTERM, handle_sigterm);

    if (attach_shared_memory(&shared_memory) == -1) {
        perror("Erro ao obter memória partilhada");
        return EXIT_FAILURE;
    }
    shared = &shared_memory;
    transactions_per_block = shared->tx_pool->transactions_per_block;

    inicializar_statistics();

    while (running) {
        if (dump_requested) {
            dump_requested = 0;
            log_event_statistics("Recebido sinal SIGUSR1. Dumping do Ledger...");
            dump_state();
        }
        usleep(100000);
    }

    dump_state();
    log_event_statistics("Processo Statistics terminado");
    return 0;
}
