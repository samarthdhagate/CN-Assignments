#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(void) {
    char network_str[64];
    int required;

    printf("Enter network (e.g., 192.168.1.0/24): ");
    if (scanf("%63s", network_str) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    printf("Enter required number of subnets: ");
    if (scanf("%d", &required) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    char request[128];
    int req_len = snprintf(request, sizeof(request), "%s %d\n", network_str, required);
    if (send(sockfd, request, (size_t)req_len, 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    char buffer[1024];
    ssize_t bytes;
    while ((bytes = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes] = '\0';
        printf("%s", buffer);
    }

    if (bytes == -1) {
        perror("recv");
    }

    close(sockfd);
    return 0;
}
