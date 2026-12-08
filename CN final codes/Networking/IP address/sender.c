#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8083

int main(void) {
    char ip[50];

    printf("Enter IPv4 address: ");
    if (scanf("%49s", ip) != 1) {
        printf("Invalid input\n");
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in receiver_addr;
    memset(&receiver_addr, 0, sizeof(receiver_addr));
    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(PORT);
    receiver_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&receiver_addr, sizeof(receiver_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    if (send(sockfd, ip, strlen(ip), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }
    shutdown(sockfd, SHUT_WR);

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
