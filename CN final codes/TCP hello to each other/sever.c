
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define SIZE 1024

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[SIZE];

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock < 0) {
        perror("Socket creation failed");
        return 1;
    }
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    if (listen(server_sock, 5) < 0) {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("Server waiting for client...\n");

    client_sock = accept(server_sock,
                         (struct sockaddr *)&client,
                         &client_len);

    if (client_sock < 0) {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }

    printf("Client connected\n");

    /* Receive message from client */
    int n = recv(client_sock, buffer, SIZE - 1, 0);

    if (n <= 0) {
        printf("Client disconnected\n");
        close(client_sock);
        close(server_sock);
        return 1;
    }

    buffer[n] = '\0';
    printf("Client: %s\n", buffer);

    /* Send reply to client */
    strcpy(buffer, "Hello Client!");

    send(client_sock, buffer, strlen(buffer), 0);

    printf("Hello message sent to client\n");

    close(client_sock);
    close(server_sock);

    return 0;
}
