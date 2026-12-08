#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

static void decimal_to_bits(int num, int bits[], int start) {
    for (int i = 7; i >= 0; i--) {
        bits[start + i] = num % 2;
        num = num / 2;
    }
}

static int bits_to_decimal(const int bits[], int start) {
    int value = 0;
    for (int i = 0; i < 8; i++) {
        value = value * 2 + bits[start + i];
    }
    return value;
}

static void ip_to_bits(const int octet[], int bits[]) {
    for (int i = 0; i < 4; i++) {
        decimal_to_bits(octet[i], bits, i * 8);
    }
}

static int and_bit(int x, int y) {
    return (x == 1 && y == 1) ? 1 : 0;
}

static void make_mask(int prefix, int mask[]) {
    for (int i = 0; i < 32; i++) {
        mask[i] = (i < prefix) ? 1 : 0;
    }
}

static void format_ip(const int bits[], char *out, size_t out_size) {
    snprintf(out, out_size, "%d.%d.%d.%d",
             bits_to_decimal(bits, 0), bits_to_decimal(bits, 8),
             bits_to_decimal(bits, 16), bits_to_decimal(bits, 24));
}

static long long power_of_2(int n) {
    long long result = 1;
    for (int i = 0; i < n; i++) {
        result *= 2;
    }
    return result;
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

static int send_fmt(int sockfd, const char *fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (len < 0) {
        return -1;
    }
    size_t to_send = (size_t)len < sizeof(buf) ? (size_t)len : sizeof(buf) - 1;
    return send_all(sockfd, buf, to_send);
}

static void handle_client(int clientfd) {
    char req[256];
    ssize_t n = recv(clientfd, req, sizeof(req) - 1, 0);
    if (n <= 0) {
        return;
    }
    req[n] = '\0';

    int octet[4], prefix, required;
    if (sscanf(req, "%d.%d.%d.%d/%d %d",
               &octet[0], &octet[1], &octet[2], &octet[3], &prefix, &required) != 6) {
        send_fmt(clientfd, "Invalid network format!\n");
        return;
    }

    if (octet[0] < 0 || octet[0] > 255 || octet[1] < 0 || octet[1] > 255 ||
        octet[2] < 0 || octet[2] > 255 || octet[3] < 0 || octet[3] > 255 ||
        prefix < 0 || prefix > 32) {
        send_fmt(clientfd, "Invalid network or prefix!\n");
        return;
    }

    if (required <= 0) {
        send_fmt(clientfd, "Required number of subnets must be greater than zero!\n");
        return;
    }

    int borrowed_bits = 0;
    int total_subnets = 1;
    while (total_subnets < required && prefix + borrowed_bits < 30) {
        total_subnets *= 2;
        borrowed_bits++;
    }

    int new_prefix = prefix + borrowed_bits;
    if (total_subnets < required || new_prefix > 30) {
        send_fmt(clientfd, "Required subnets cannot fit within the /30 prefix limit!\n");
        return;
    }

    int ip[32], old_mask[32], new_mask[32], network[32];
    ip_to_bits(octet, ip);
    make_mask(prefix, old_mask);
    make_mask(new_prefix, new_mask);

    for (int i = 0; i < 32; i++) {
        network[i] = and_bit(ip[i], old_mask[i]);
    }

    long long total = power_of_2(32 - new_prefix);
    char net_str[32], mask_str[32];
    format_ip(network, net_str, sizeof(net_str));
    format_ip(new_mask, mask_str, sizeof(mask_str));

    send_fmt(clientfd,
             "\nBorrowed bits         : %d\n"
             "New prefix            : /%d\n"
             "Total possible subnets: %d\n\n"
             "Original network: %s/%d\n"
             "New subnet mask : %s (/%d)\n"
             "Hosts per subnet: %lld\n",
             borrowed_bits, new_prefix, total_subnets,
             net_str, prefix, mask_str, new_prefix, total - 2);

    for (int s = 0; s < required; s++) {
        int first[32], last[32], usable_first[32], usable_last[32];
        int sub_bits[32];
        int temp = s;

        for (int k = borrowed_bits - 1; k >= 0; k--) {
            sub_bits[k] = temp % 2;
            temp = temp / 2;
        }

        for (int i = 0; i < 32; i++) {
            if (i < prefix) {
                first[i] = network[i];
                last[i] = network[i];
            } else if (i < new_prefix) {
                first[i] = sub_bits[i - prefix];
                last[i] = sub_bits[i - prefix];
            } else {
                first[i] = 0;
                last[i] = 1;
            }
            usable_first[i] = first[i];
            usable_last[i] = last[i];
        }
        usable_first[31] = 1;
        usable_last[31] = 0;

        char f_str[32], l_str[32], uf_str[32], ul_str[32];
        format_ip(first, f_str, sizeof(f_str));
        format_ip(last, l_str, sizeof(l_str));
        format_ip(usable_first, uf_str, sizeof(uf_str));
        format_ip(usable_last, ul_str, sizeof(ul_str));

        send_fmt(clientfd,
                 "\nSubnet %d\n"
                 "  1st IP       : %s\n"
                 "  Last IP      : %s\n"
                 "  Usable range : %s - %s\n"
                 "  Subnet mask  : %s\n",
                 s + 1, f_str, l_str, uf_str, ul_str, mask_str);
    }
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

    printf("Fixed-Length Subnetting Server listening on port %d...\n", PORT);

    while (1) {
        int clientfd = accept(serverfd, NULL, NULL);
        if (clientfd == -1) {
            perror("accept");
            continue;
        }
        printf("Client connected.\n");
        handle_client(clientfd);
        close(clientfd);
        printf("Client disconnected.\n");
    }

    close(serverfd);
    return 0;
}
