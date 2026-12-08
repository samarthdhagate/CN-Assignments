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

    // Track whether the selected packet has already been dropped

    int *dropped = (int *)calloc(max_packets + 1,sizeof(int));

    printf("Receiver Started\n");
    printf("Total Packets: %d\n",max_packets);
    printf("Receiver Window Size: 1\n\n");

    while(expected <= max_packets)
    {
        int result = recvfrom(sock,&packet,sizeof(packet),0,
                              (struct sockaddr *)&transmitter,&len);

        if(result <= 0)
            continue;

        // Simulate packet loss once

        if(packet == loss && dropped[packet] == 0)
        {
            dropped[packet] = 1;

            printf("Packet %d lost!\n\n",packet);

            continue;
        }

        // Correct packet received

        if(packet == expected)
        {
            printf("Packet %d received successfully\n",packet);

            sendto(sock,&packet,sizeof(packet),0,
                   (struct sockaddr *)&transmitter,len);

            printf("Cumulative ACK %d sent\n\n",packet);

            expected++;
        }
        else
        {
            // Out-of-order packet rejected

            printf("Packet %d rejected (Expected %d)\n",
                   packet,expected);

            // Repeat the last correctly received ACK

            int ack = expected - 1;

            sendto(sock,&ack,sizeof(ack),0,
                   (struct sockaddr *)&transmitter,len);

            printf("Duplicate ACK %d sent\n\n",ack);
        }
    }

    printf("All packets received successfully.\n");

    free(dropped);

    close(sock);

    return 0;
}