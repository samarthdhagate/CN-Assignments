
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_COUNT 5
#define TOTAL_MESSAGES 7

int main()
{
    int port[] = {9000, 9001, 9002, 9003, 9004};
    int hop[] = {3, 1, 0, 4, 2};

    int receiverSocket[PORT_COUNT];

    struct sockaddr_in receiverAddress;
    struct sockaddr_in transmitterAddress;

    socklen_t len;
    char buffer[256];

    int totalHop = sizeof(hop) / sizeof(hop[0]);

    // Display FHSS configuration
    printf("\n========== FREQUENCY HOPPING RECEIVER ==========\n");

    printf("Available Ports : ");
    for (int i = 0; i < PORT_COUNT; i++)
        printf("%d ", port[i]);

    printf("\nHopping Sequence: ");
    for (int i = 0; i < totalHop; i++)
        printf("%d ", hop[i]);

    printf("\n\n");

    // Create and bind five UDP sockets
    for (int i = 0; i < PORT_COUNT; i++)
    {
        receiverSocket[i] = socket(AF_INET, SOCK_DGRAM, 0);

        if (receiverSocket[i] < 0)
        {
            perror("Socket creation failed");
            for (int j = 0; j < i; j++)
                close(receiverSocket[j]);
            return 1;
        }

        memset(&receiverAddress, 0, sizeof(receiverAddress));

        receiverAddress.sin_family = AF_INET;
        receiverAddress.sin_port = htons(port[i]);
        receiverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

        if (bind(receiverSocket[i],
                 (struct sockaddr *)&receiverAddress,
                 sizeof(receiverAddress)) < 0)
        {
            perror("Bind failed");

            for (int j = 0; j <= i; j++)
                close(receiverSocket[j]);

            return 1;
        }
    }

    printf("All five UDP ports are successfully bound.\n");
    printf("Waiting for messages...\n\n");

    // Receive messages according to hopping sequence
    for (int i = 0; i < TOTAL_MESSAGES; i++)
    {
        int currentHop = hop[i % totalHop];

        len = sizeof(transmitterAddress);

        int received = recvfrom(receiverSocket[currentHop],
                                buffer,
                                sizeof(buffer) - 1,
                                0,
                                (struct sockaddr *)&transmitterAddress,
                                &len);

        if (received < 0)
        {
            perror("Receive failed");

            for (int j = 0; j < PORT_COUNT; j++)
                close(receiverSocket[j]);

            return 1;
        }

        buffer[received] = '\0';

        printf("Hop %d | Port: %d | Received: %s\n",
               i + 1, port[currentHop], buffer);
    }

    printf("\nReception Completed Successfully!\n");

    // Close all sockets
    for (int i = 0; i < PORT_COUNT; i++)
        close(receiverSocket[i]);

    return 0;
}
