
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    char buffer[1024] = "Hello Server!";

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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message to server
    sendto(sock, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server, len);

    printf("Message sent to server.\n");

    // Receive reply from server
    int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                     (struct sockaddr *)&server, &len);

    if (n < 0)
    {
        perror("Receive failed");
        close(sock);
        return 1;
    }

    buffer[n] = '\0';

    printf("Server: %s\n", buffer);

    close(sock);

    return 0;
}
