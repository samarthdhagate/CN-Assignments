#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <arpa/inet.h>

struct Subnet {
    int id, prefix, bits;
    uint64_t hosts, block, network, broadcast;
};

void printIP(uint64_t ip) {
    struct in_addr a;
    a.s_addr = htonl((uint32_t)ip);
    printf("%s", inet_ntoa(a));
}

int main() {
    char input[30], *slash, *end;
    int n, parentPrefix;

    printf("Enter Network (IP/CIDR): ");
    scanf("%29s", input);

    slash = strchr(input, '/');
    if (!slash) {
        printf("Invalid format!\n");
        return 1;
    }

    *slash = '\0';
    long p = strtol(slash + 1, &end, 10);

    struct in_addr addr;
    if (*end || p < 0 || p > 32 || inet_pton(AF_INET, input, &addr) != 1) {
        printf("Invalid network!\n");
        return 1;
    }

    parentPrefix = (int)p;
    uint64_t size = 1ULL << (32 - parentPrefix);
    uint64_t start = ntohl(addr.s_addr);
    uint64_t base = (start / size) * size;
    uint64_t limit = base + size - 1;

    printf("Enter number of subnets: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Invalid number of subnets!\n");
        return 1;
    }

    struct Subnet s[100];

    // Input and calculate subnet requirements
    for (int i = 0; i < n; i++) {
        s[i].id = i + 1;
        printf("Enter hosts for Subnet %d: ", i + 1);

        if (scanf("%" SCNu64, &s[i].hosts) != 1 ||
            s[i].hosts == 0 || s[i].hosts > 4294967293ULL) {
            printf("Invalid host requirement!\n");
            return 1;
        }

        uint64_t required = s[i].hosts + 2;
        s[i].block = 1;
        s[i].bits = 0;

        while (s[i].block < required) {
            s[i].block *= 2;
            s[i].bits++;
        }

        s[i].prefix = 32 - s[i].bits;

        if (s[i].prefix < parentPrefix || s[i].prefix > 30) {
            printf("Subnet cannot fit in parent network!\n");
            return 1;
        }
    }

    // Sort largest subnet first
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (s[i].hosts < s[j].hosts) {
                struct Subnet temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }

    // Allocate addresses
    uint64_t current = base;

    for (int i = 0; i < n; i++) {
        current = ((current + s[i].block - 1) / s[i].block) * s[i].block;

        s[i].network = current;
        s[i].broadcast = current + s[i].block - 1;

        if (s[i].broadcast > limit) {
            printf("ERROR: Not enough network space!\n");
            return 1;
        }

        current = s[i].broadcast + 1;
    }

    // Display calculations
    printf("\n========== STEP-BY-STEP SOLUTION ==========\n");

    for (int i = 0; i < n; i++) {
        printf("\n--- Subnet %d ---\n", s[i].id);

        printf("Required hosts       : %" PRIu64 "\n", s[i].hosts);
        printf("Hosts + 2            : %" PRIu64 "\n", s[i].hosts + 2);
        printf("Next power of 2      : %" PRIu64 "\n", s[i].block);
        printf("Host bits            : %d\n", s[i].bits);
        printf("CIDR                 : /%d\n", s[i].prefix);

        printf("Subnet Mask          : ");
        uint32_t mask = s[i].prefix == 0 ? 0 :
                        0xFFFFFFFFU << (32 - s[i].prefix);
        printIP(mask);

        printf("\nBlock Size           : %" PRIu64 "\n", s[i].block);

        printf("Network ID           : ");
        printIP(s[i].network);

        printf("\nFirst Host           : ");
        printIP(s[i].network + 1);

        printf("\nLast Host            : ");
        printIP(s[i].broadcast - 1);

        printf("\nBroadcast            : ");
        printIP(s[i].broadcast);

        printf("\n");
    }

    // Final summary
    printf("\n========== FINAL VLSM TABLE ==========\n");

    printf("%-8s %-18s %-18s %-18s %-18s %-6s\n",
           "Subnet", "Network ID", "First Host",
           "Last Host", "Broadcast", "CIDR");

    for (int i = 0; i < n; i++) {
        printf("%-8d ", s[i].id);
        printIP(s[i].network);
        printf("   ");
        printIP(s[i].network + 1);
        printf("   ");
        printIP(s[i].broadcast - 1);
        printf("   ");
        printIP(s[i].broadcast);
        printf("   /%d\n", s[i].prefix);
    }

    return 0;
}