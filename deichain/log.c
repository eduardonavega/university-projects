#include "funcoes.h"
#include "deichain.h"
#include <stdio.h>
#include <pthread.h>

#define LOG_FILE "DEIChain_log.txt"

// Mutex global para garantir acesso seguro ao arquivo de log
pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

// Função geral de log com prefixo
void log_event(const char *msg, const char *prefix) {
    pthread_mutex_lock(&log_mutex);  // Lock no mutex para garantir acesso seguro

    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        fprintf(log_file, "%s: %s\n", prefix, msg);  // Log no arquivo com prefixo
        fclose(log_file);
    }

    printf("%s: %s\n", prefix, msg);  // Log no console com prefixo

    pthread_mutex_unlock(&log_mutex);  // Unlock no mutex após a operação
}

// Função de log para transações (usando o mesmo mutex)
void log_event_txgen(const char *msg) {
    log_event(msg, "TXGEN");
}

// Função de log específica para o Controller
void log_event_controller(const char *msg) {
    log_event(msg, "CONTROLLER");
}

// Função de log específica para o Validator
void log_event_validator(const char *msg) {
    log_event(msg, "VALIDATOR");
}

// Função de log específica para o Miner
void log_event_miner(const char *msg, int miner_id) {
    char prefixed_msg[100];
    snprintf(prefixed_msg, sizeof(prefixed_msg), "MINER %d", miner_id);
    log_event(msg, prefixed_msg);  // Chama log_event com o prefixo dinâmico "MINER <id>"
}

// Função de log específica para o Statistics
void log_event_statistics(const char *msg) {
    log_event(msg, "STATISTICS");
}
