#include "powerudp.h"
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>

#define BUFFER_SIZE 512
#define MCAST_IP "239.0.0.1"
#define MCAST_PORT MULTICAST_CONFIG_PORT

static volatile sig_atomic_t running = 1;
static const char *dest_ip = "172.18.0.5"; // IP do cliente 2

static ConfigMessage current_config = {1, 1, 1, 500, 5};
static volatile int config_updated = 0;

void handle_signal(int sig) {
    running = 0;
}

void *receiver_thread(void *arg) {
    char buffer[BUFFER_SIZE];
    while (running) {
        int received = receive_message(buffer, sizeof(buffer));
        if (received > 0) {
            printf("[Cliente 1 - Receiver] Mensagem recebida: %.*s\n", received, buffer);
        } else if (received < 0) {
            perror("receive_message");
        }
        usleep(10000);
    }
    return NULL;
}

void *sender_thread(void *arg) {
    const char *msg = "Mensagem do Cliente 1 com threads!";
    while (running) {
        if (send_message(dest_ip, msg, (int)strlen(msg)) == 0) {
            printf("[Cliente 1 - Sender] Mensagem enviada com sucesso!\n");
        } else {
            printf("[Cliente 1 - Sender] Erro ao enviar mensagem\n");
        }
        sleep(8);
    }
    return NULL;
}

void *multicast_receiver_thread(void *arg) {
    int sock = *((int *)arg);
    ConfigMessage cfg;

    struct timeval tv = {1, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    while (running) {
        ssize_t n = recvfrom(sock, &cfg, sizeof(cfg), 0, NULL, NULL);
        if (n == sizeof(cfg)) {
            printf("[Multicast] Configuração recebida: retransmission=%d, backoff=%d, sequence=%d, timeout=%d, retries=%d\n",
                   cfg.enable_retransmission, cfg.enable_backoff, cfg.enable_sequence,
                   ntohs(cfg.base_timeout), cfg.max_retries);
            current_config = cfg;
            config_updated = 1;
        } else if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
            perror("recvfrom multicast");
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    const char *server_ip = argc > 1 ? argv[1] : "172.18.0.2";
    if (argc > 2) dest_ip = argv[2];
    int loss = argc > 3 ? atoi(argv[3]) : 0;
    const char *psk = "minha_chave_predefinida_123";

    if (init_protocol(server_ip, 12345, psk) != 0) {
        fprintf(stderr, "Erro a inicializar protocolo\n");
        return 1;
    }

    request_protocol_config(1, 1, 1, 500, 5);
    inject_packet_loss(loss);

    // Socket Multicast
    int mcast_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (mcast_sock < 0) {
        perror("socket multicast");
        return 1;
    }

    int reuse = 1;
    if (setsockopt(mcast_sock, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt SO_REUSEADDR");
        close(mcast_sock);
        return 1;
    }
#ifdef SO_REUSEPORT
    if (setsockopt(mcast_sock, SOL_SOCKET, SO_REUSEPORT, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt SO_REUSEPORT");
        close(mcast_sock);
        return 1;
    }
#endif

    struct sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    local_addr.sin_port = htons(MCAST_PORT);

    if (bind(mcast_sock, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("bind multicast");
        close(mcast_sock);
        return 1;
    }

    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(MCAST_IP);
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);

    if (setsockopt(mcast_sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        perror("setsockopt IP_ADD_MEMBERSHIP");
        close(mcast_sock);
        return 1;
    }

    pthread_t recv_thread, send_thread, mcast_thread;

    if (pthread_create(&recv_thread, NULL, receiver_thread, NULL) != 0) {
        perror("pthread_create receiver");
        close(mcast_sock);
        return 1;
    }

    if (pthread_create(&send_thread, NULL, sender_thread, NULL) != 0) {
        perror("pthread_create sender");
        running = 0;
        pthread_join(recv_thread, NULL);
        close(mcast_sock);
        return 1;
    }

    if (pthread_create(&mcast_thread, NULL, multicast_receiver_thread, &mcast_sock) != 0) {
        perror("pthread_create multicast");
        running = 0;
        pthread_join(recv_thread, NULL);
        pthread_join(send_thread, NULL);
        close(mcast_sock);
        return 1;
    }

    printf("Cliente 1 iniciado. Pressione Ctrl+C para sair.\n");

    while (running) {
        if (config_updated) {
            if (request_protocol_config(
                    current_config.enable_retransmission,
                    current_config.enable_backoff,
                    current_config.enable_sequence,
                    ntohs(current_config.base_timeout),
                    current_config.max_retries) == 0) {
                printf("[Cliente 1] Configuração atualizada via multicast\n");
            } else {
                printf("[Cliente 1] Erro ao atualizar configuração\n");
            }
            config_updated = 0;
        }
        sleep(1);
    }

    printf("Encerrando Cliente 1...\n");
    running = 0;

    pthread_join(recv_thread, NULL);
    pthread_join(send_thread, NULL);
    pthread_join(mcast_thread, NULL);

    close_protocol();
    close(mcast_sock);

    return 0;
}
