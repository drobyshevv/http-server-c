#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9002); 
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Не могу подключиться к серверу!\n");
        return 1;
    }
    
    printf("Подключились к серверу!\n");
    
    char message[256] = "Привет, сервер! Я твой клиент!";
    send(client_socket, message, strlen(message), 0);
    printf("Отправили серверу: %s\n", message);
    
    char response[256];
    recv(client_socket, response, sizeof(response), 0);
    printf("Сервер ответил: %s\n", response);
    
    close(client_socket);
    
    return 0;
}