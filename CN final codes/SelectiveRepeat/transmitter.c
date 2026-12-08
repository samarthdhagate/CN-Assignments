
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/time.h>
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

    int tt,tp,loss;

    int total_time = 0;
    int total_transmissions = 0;

    printf("Enter Transmission Time: ");
    scanf("%d",&tt);

    printf("Enter Propagation Time: ");
    scanf("%d",&tp);

    printf("Enter loss packet number (lost once): ");
    scanf("%d",&loss);

    if(tt <= 0 || tp <= 0)
    {
        printf("Invalid transmission/propagation time.\n");
        return 1;
    }

    if(loss < 1)
        loss = 1;

    // Sliding window calculation

    int a = tp / tt;

    int max_packets = 1 + 2 * a;

    int bits = 0;

    while(pow(2,bits + 1) <= max_packets)
        bits++;

    if(bits < 1)
    {
        printf("Insufficient sequence number space.\n");
        return 1;
    }

    int sequence_space = (int)pow(2,bits);

    // Selective Repeat window formula

    int window_size = min(sequence_space / 2,max_packets);

    printf("\nMaximum Packets: %d\n",max_packets);
    printf("Sequence Number Bits: %d\n",bits);
    printf("Sequence Number Space: %d\n",sequence_space);
    printf("SR Sender Window Size: %d\n",window_size);
    printf("SR Receiver Window Size: %d\n\n",window_size);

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

    // Send initial information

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

    // Sender buffer

    int *acked = calloc(max_packets + 1,sizeof(int));

    if(acked == NULL)
    {
        perror("Memory allocation failed");
        close(sock);
        return 1;
    }

    // SR variables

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

        // Wait for individual ACK

        int ack;

        int result = recvfrom(sock,&ack,sizeof(ack),0,
                              (struct sockaddr *)&receiver,&len);

        if(result > 0)
        {
            // Accept valid individual ACK

            if(ack >= base && ack < next && ack <= max_packets)
            {
                if(acked[ack] == 0)
                {
                    acked[ack] = 1;

                    total_time += tp;

                    printf("\nTimer: %d\tCycle: %d\tIndividual ACK %d received\n",
                           total_time,cycle,ack);
                }

                // Slide window over consecutively ACKed packets

                while(base <= max_packets && acked[base] == 1)
                {
                    base++;
                }

                printf("Updated Base: %d\n\n",base);
            }
        }
        else
        {
            // Timeout: retransmit only unACKed packets

            printf("\nTimer: %d\tCycle: %d\tTIMEOUT!\n",
                   total_time,cycle);

            printf("Selective Repeat: Retransmitting unACKed packets\n");

            for(int i = base; i < next; i++)
            {
                if(acked[i] == 0)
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

            printf("\n");
        }

        cycle++;
    }

    printf("\nAll packets transmitted successfully.\n");

    printf("Total time required: %d\n",total_time);

    printf("Total transmissions (including retransmissions): %d\n",
           total_transmissions);

    free(acked);

    close(sock);

    return 0;
}
