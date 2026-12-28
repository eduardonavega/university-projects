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
#define TTL 1 // Time-to-live para pacotes multicast (1 = só rede local)

volatile sig_atomic_t running = 1;

void handle_signal(int sig) {
    running = 0;
}

int main() {
    int sock;
    struct sockaddr_in multicast_addr;

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    // Criar socket UDP
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configurar TTL
    unsigned char ttl = TTL;
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
        perror("setsockopt IP_MULTICAST_TTL");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Permitir reutilização
    int reuse = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt SO_REUSEADDR");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Configurar interface de saída multicast (opcional, mas evita "Network unreachable")
    struct in_addr local_interface;
    local_interface.s_addr = htonl(INADDR_ANY); // sistema escolhe a interface padrão
    if (setsockopt(sock, IPPROTO_IP, IP_MULTICAST_IF, &local_interface, sizeof(local_interface)) < 0) {
        perror("setsockopt IP_MULTICAST_IF");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Configurar endereço multicast de destino
    memset(&multicast_addr, 0, sizeof(multicast_addr));
    multicast_addr.sin_family = AF_INET;
    multicast_addr.sin_addr.s_addr = inet_addr(MULTICAST_IP);
    multicast_addr.sin_port = htons(MULTICAST_PORT);

    printf("Servidor multicast iniciado. Enviando configuração a cada 2 segundos...\n");

    // Configuração padrão a enviar
    ConfigMessage cfg = {
        .enable_retransmission = 1,
        .enable_backoff = 1,
        .enable_sequence = 1,
        .base_timeout = htons(500), // importante usar htons!
        .max_retries = 5
    };

    while (running) {
        ssize_t sent = sendto(sock, &cfg, sizeof(cfg), 0,
                              (struct sockaddr *)&multicast_addr, sizeof(multicast_addr));

        if (sent < 0) {
            perror("Erro ao enviar configuração multicast");
        } else {
            printf("[Servidor] Configuração enviada (retransmissão=%d, backoff=%d, seq=%d, timeout=%dms, tentativas=%d)\n",
                   cfg.enable_retransmission, cfg.enable_backoff, cfg.enable_sequence,
                   ntohs(cfg.base_timeout), cfg.max_retries);
        }

        sleep(2);
    }

    printf("Encerrando servidor multicast...\n");
    close(sock);
    return 0;
}
