
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define SIZE 1024

int main()
{
    int sock;
    struct sockaddr_in server;
    char buffer[SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("Connected to server\n");

    /* Send message to server */
    strcpy(buffer, "Hello Server!");

    send(sock, buffer, strlen(buffer), 0);

    printf("Hello message sent to server\n");

    /* Receive reply from server */
    int n = recv(sock, buffer, SIZE - 1, 0);

    if (n <= 0) {
        printf("Server disconnected\n");
        close(sock);
        return 1;
    }

    buffer[n] = '\0';
    printf("Server: %s\n", buffer);

    close(sock);

    return 0;
}
