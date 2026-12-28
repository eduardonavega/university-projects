#include "powerudp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <errno.h>
#include <pthread.h>
#include <stddef.h>
#include <stdatomic.h>

#define SERVER_PORT_DEFAULT 12345
#define CLIENT_PORT_DEFAULT 54321
#define INBOX_CAPACITY 64
#define RECEIVE_TIMEOUT_MS 5000
#define POLL_INTERVAL_MS 200

static int tcp_sock = -1;
static int udp_sock = -1;

static struct sockaddr_in server_addr;

// Inicializa sem htons aqui (apenas valor "500")
static ConfigMessage current_config = {1,1,1,500,5};

static uint32_t seq_send = 0;
static uint32_t seq_recv = 0;
static uint8_t local_session[SESSION_ID_SIZE];
static uint8_t peer_session[SESSION_ID_SIZE];
static int peer_known = 0;

typedef struct {
    char data[MAX_DATA_SIZE];
    int len;
} InboxEntry;

typedef enum { REPLY_NONE, REPLY_ACK, REPLY_NACK } ReplyState;

static InboxEntry inbox[INBOX_CAPACITY];
static int inbox_head = 0;
static int inbox_count = 0;
static ReplyState reply_state = REPLY_NONE;

static pthread_mutex_t state_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t send_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t inbox_ready;
static pthread_cond_t reply_ready;
static pthread_t network_thread;
static atomic_int network_running = 0;

static int last_retransmissions = 0;
static int last_delivery_time = 0; // ms

static int packet_loss_probability = 0;

static int should_drop_packet() {
    if (packet_loss_probability == 0) return 0;
    return (rand() % 100) < packet_loss_probability;
}

static void deadline_after(struct timespec *deadline, int milliseconds) {
    clock_gettime(CLOCK_MONOTONIC, deadline);
    deadline->tv_sec += milliseconds / 1000;
    deadline->tv_nsec += (long)(milliseconds % 1000) * 1000000L;
    if (deadline->tv_nsec >= 1000000000L) {
        deadline->tv_sec++;
        deadline->tv_nsec -= 1000000000L;
    }
}

static int elapsed_ms(const struct timespec *start) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (int)((now.tv_sec - start->tv_sec) * 1000 + (now.tv_nsec - start->tv_nsec) / 1000000);
}

static void send_reply(MessageType type, const PowerUDPHeader *received, const struct sockaddr_in *to) {
    PowerUDPHeader reply = *received;
    reply.msg_type = type;
    sendto(udp_sock, &reply, sizeof(reply), 0, (const struct sockaddr *)to, sizeof(*to));
}

static void handle_data(const PowerUDPMessage *msg, int len, const struct sockaddr_in *from) {
    uint32_t sequence = ntohl(msg->header.seq_num);

    if (!peer_known || memcmp(peer_session, msg->header.session, SESSION_ID_SIZE) != 0) {
        memcpy(peer_session, msg->header.session, SESSION_ID_SIZE);
        peer_known = 1;
        seq_recv = sequence;
    }

    if (sequence < seq_recv) {
        send_reply(MSG_ACK, &msg->header, from);
        return;
    }
    if (inbox_count == INBOX_CAPACITY) return;
    if (current_config.enable_sequence && sequence != seq_recv) {
        send_reply(MSG_NACK, &msg->header, from);
        return;
    }

    InboxEntry *entry = &inbox[(inbox_head + inbox_count) % INBOX_CAPACITY];
    memcpy(entry->data, msg->data, len);
    entry->len = len;
    inbox_count++;
    seq_recv = sequence + 1;
    pthread_cond_signal(&inbox_ready);
    send_reply(MSG_ACK, &msg->header, from);
}

static void *network_loop(void *arg) {
    (void)arg;

    while (network_running) {
        PowerUDPMessage msg;
        struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);
        ssize_t received = recvfrom(udp_sock, &msg, offsetof(PowerUDPMessage, data_len), 0,
                                    (struct sockaddr *)&from, &fromlen);
        if (received < (ssize_t)sizeof(PowerUDPHeader)) continue;

        pthread_mutex_lock(&state_mutex);
        if (msg.header.msg_type == MSG_DATA) {
            handle_data(&msg, (int)(received - sizeof(PowerUDPHeader)), &from);
        } else if (ntohl(msg.header.seq_num) == seq_send &&
                   memcmp(msg.header.session, local_session, SESSION_ID_SIZE) == 0) {
            if (msg.header.msg_type == MSG_ACK) reply_state = REPLY_ACK;
            if (msg.header.msg_type == MSG_NACK) reply_state = REPLY_NACK;
            pthread_cond_signal(&reply_ready);
        }
        pthread_mutex_unlock(&state_mutex);
    }
    return NULL;
}

static int start_network_thread(void) {
    struct timeval timeout = {0, POLL_INTERVAL_MS * 1000};
    if (setsockopt(udp_sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) return -1;

    pthread_condattr_t attributes;
    pthread_condattr_init(&attributes);
    pthread_condattr_setclock(&attributes, CLOCK_MONOTONIC);
    pthread_cond_init(&inbox_ready, &attributes);
    pthread_cond_init(&reply_ready, &attributes);
    pthread_condattr_destroy(&attributes);

    network_running = 1;
    if (pthread_create(&network_thread, NULL, network_loop, NULL) != 0) {
        network_running = 0;
        return -1;
    }
    return 0;
}

int init_protocol(const char *server_ip, int server_port, const char *psk) {
    tcp_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_sock < 0) { perror("TCP socket"); return -1; }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(tcp_sock);
        return -1;
    }

    if (connect(tcp_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(tcp_sock);
        return -1;
    }

    if (send(tcp_sock, psk, strlen(psk), 0) < 0) {
        perror("send psk");
        close(tcp_sock);
        return -1;
    }

    char buf[64];
    int n = recv(tcp_sock, buf, sizeof(buf)-1, 0);
    if (n <= 0) {
        perror("recv psk response");
        close(tcp_sock);
        return -1;
    }
    buf[n] = '\0';
    if (strstr(buf, "OK") == NULL) {
        fprintf(stderr, "Registo falhou: %s\n", buf);
        close(tcp_sock);
        return -1;
    }

    udp_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_sock < 0) { perror("UDP socket"); close(tcp_sock); return -1; }

    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(CLIENT_PORT_DEFAULT);

    if (bind(udp_sock, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
        perror("bind udp");
        close(tcp_sock);
        close(udp_sock);
        return -1;
    }

    // Aqui converte para network byte order após a inicialização
    current_config.base_timeout = htons(current_config.base_timeout);

    srand(time(NULL) ^ getpid());
    for (int i = 0; i < SESSION_ID_SIZE; i++) local_session[i] = rand() % 256;

    if (start_network_thread() < 0) {
        perror("network thread");
        close(tcp_sock);
        close(udp_sock);
        tcp_sock = udp_sock = -1;
        return -1;
    }
    return 0;
}

void close_protocol() {
    if (network_running) {
        network_running = 0;
        pthread_join(network_thread, NULL);
    }
    if (tcp_sock >= 0) close(tcp_sock);
    if (udp_sock >= 0) close(udp_sock);
    tcp_sock = udp_sock = -1;
}

int request_protocol_config(int enable_retransmission, int enable_backoff, int enable_sequence,
                            uint16_t base_timeout, uint8_t max_retries) {
    if (tcp_sock < 0) return -1;

    ConfigMessage cfg;
    memset(&cfg, 0, sizeof(cfg));
    cfg.enable_retransmission = enable_retransmission ? 1 : 0;
    cfg.enable_backoff = enable_backoff ? 1 : 0;
    cfg.enable_sequence = enable_sequence ? 1 : 0;
    cfg.base_timeout = htons(base_timeout);
    cfg.max_retries = max_retries;

    int sent = send(tcp_sock, &cfg, sizeof(cfg), MSG_NOSIGNAL);
    if (sent != sizeof(cfg)) return -1;

    pthread_mutex_lock(&state_mutex);
    current_config = cfg;
    pthread_mutex_unlock(&state_mutex);
    return 0;
}

int send_message(const char *destination_ip, const char *message, int len) {
    if (udp_sock < 0) return -1;

    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(CLIENT_PORT_DEFAULT);
    if (inet_pton(AF_INET, destination_ip, &dest_addr.sin_addr) <= 0) return -1;

    pthread_mutex_lock(&send_mutex);
    pthread_mutex_lock(&state_mutex);

    ConfigMessage config = current_config;
    PowerUDPMessage msg;
    memset(&msg, 0, sizeof(msg));
    msg.header.seq_num = htonl(seq_send);
    msg.header.msg_type = MSG_DATA;
    memcpy(msg.header.session, local_session, SESSION_ID_SIZE);
    msg.data_len = len > MAX_DATA_SIZE ? MAX_DATA_SIZE : len;
    memcpy(msg.data, message, msg.data_len);

    int max_retries = config.enable_retransmission ? config.max_retries : 0;
    int timeout = ntohs(config.base_timeout);
    int delivered = 0;
    struct timespec start;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int attempt = 0; attempt <= max_retries && !delivered; attempt++) {
        reply_state = REPLY_NONE;

        if (!should_drop_packet()) {
            sendto(udp_sock, &msg, sizeof(PowerUDPHeader) + msg.data_len, 0,
                   (struct sockaddr*)&dest_addr, sizeof(dest_addr));
        } else {
            printf("[Simulação] Pacote perdido no envio\n");
        }

        struct timespec deadline;
        deadline_after(&deadline, timeout);
        int status = 0;
        while (reply_state != REPLY_ACK && status == 0) {
            status = pthread_cond_timedwait(&reply_ready, &state_mutex, &deadline);
        }

        delivered = reply_state == REPLY_ACK;
        last_retransmissions = attempt;
        if (config.enable_backoff) timeout *= 2;
    }

    if (delivered) {
        seq_send++;
        last_delivery_time = elapsed_ms(&start);
    }

    pthread_mutex_unlock(&state_mutex);
    pthread_mutex_unlock(&send_mutex);

    if (delivered) return 0;
    if (max_retries > 0) printf("Falha: máximo de retransmissões atingido\n");
    return -1;
}

int receive_message(char *buffer, int bufsize) {
    if (udp_sock < 0) return -1;

    struct timespec deadline;
    deadline_after(&deadline, RECEIVE_TIMEOUT_MS); // timeout de 5 segundos

    pthread_mutex_lock(&state_mutex);
    int status = 0;
    while (inbox_count == 0 && status == 0) {
        status = pthread_cond_timedwait(&inbox_ready, &state_mutex, &deadline);
    }

    int copy_len = 0;
    if (inbox_count > 0) {
        InboxEntry *entry = &inbox[inbox_head];
        copy_len = entry->len;
        if (copy_len > bufsize) copy_len = bufsize;
        memcpy(buffer, entry->data, copy_len);
        inbox_head = (inbox_head + 1) % INBOX_CAPACITY;
        inbox_count--;
    }
    pthread_mutex_unlock(&state_mutex);

    return copy_len;
}

int get_last_message_stats(int *retransmissions, int *delivery_time) {
    if (retransmissions) *retransmissions = last_retransmissions;
    if (delivery_time) *delivery_time = last_delivery_time;
    return 0;
}

void inject_packet_loss(int probability) {
    if (probability < 0) probability = 0;
    if (probability > 100) probability = 100;
    packet_loss_probability = probability;
}
