// funcoes.h

#ifndef FUNCOES_H
#define FUNCOES_H

#include "deichain.h"

//statistics.h
void inicializar_statistics();
void handle_sigusr1(int sig);
//
// validator.h
void inicializar_validator();
int validar_bloco(TransactionBlock *block);
//
// miner.h
void inicializar_miner(); 
//
//txgen.h
void inicializar_txgen();
//
//controller.h
void read_config(void);


// Declarações das funções de log
void log_event(const char *msg, const char *prefix);
void log_event_validator(const char *msg);
void log_event_statistics(const char *msg);
void log_event_miner(const char *msg, int miner_id);
void log_event_controller(const char *msg);
void log_event_txgen(const char *msg);
#endif
