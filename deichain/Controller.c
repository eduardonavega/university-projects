#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include "funcoes.h"
#include "deichain.h"
#include "ipc.h"
#include <sys/wait.h>

#define CONFIG_FILE "config.cfg"
#define THRESHOLD 0.8
#define LOW_THRESHOLD 0.4
#define MAX_VALIDATORS 3

int num_miners;
pthread_t *miners;
int *miner_ids;

int msg_queue_id;
size_t transactions_per_block;
pid_t statistics_pid = -1;
static pid_t validator_pids[MAX_VALIDATORS];
static int validator_count = 0;
static int pool_capacity;
static int blockchain_capacity;
static volatile sig_atomic_t stop_requested = 0;
static volatile sig_atomic_t dump_requested = 0;
SharedMemoryResources shared_memory;
SharedMemoryResources *shared;

void handle_sigint(int sig) {
    (void)sig;
    stop_requested = 1;
}

static void handle_dump_request(int sig) {
    (void)sig;
    dump_requested = 1;
}

static void stop_process(pid_t pid) {
    if (pid > 0 && kill(pid, SIGTERM) == 0) {
        while (waitpid(pid, NULL, 0) == -1 && errno == EINTR);
    }
}

static void shutdown_simulation(void) {
    log_event_controller("Recebido sinal SIGINT. Finalizando a simulação...");
    shared_memory.tx_pool->running = 0;

    while (validator_count > 0) stop_process(validator_pids[--validator_count]);
    stop_process(statistics_pid);

    shmctl(shared_memory.tx_pool_shmid, IPC_RMID, NULL);
    shmctl(shared_memory.blockchain_shmid, IPC_RMID, NULL);
    msgctl(msg_queue_id, IPC_RMID, NULL);

    log_event_controller("Simulação terminada");
    exit(0);
}

static void remove_stale_resources(void) {
    int id;
    if ((id = shmget(SHM_KEY_TX_POOL, 0, 0)) != -1) shmctl(id, IPC_RMID, NULL);
    if ((id = shmget(SHM_KEY_BLOCKCHAIN, 0, 0)) != -1) shmctl(id, IPC_RMID, NULL);
    if ((id = msgget(MSG_QUEUE_KEY, 0)) != -1) msgctl(id, IPC_RMID, NULL);
}

void read_config() {
    FILE *config = fopen(CONFIG_FILE, "r");
    if (!config) {
        perror("Erro ao abrir arquivo de configuração");
        exit(EXIT_FAILURE);
    }

    if (fscanf(config, "%d", &num_miners) != 1 ||
        fscanf(config, "%d", &pool_capacity) != 1 ||
        fscanf(config, "%zu", &transactions_per_block) != 1 ||
        fscanf(config, "%d", &blockchain_capacity) != 1) {
        fprintf(stderr, "Erro ao ler configurações\n");
        fclose(config);
        exit(EXIT_FAILURE);
    }

    fclose(config);

    if (num_miners < 1 || num_miners > MAX_MINERS ||
        transactions_per_block < 1 || transactions_per_block > MAX_TRANSACTIONS_PER_BLOCK ||
        pool_capacity < (int)transactions_per_block || pool_capacity > MAX_POOL ||
        blockchain_capacity < 1) {
        fprintf(stderr, "Configuração inválida\n");
        exit(EXIT_FAILURE);
    }
}

void inicializar_memorias_partilhadas(SharedMemoryResources *shm) {
    shared = shm;
    // Transaction Pool
    shm->tx_pool_shmid = shmget(SHM_KEY_TX_POOL, sizeof(PoolShared), IPC_CREAT | 0666);
    if (shm->tx_pool_shmid < 0) {
        perror("Erro ao criar memória tx_pool");
        exit(EXIT_FAILURE);
    }

    shm->tx_pool = (PoolShared *)shmat(shm->tx_pool_shmid, NULL, 0);
    if (shm->tx_pool == (void *)-1) {
        perror("Erro ao associar memória partilhada tx_pool");
        exit(EXIT_FAILURE);
    }

    // Blockchain
    shm->blockchain_shmid = shmget(SHM_KEY_BLOCKCHAIN, blockchain_capacity * sizeof(TransactionBlock), IPC_CREAT | 0666);
    if (shm->blockchain_shmid < 0) {
        perror("Erro ao criar memória blockchain");
        exit(EXIT_FAILURE);
    }

    shm->blockchain = (TransactionBlock *) shmat(shm->blockchain_shmid, NULL, 0);
    if (shm->blockchain == (void *)-1) {
        perror("Erro ao associar memória blockchain");
        exit(EXIT_FAILURE);
    }

    PoolShared *pool = shm->tx_pool;
    memset(pool, 0, sizeof(*pool));
    if (init_shared_mutex(&pool->mutex) == -1 || init_shared_mutex(&pool->ledger_mutex) == -1) {
        fprintf(stderr, "Erro ao inicializar mutexes partilhados\n");
        exit(EXIT_FAILURE);
    }
    pool->pool_capacity = pool_capacity;
    pool->transactions_per_block = transactions_per_block;
    pool->blockchain_capacity = blockchain_capacity;
    pool->num_miners = num_miners;
    pool->running = 1;

    // Fila de mensagens
    msg_queue_id = msgget(MSG_QUEUE_KEY, IPC_CREAT | 0666);
    if (msg_queue_id < 0) {
        perror("Erro ao criar fila de mensagens");
        exit(EXIT_FAILURE);
    }
}

void create_validators() {
    if (validator_count == MAX_VALIDATORS) return;

    pid_t pid = fork();
    if (pid == 0) {
        // Verifique se o caminho para o binário "statistics" está correto
        if (execl("./Validator", "./Validator", NULL) == -1) {
            perror("Erro ao executar validator");
            exit(EXIT_FAILURE);
        }
    } else if (pid > 0) {
        validator_pids[validator_count++] = pid;
        log_event_validator("Processo Validator criado!");
    } else {
        perror("Erro ao criar processo Validator");
    }
}

void create_statistics() {
    pid_t pid = fork();
    if (pid == 0) {
        // Certifique-se de que o caminho para o binário está correto
        if (execl("./Statistics", "./Statistics", NULL) == -1) {
            perror("Erro ao executar statistics");
            exit(EXIT_FAILURE);
        }
    } else if (pid > 0) {
        statistics_pid = pid;
        log_event_statistics("Processo Statistics criado!");
    } else {
        perror("Erro ao criar processo Statistics");
    }
}

void verificar_e_criar_validadores(SharedMemoryResources *shm) {
    int pool_size = shm->tx_pool->pool_size;

    if (pool_size > THRESHOLD * pool_capacity) {
        create_validators();
    } else if (pool_size < LOW_THRESHOLD * pool_capacity && validator_count > 1) {
        stop_process(validator_pids[--validator_count]);
    }
}

void enviar_sigusr1_statistics() {
    if (statistics_pid > 0) {
        kill(statistics_pid, SIGUSR1);
        log_event_controller("SIGUSR1 enviado ao processo de estatísticas");
    }
}

int main() {
    install_signal_handler(SIGINT, handle_sigint);
    install_signal_handler(SIGTERM, handle_sigint);
    install_signal_handler(SIGUSR1, handle_dump_request);
    read_config();
    remove_stale_resources();
    inicializar_memorias_partilhadas(&shared_memory);

    create_validators();
    create_statistics();
    inicializar_miner(); // Poderia também receber ponteiros para shared_memory

    printf("Aguardando o comando para iniciar o TxGen e gerar transações...\n");

    fflush(stdout);

    while (!stop_requested) {
        sleep(1);
        if (dump_requested) {
            dump_requested = 0;
            enviar_sigusr1_statistics();
        }
        verificar_e_criar_validadores(&shared_memory);
    }

    shutdown_simulation();
    return 0;
}
