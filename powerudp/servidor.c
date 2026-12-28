// servidor.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>
#include "powerudp.h"

#define PORT 12345
#define MAX_CLIENTS 5
#define BUFFER_SIZE 128
#define PRE_SHARED_KEY "minha_chave_predefinida_123"

static void handle_config_requests(int client_fd) {
    ConfigMessage cfg;

    while (recv(client_fd, &cfg, sizeof(cfg), MSG_WAITALL) == (ssize_t)sizeof(cfg)) {
        printf("Pedido de configuração: retransmissão=%d, backoff=%d, sequência=%d, timeout=%dms, tentativas=%d\n",
               cfg.enable_retransmission, cfg.enable_backoff, cfg.enable_sequence,
               ntohs(cfg.base_timeout), cfg.max_retries);
    }
}

static void *handle_client(void *arg) {
    int client_fd = *(int *)arg;
    char buffer[BUFFER_SIZE];
    free(arg);

    memset(buffer, 0, BUFFER_SIZE);

    // Receber mensagem do cliente (chave)
    ssize_t bytes_read = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0'; // garantir string terminada

        printf("Recebido pedido de registo: '%s'\n", buffer);

        // Validar chave pré-definida
        if (strcmp(buffer, PRE_SHARED_KEY) == 0) {
            char *msg = "Registo OK\n";
            send(client_fd, msg, strlen(msg), 0);
            printf("Cliente autenticado com sucesso.\n");
            handle_config_requests(client_fd);
        } else {
            char *msg = "Chave inválida\n";
            send(client_fd, msg, strlen(msg), 0);
            printf("Cliente com chave inválida.\n");
        }
    } else {
        printf("Erro ao ler dados do cliente.\n");
    }
    close(client_fd);
    return NULL;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    signal(SIGPIPE, SIG_IGN);
    setvbuf(stdout, NULL, _IOLBF, 0);

    // Criar socket TCP
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket falhou");
        exit(EXIT_FAILURE);
    }

    // Permitir reutilização da porta
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Configurar endereço do servidor
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // aceitar conexões em todas interfaces
    address.sin_port = htons(PORT);

    // Associar socket ao endereço
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind falhou");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Ouvir ligações
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen falhou");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Servidor TCP à escuta na porta %d...\n", PORT);

    while (1) {
        // Aceitar ligação de um cliente
        if ((client_fd = accept(server_fd, (struct sockaddr*)&address, &addr_len)) < 0) {
            perror("accept falhou");
            continue;
        }

        // Obter IP e porta do cliente
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &address.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Conexão de %s:%d\n", client_ip, ntohs(address.sin_port));

        int *client_arg = malloc(sizeof(int));
        pthread_t client_thread;
        if (!client_arg) {
            perror("malloc");
            close(client_fd);
            continue;
        }
        *client_arg = client_fd;

        if (pthread_create(&client_thread, NULL, handle_client, client_arg) != 0) {
            perror("pthread_create");
            free(client_arg);
            close(client_fd);
            continue;
        }
        pthread_detach(client_thread);
    }

    close(server_fd);
    return 0;
}
