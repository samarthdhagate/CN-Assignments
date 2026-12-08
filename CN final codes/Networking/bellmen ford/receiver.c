#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8082
#define INF 9999
#define MAX 62

static char router[MAX];

static int get_index(char name, int n) {
    for (int i = 0; i < n; i++) {
        if (router[i] == name) {
            return i;
        }
    }
    return -1;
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

static void emit_table(int sockfd, int n, const int dist[], const int parent[]) {
    emit_fmt(sockfd, "  V | d    | p\n");
    for (int i = 0; i < n; i++) {
        emit_fmt(sockfd, "  %c | ", router[i]);
        if (dist[i] == INF) {
            emit_fmt(sockfd, "%-4s | ", "INF");
        } else {
            emit_fmt(sockfd, "%-4d | ", dist[i]);
        }
        if (parent[i] == -1) {
            emit_fmt(sockfd, "-\n");
        } else {
            emit_fmt(sockfd, "%c\n", router[parent[i]]);
        }
    }
}

static void emit_path(int sockfd, const int parent[], int v) {
    if (parent[v] == -1) {
        emit_fmt(sockfd, "%c", router[v]);
        return;
    }
    emit_path(sockfd, parent, parent[v]);
    emit_fmt(sockfd, " -> %c", router[v]);
}

static void handle_sender(int clientfd) {
    char req[8192];
    size_t total = 0;
    while (total < sizeof(req) - 1) {
        ssize_t n = recv(clientfd, req + total, sizeof(req) - 1 - total, 0);
        if (n <= 0) {
            break;
        }
        total += (size_t)n;
    }
    req[total] = '\0';

    if (total == 0) {
        return;
    }

    char *cursor = req;
    int consumed = 0;
    int n, m;
    int cost[MAX][MAX], dist[MAX], parent[MAX];

    if (sscanf(cursor, "%d%n", &n, &consumed) != 1 || n <= 0 || n > MAX) {
        emit_fmt(clientfd, "Invalid number of routers!\n");
        return;
    }
    cursor += consumed;

    for (int i = 0; i < n; i++) {
        if (sscanf(cursor, " %c%n", &router[i], &consumed) != 1) {
            emit_fmt(clientfd, "Invalid router names!\n");
            return;
        }
        cursor += consumed;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cost[i][j] = INF;
        }
    }

    if (sscanf(cursor, "%d%n", &m, &consumed) != 1 || m < 0) {
        emit_fmt(clientfd, "Invalid number of links!\n");
        return;
    }
    cursor += consumed;

    for (int i = 0; i < m; i++) {
        char a, b;
        int w;
        if (sscanf(cursor, " %c %c %d%n", &a, &b, &w, &consumed) != 3) {
            emit_fmt(clientfd, "Invalid link data!\n");
            return;
        }
        cursor += consumed;

        int u = get_index(a, n);
        int v = get_index(b, n);
        if (u == -1 || v == -1) {
            emit_fmt(clientfd, "Unknown router in link %c -> %c!\n", a, b);
            return;
        }
        cost[u][v] = w;
    }

    char src_name;
    if (sscanf(cursor, " %c%n", &src_name, &consumed) != 1) {
        emit_fmt(clientfd, "Invalid source router!\n");
        return;
    }
    int src = get_index(src_name, n);
    if (src == -1) {
        emit_fmt(clientfd, "Unknown source router %c!\n", src_name);
        return;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    emit_fmt(clientfd, "\nInitial table\n");
    emit_table(clientfd, n, dist, parent);

    for (int iter = 1; iter <= n - 1; iter++) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (cost[u][v] != INF && dist[u] != INF && dist[v] > dist[u] + cost[u][v]) {
                    dist[v] = dist[u] + cost[u][v];
                    parent[v] = u;
                }
            }
        }
        emit_fmt(clientfd, "\nAfter iteration %d\n", iter);
        emit_table(clientfd, n, dist, parent);
    }

    int cycle = 0;
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (cost[u][v] != INF && dist[u] != INF && dist[v] > dist[u] + cost[u][v]) {
                cycle = 1;
            }
        }
    }

    if (cycle) {
        emit_fmt(clientfd, "\nNegative weight cycle detected\n");
        return;
    }

    emit_fmt(clientfd, "\nNo negative weight cycle\n");
    emit_fmt(clientfd, "\nFinal table (source %c)\n", src_name);
    emit_fmt(clientfd, "Router | Distance | Path\n");

    for (int i = 0; i < n; i++) {
        emit_fmt(clientfd, "%-6c | ", router[i]);
        if (dist[i] == INF) {
            emit_fmt(clientfd, "%-8s | unreachable\n", "INF");
        } else {
            emit_fmt(clientfd, "%-8d | ", dist[i]);
            emit_path(clientfd, parent, i);
            emit_fmt(clientfd, "\n");
        }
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

    printf("Bellman-Ford Receiver listening on port %d...\n", PORT);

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
