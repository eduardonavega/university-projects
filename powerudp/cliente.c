// cliente.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "172.18.0.2"
#define SERVER_PORT 12345
#define PRE_SHARED_KEY "minha_chave_predefinida_123"

int main(int argc, char *argv[]) {
    const char *server_ip = argc > 1 ? argv[1] : SERVER_IP;
    int sock;
    struct sockaddr_in server_addr;

    // Criar socket TCP
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Erro ao criar socket");
        return 1;
    }

    // Configurar endereço do servidor
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Endereço inválido");
        close(sock);
        return 1;
    }

    // Conectar ao servidor
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Falha na conexão");
        close(sock);
        return 1;
    }

    printf("Ligado ao servidor %s:%d\n", server_ip, SERVER_PORT);

    // Enviar chave pré-definida
    if (send(sock, PRE_SHARED_KEY, strlen(PRE_SHARED_KEY), 0) < 0) {
        perror("Erro ao enviar chave");
        close(sock);
        return 1;
    }
    printf("Chave enviada para registo: %s\n", PRE_SHARED_KEY);

    // Ler resposta do servidor
    char buffer[128];
    int bytes_read = read(sock, buffer, sizeof(buffer) - 1);
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0';
        printf("Resposta do servidor: %s\n", buffer);
    } else {
        printf("Não foi possível ler resposta do servidor.\n");
    }

    close(sock);
    return 0;
}
