
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main()
{
    int sock;

    struct sockaddr_in receiver,transmitter;

    int packet;
    int max_packets;
    int window_size;
    int tt,tp,loss;

    int expected = 1;

    int receiver_time = 0;

    // Socket creation

    sock = socket(AF_INET,SOCK_DGRAM,0);

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = INADDR_ANY;

    if(bind(sock,(struct sockaddr *)&receiver,
            sizeof(receiver)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    socklen_t len = sizeof(transmitter);

    // Receive initial information

    recvfrom(sock,&max_packets,sizeof(max_packets),0,
             (struct sockaddr *)&transmitter,&len);

    recvfrom(sock,&window_size,sizeof(window_size),0,
             (struct sockaddr *)&transmitter,&len);

    recvfrom(sock,&tt,sizeof(tt),0,
             (struct sockaddr *)&transmitter,&len);

    recvfrom(sock,&tp,sizeof(tp),0,
             (struct sockaddr *)&transmitter,&len);

    recvfrom(sock,&loss,sizeof(loss),0,
             (struct sockaddr *)&transmitter,&len);

    // Receiver buffer

    int *buffer = calloc(max_packets + 1,sizeof(int));

    // Track simulated packet loss

    int *dropped = calloc(max_packets + 1,sizeof(int));

    if(buffer == NULL || dropped == NULL)
    {
        perror("Memory allocation failed");
        free(buffer);
        free(dropped);
        close(sock);
        return 1;
    }

    printf("Receiver Started\n");
    printf("Total Packets: %d\n",max_packets);
    printf("Receiver Window Size: %d\n\n",window_size);

    while(expected <= max_packets)
    {
        int result = recvfrom(sock,&packet,sizeof(packet),0,
                              (struct sockaddr *)&transmitter,&len);

        if(result <= 0)
            continue;

        // Update receiver timer

        receiver_time += tt + tp;

        printf("Receiver Timer: %d\n",receiver_time);

        // Simulate selected packet loss once

        if(packet == loss && dropped[packet] == 0)
        {
            dropped[packet] = 1;

            printf("Packet %d lost!\n\n",packet);

            continue;
        }

        // Check receiver window

        if(packet >= expected &&
           packet < expected + window_size &&
           packet <= max_packets)
        {
            if(buffer[packet] == 0)
            {
                buffer[packet] = 1;

                printf("Packet %d received and buffered\n",packet);
            }
            else
            {
                printf("Duplicate Packet %d received\n",packet);
            }

            // Send individual ACK

            sendto(sock,&packet,sizeof(packet),0,
                   (struct sockaddr *)&transmitter,len);

            printf("Individual ACK %d sent\n",packet);
            printf("Receiver Total Time: %d\n",receiver_time);

            // Deliver packets in correct order

            while(expected <= max_packets &&
                  buffer[expected] == 1)
            {
                printf("Packet %d delivered to network layer\n",
                       expected);

                expected++;
            }

            printf("\n");
        }
        else if(packet < expected)
        {
            // Duplicate packet: send ACK again

            sendto(sock,&packet,sizeof(packet),0,
                   (struct sockaddr *)&transmitter,len);

            printf("Duplicate ACK %d sent\n",packet);
            printf("Receiver Total Time: %d\n\n",receiver_time);
        }
        else
        {
            printf("Packet %d outside receiver window\n\n",packet);
        }
    }

    printf("All packets received successfully.\n");

    printf("\nFinal Receiver Timer: %d\n",receiver_time);
    printf("Total Receiver Time: %d\n",receiver_time);

    free(buffer);
    free(dropped);

    close(sock);

    return 0;
}
