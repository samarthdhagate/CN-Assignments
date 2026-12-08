
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_COUNT 5

int main()
{
    int port[] = {9000, 9001, 9002, 9003, 9004};
    int hop[] = {3, 1, 0, 4, 2};

    char *reply[] = {
        "Hello",
        ", ",
        "My ",
        "name ",
        "is ",
        "Om ",
        "Reddy"
    };

    int transmitterSocket[PORT_COUNT];

    struct sockaddr_in receiverAddress[PORT_COUNT];

    int totalHop = sizeof(hop) / sizeof(hop[0]);
    int totalMsg = sizeof(reply) / sizeof(reply[0]);

    // Display FHSS configuration
    printf("\n========== FREQUENCY HOPPING TRANSMITTER ==========\n");

    printf("Available Ports : ");
    for (int i = 0; i < PORT_COUNT; i++)
        printf("%d ", port[i]);

    printf("\nHopping Sequence: ");
    for (int i = 0; i < totalHop; i++)
        printf("%d ", hop[i]);

    printf("\n\nStarting Transmission...\n\n");

    // Create five UDP sockets and configure destinations
    for (int i = 0; i < PORT_COUNT; i++)
    {
        transmitterSocket[i] = socket(AF_INET, SOCK_DGRAM, 0);

        if (transmitterSocket[i] < 0)
        {
            perror("Socket creation failed");

            for (int j = 0; j < i; j++)
                close(transmitterSocket[j]);

            return 1;
        }

        memset(&receiverAddress[i], 0, sizeof(receiverAddress[i]));

        receiverAddress[i].sin_family = AF_INET;
        receiverAddress[i].sin_port = htons(port[i]);
        receiverAddress[i].sin_addr.s_addr =
            htonl(INADDR_LOOPBACK);
    }

    // Send messages according to hopping sequence
    for (int i = 0; i < totalMsg; i++)
    {
        int currentHop = hop[i % totalHop];

        int sent = sendto(transmitterSocket[currentHop],
                          reply[i],
                          strlen(reply[i]) + 1,
                          0,
                          (struct sockaddr *)&receiverAddress[currentHop],
                          sizeof(receiverAddress[currentHop]));

        if (sent < 0)
        {
            perror("Send failed");

            for (int j = 0; j < PORT_COUNT; j++)
                close(transmitterSocket[j]);

            return 1;
        }

        printf("Hop %d | Port: %d | Sent: %s\n",
               i + 1, port[currentHop], reply[i]);

        sleep(1);
    }

    printf("\nTransmission Completed Successfully!\n");

    // Close all sockets
    for (int i = 0; i < PORT_COUNT; i++)
        close(transmitterSocket[i]);

    return 0;
}
