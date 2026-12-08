
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define SIZE 1024

int main()
{
    int sockfd;
    struct sockaddr_in server;

    char buffer[SIZE];

    // Create TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    printf("Connected to server!\n");

    while (1)
    {
        printf("\nClient: ");

        if (fgets(buffer, SIZE, stdin) == NULL)
            break;

        buffer[strcspn(buffer, "\n")] = '\0';

        // Send message to server
        if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        {
            perror("Send failed");
            break;
        }

        if (strcmp(buffer, "exit") == 0)
            break;

        // Receive server reply
        memset(buffer, 0, SIZE);

        int n = recv(sockfd, buffer, SIZE - 1, 0);

        if (n <= 0)
        {
            printf("Server disconnected.\n");
            break;
        }

        buffer[n] = '\0';

        printf("Server: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0)
            break;
    }

    close(sockfd);

    return 0;
}
