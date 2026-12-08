
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    char buffer[1024];

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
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
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    printf("Server waiting for message...\n");

    // Receive message from client
    recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
             (struct sockaddr *)&client, &len);

    buffer[sizeof(buffer) - 1] = '\0';

    printf("Client: %s\n", buffer);

    // Send reply to client
    strcpy(buffer, "Hello Client!");

    sendto(sock, buffer, strlen(buffer), 0,
           (struct sockaddr *)&client, len);

    printf("Reply sent to client.\n");

    close(sock);

    return 0;
}
