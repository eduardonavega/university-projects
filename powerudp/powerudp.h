#ifndef POWERUDP_H
#define POWERUDP_H

#include <stdint.h>

#define MAX_DATA_SIZE 512
#define MULTICAST_CONFIG_PORT 54322
#define SESSION_ID_SIZE 3

typedef enum {
    MSG_DATA = 1,
    MSG_ACK = 2,
    MSG_NACK = 3
} MessageType;

typedef struct {
    uint8_t enable_retransmission;
    uint8_t enable_backoff;
    uint8_t enable_sequence;
    uint16_t base_timeout; // ms (network byte order)
    uint8_t max_retries;
} ConfigMessage;

typedef struct {
    uint32_t seq_num;
    uint8_t msg_type;
    uint8_t session[SESSION_ID_SIZE];
} PowerUDPHeader;

typedef struct {
    PowerUDPHeader header;
    char data[MAX_DATA_SIZE];
    int data_len;
} PowerUDPMessage;

// API
int init_protocol(const char *server_ip, int server_port, const char *psk);
void close_protocol();

int request_protocol_config(int enable_retransmission, int enable_backoff, int enable_sequence,
                           uint16_t base_timeout, uint8_t max_retries);

int send_message(const char *destination_ip, const char *message, int len);
int receive_message(char *buffer, int bufsize);

int get_last_message_stats(int *retransmissions, int *delivery_time);
void inject_packet_loss(int probability);

#endif
