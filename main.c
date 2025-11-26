#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_socket;
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_address;

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9002);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) == -1 ) {
        printf("Ошибка привязки!\n");
        return 1;
    }

    listen(server_socket, 5);

    printf("Сервер запущен на порту 9002...\n");

    while (1)
    {
        printf("Ожидаем подключения...\n");

        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr*) &client_addr, &client_len);

        printf("Подключился клиент: %s:%d\n", inet_ntoa(client_addr.sin_addr),  htons(client_addr.sin_port));

        char buffer[256];
        int bytes_received = recv(client_socket, buffer, sizeof(buffer)-1, 0);
        buffer[bytes_received] = '\0';

        printf("Сообщение от клиента: %s\n", buffer);

        char response[256];
        snprintf(response, sizeof(response), 
                    "IP: %s. Порт: %d. Сообщение: %s", 
                    inet_ntoa(client_addr.sin_addr), 
                    ntohs(client_addr.sin_port), 
                    buffer);
        send(client_socket, response, strlen(response), 0);
        close(client_socket);
        printf("Соединение закрыто\n");
    }
    
    close(server_socket);
    return 0;
}