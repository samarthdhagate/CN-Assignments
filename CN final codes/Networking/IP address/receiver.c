#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8083

static long long power_of_2(int exp) {
    long long power = 1;
    for (int i = 0; i < exp; i++) {
        power *= 2;
    }
    return power;
}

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

static void emit_fmt(int sockfd, const char *fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (len < 0) {
        return;
    }
    size_t to_send = (size_t)len < sizeof(buf) ? (size_t)len : sizeof(buf) - 1;
    printf("%s", buf);
    send_all(sockfd, buf, to_send);
}

static void handle_sender(int clientfd) {
    char ip[64];
    ssize_t n = recv(clientfd, ip, sizeof(ip) - 1, 0);
    if (n <= 0) {
        return;
    }
    ip[n] = '\0';

    /* Trim trailing whitespace/newlines if any */
    size_t len = strlen(ip);
    while (len > 0 && (ip[len - 1] == '\n' || ip[len - 1] == '\r' || ip[len - 1] == ' ')) {
        ip[--len] = '\0';
    }

    printf("Received IPv4 address: %s\n", ip);

    int a, b, c, d;
    char extra;
    if (sscanf(ip, "%d.%d.%d.%d%c", &a, &b, &c, &d, &extra) != 4 ||
        a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255) {
        emit_fmt(clientfd, "Invalid IP address\n");
        return;
    }

    int NID = -1, HID = -1, class_no = 0;
    long long networks = -1, hosts = -1;
    char DBA[32];

    if (a >= 1 && a <= 126) {
        class_no = 1;
        NID = 8;
        HID = 24;
        networks = 126;
        hosts = power_of_2(HID) - 2;
        snprintf(DBA, sizeof(DBA), "%d.255.255.255", a);
    } else if (a >= 128 && a <= 191) {
        class_no = 2;
        NID = 16;
        HID = 16;
        networks = power_of_2(14);
        hosts = power_of_2(HID) - 2;
        snprintf(DBA, sizeof(DBA), "%d.%d.255.255", a, b);
    } else if (a >= 192 && a <= 223) {
        class_no = 3;
        NID = 24;
        HID = 8;
        networks = power_of_2(21);
        hosts = power_of_2(HID) - 2;
        snprintf(DBA, sizeof(DBA), "%d.%d.%d.255", a, b, c);
    } else if (a >= 224 && a <= 239) {
        class_no = 4;
        snprintf(DBA, sizeof(DBA), "N/A");
    } else if (a >= 240 && a <= 255) {
        class_no = 5;
        snprintf(DBA, sizeof(DBA), "N/A");
    } else {
        emit_fmt(clientfd, "Reserved IP address\n");
        return;
    }

    char class_char = (class_no == 1) ? 'A' :
                      (class_no == 2) ? 'B' :
                      (class_no == 3) ? 'C' :
                      (class_no == 4) ? 'D' : 'E';

    emit_fmt(clientfd, "\nClass: %c\n", class_char);
    if (class_no <= 3) {
        emit_fmt(clientfd, "NID: %d\n", NID);
        emit_fmt(clientfd, "HID: %d\n", HID);
        emit_fmt(clientfd, "No of networks: %lld\n", networks);
        emit_fmt(clientfd, "No of hosts/network: %lld\n", hosts);
    } else {
        emit_fmt(clientfd, "NID: N/A\n");
        emit_fmt(clientfd, "HID: N/A\n");
        emit_fmt(clientfd, "No of networks: N/A\n");
        emit_fmt(clientfd, "No of hosts/network: N/A\n");
    }

    emit_fmt(clientfd, "LBA: 255.255.255.255\n");
    emit_fmt(clientfd, "DBA: %s\n", DBA);
}

int main(void) {
    int serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd == -1) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(serverfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(serverfd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind");
        close(serverfd);
        return 1;
    }

    if (listen(serverfd, 5) == -1) {
        perror("listen");
        close(serverfd);
        return 1;
    }

    printf("IP Address Receiver listening on port %d...\n", PORT);

    while (1) {
        int clientfd = accept(serverfd, NULL, NULL);
        if (clientfd == -1) {
            perror("accept");
            continue;
        }
        printf("Sender connected.\n");
        handle_sender(clientfd);
        close(clientfd);
        printf("Sender disconnected.\n");
    }

    close(serverfd);
    return 0;
}
