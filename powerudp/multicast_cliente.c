#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include "powerudp.h"

#define MULTICAST_IP "239.0.0.1"
#define MULTICAST_PORT MULTICAST_CONFIG_PORT

volatile sig_atomic_t running = 1;

void handle_signal(int sig) {
    running = 0;
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in local_addr;
    struct ip_mreq mreq;

    // Configurar handler para sinais
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    const char *server_ip = argc > 1 ? argv[1] : "172.18.0.2";
    if (init_protocol(server_ip, 12345, "minha_chave_predefinida_123") != 0) {
        fprintf(stderr, "Erro a inicializar protocolo\n");
        return EXIT_FAILURE;
    }

    // Criar socket UDP
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Permitir reutilização de endereço e porta
    int reuse = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt SO_REUSEADDR");
        close(sock);
        exit(EXIT_FAILURE);
    }

#ifdef SO_REUSEPORT
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt SO_REUSEPORT");
        close(sock);
        exit(EXIT_FAILURE);
    }
#endif

    // Configurar endereço local
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    local_addr.sin_port = htons(MULTICAST_PORT);

    // Bind do socket
    if (bind(sock, (struct sockaddr*)&local_addr, sizeof(local_addr)) < 0) {
        perror("bind");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Configurar subscrição no grupo multicast
    mreq.imr_multiaddr.s_addr = inet_addr(MULTICAST_IP);
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);
    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        perror("setsockopt IP_ADD_MEMBERSHIP");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Timeout de 1 segundo para recvfrom
    struct timeval tv = {1, 0};
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("setsockopt SO_RCVTIMEO");
    }

    printf("Aguardando mensagens multicast...\n");

    while (running) {
        ConfigMessage cfg;
        struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);

        ssize_t n = recvfrom(sock, &cfg, sizeof(cfg), 0,
                             (struct sockaddr*)&from, &fromlen);

        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                printf("[Multicast] Timeout sem mensagem recebida.\n");
                continue;
            }
            perror("recvfrom");
            continue;
        }

        if (n == sizeof(cfg)) {
            printf("Configuração multicast recebida:\n"
                   "  Retransmissão:     %s\n"
                   "  Backoff:           %s\n"
                   "  Sequenciamento:    %s\n"
                   "  Timeout base:      %d ms\n"
                   "  Tentativas máx.:   %d\n",
                   cfg.enable_retransmission ? "Ativado" : "Desativado",
                   cfg.enable_backoff ? "Ativado" : "Desativado",
                   cfg.enable_sequence ? "Ativado" : "Desativado",
                   ntohs(cfg.base_timeout),
                   cfg.max_retries);

            if (request_protocol_config(
                    cfg.enable_retransmission,
                    cfg.enable_backoff,
                    cfg.enable_sequence,
                    ntohs(cfg.base_timeout),
                    cfg.max_retries) == 0) {
                printf("Configuração aplicada com sucesso!\n");
            } else {
                printf("Erro ao aplicar configuração.\n");
            }
        } else {
            printf("Tamanho inesperado de mensagem multicast: %ld bytes (esperado %lu)\n",
                   n, sizeof(cfg));
        }
    }

    printf("Encerrando cliente multicast...\n");
    close(sock);
    close_protocol();
    return 0;
}
