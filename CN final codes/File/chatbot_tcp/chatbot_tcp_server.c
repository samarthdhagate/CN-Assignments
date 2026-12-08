
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define SIZE 1024

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    char buffer[SIZE];

    // Create TCP socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(server_sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    // Listen for client
    if (listen(server_sock, 5) < 0)
    {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("Server waiting for client...\n");

    // Accept client connection
    client_sock = accept(server_sock, (struct sockaddr *)&client, &client_len);

    if (client_sock < 0)
    {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }

    printf("Client connected!\n");

    while (1)
    {
        memset(buffer, 0, SIZE);

        int n = recv(client_sock, buffer, SIZE - 1, 0);

        if (n <= 0)
        {
            printf("Client disconnected.\n");
            break;
        }

        buffer[n] = '\0';

        printf("\nClient: %s", buffer);

        if (strcmp(buffer, "exit") == 0)
            break;

        printf("Server: ");
        fgets(buffer, SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (send(client_sock, buffer, strlen(buffer), 0) < 0)
        {
            perror("Send failed");
            break;
        }

        if (strcmp(buffer, "exit") == 0)
            break;
    }

    close(client_sock);
    close(server_sock);

    return 0;
}
