#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<math.h>

int min(int x,int y)
{
    return (x < y) ? x : y;
}

int main()
{
    int sock;
    struct sockaddr_in receiver;
    socklen_t len = sizeof(receiver);

    int tt, tp, loss;
    int total_time = 0;
    int total_transmissions = 0;

    printf("Enter Transmission Time: ");
    scanf("%d",&tt);

    printf("Enter Propagation Time: ");
    scanf("%d",&tp);

    printf("Enter loss interval (every Nth packet lost once): ");
    scanf("%d",&loss);

    if(tt <= 0 || tp <= 0)
    {
        printf("Invalid transmission/propagation time.\n");
        return 1;
    }

    if(loss < 2)
        loss = 2;

    // Sliding window calculation

    int a = tp / tt;

    int max_packets = 1 + 2 * a;

    int bits = (int)floor(log2(max_packets));

    if(bits < 1)
    {
        printf("Insufficient sequence number space for GBN.\n");
        return 1;
    }

    int sequence_space = (int)pow(2,bits);

    int window_size = min(sequence_space - 1,max_packets);

    printf("\nMaximum Packets: %d\n",max_packets);
    printf("Sequence Number Bits: %d\n",bits);
    printf("Sequence Number Space: %d\n",sequence_space);
    printf("GBN Window Size: %d\n\n",window_size);

    // Socket creation

    sock = socket(AF_INET,SOCK_DGRAM,0);

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send initial information to receiver

    sendto(sock,&max_packets,sizeof(max_packets),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    sendto(sock,&window_size,sizeof(window_size),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    sendto(sock,&tt,sizeof(tt),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    sendto(sock,&tp,sizeof(tp),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    sendto(sock,&loss,sizeof(loss),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    // Set timeout

    struct timeval timeout;

    timeout.tv_sec = tt + 2 * tp;
    timeout.tv_usec = 0;

    setsockopt(sock,SOL_SOCKET,SO_RCVTIMEO,
               &timeout,sizeof(timeout));

    // GBN variables

    int base = 1;
    int next = 1;
    int cycle = 1;

    while(base <= max_packets)
    {
        // Send packets while window has space

        while(next <= max_packets &&
              next < base + window_size)
        {
            sleep(tt);
            total_time += tt;

            sendto(sock,&next,sizeof(next),0,
                   (struct sockaddr *)&receiver,sizeof(receiver));

            total_transmissions++;

            printf("Timer: %d\tCycle: %d\tBase: %d\tNext: %d\tSent packet %d\n",
                   total_time,cycle,base,next,next);

            next++;
        }

        // Wait for cumulative ACK

        int ack;

        int result = recvfrom(sock,&ack,sizeof(ack),0,
                              (struct sockaddr *)&receiver,&len);

        if(result > 0)
        {
            // Accept only a valid advancing cumulative ACK

            if(ack >= base && ack < next)
            {
                total_time += tp;

                printf("\nTimer: %d\tCycle: %d\tACK %d received (cumulative)\n",
                       total_time,cycle,ack);

                base = ack + 1;

                printf("Updated Base: %d\n",base);
            }
        }
        else
        {
            // Timeout: retransmit all outstanding packets

            printf("\nTimer: %d\tCycle: %d\tTIMEOUT!\n",
                   total_time,cycle);

            printf("Go-Back-N: Retransmitting window [%d to %d]\n",
                   base,next-1);

            for(int i = base; i < next; i++)
            {
                sleep(tt);
                total_time += tt;

                sendto(sock,&i,sizeof(i),0,
                       (struct sockaddr *)&receiver,sizeof(receiver));

                total_transmissions++;

                printf("Timer: %d\tCycle: %d\tRetransmitted packet %d\n",
                       total_time,cycle,i);
            }
        }

        cycle++;
    }

    printf("\nAll packets transmitted successfully.\n");

    printf("Total time required: %d\n",total_time);

    printf("Total transmissions (including retransmissions): %d\n",
           total_transmissions);

    close(sock);

    return 0;
}