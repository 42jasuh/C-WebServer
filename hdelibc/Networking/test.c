#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>
#include "Server.h"

// 이전 방식: accept한 소켓마다 새 pthread 생성, 병렬 처리

void* handle_client(void* arg) {
    int client_socket = *(int*)arg;
    free(arg);

    char buffer[30000];
    read(client_socket, buffer, sizeof(buffer));
    printf("%s\n", buffer);

    const char *body = "HELLO WORLD\n";
    char response[1024];
    int response_len = snprintf(
        response, sizeof(response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "\r\n"
        "%s",
        strlen(body), body
    );
    write(client_socket, response, response_len);
    close(client_socket);

    return NULL;
}

void launch(struct Server *server)
{
    while (1) {
        printf("===== WAITING FOR CONNECTION =====\n");
        int address_length = sizeof(server->address);
        int* new_socket = malloc(sizeof(int));
        *new_socket = accept(server->socket, (struct sockaddr *)&server->address, (socklen_t *)&address_length);

        if (*new_socket < 0) {
            perror("accept");
            free(new_socket);
            continue;
        }

        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, new_socket) != 0) {
            perror("pthread_create");
            close(*new_socket);
            free(new_socket);
            continue;
        }
        pthread_detach(tid); // 스레드 자원 자동 회수
    }
}

int main(void)
{
    struct Server server = server_constructor(AF_INET, SOCK_STREAM, 0, INADDR_ANY, 8080, 10, launch);
    server.launch(&server);
}
