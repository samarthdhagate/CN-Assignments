#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8082
#define MAX 62

static int send_all(int sockfd, const char *data, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = send(sockfd, data + sent, len - sent, 0);
        if (n <= 0) {
            return -1;
        }
        sent += (size_t)n;
    }
    return 0;
}

int main(void) {
    int n, m;
    char router[MAX];
    char payload[8192];
    int offset = 0;

    printf("Enter number of routers (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of routers!\n");
        return 1;
    }
    offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "%d\n", n);

    printf("Enter router names: ");
    for (int i = 0; i < n; i++) {
        if (scanf(" %c", &router[i]) != 1) {
            printf("Invalid router name!\n");
            return 1;
        }
        offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "%c ", router[i]);
    }
    offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "\n");

    printf("Enter number of links: ");
    if (scanf("%d", &m) != 1 || m < 0) {
        printf("Invalid number of links!\n");
        return 1;
    }
    offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "%d\n", m);

    printf("Enter each link as: router1 router2 cost\n");
    for (int i = 0; i < m; i++) {
        char a, b;
        int w;
        if (scanf(" %c %c %d", &a, &b, &w) != 3) {
            printf("Invalid link input!\n");
            return 1;
        }
        offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "%c %c %d\n", a, b, w);
    }

    char src_name;
    printf("Enter source router: ");
    if (scanf(" %c", &src_name) != 1) {
        printf("Invalid source router!\n");
        return 1;
    }
    offset += snprintf(payload + offset, sizeof(payload) - (size_t)offset, "%c\n", src_name);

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

    if (send_all(sockfd, payload, (size_t)offset) == -1) {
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
