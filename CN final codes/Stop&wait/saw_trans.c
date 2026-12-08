#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main()
{
    int sock;

    struct sockaddr_in receiver;
    int size=0,tp,tt,total_time=0;

    printf("Enter number of packets to transmit: ");
    scanf("%d",&size);

    printf("Enter Transmission Time: ");
    scanf("%d",&tt);

    printf("Enter Propagation Time: ");
    scanf("%d",&tp);

    if(size<=0 || tt<=0 || tp<0)
        return 1;

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    sock = socket(AF_INET,SOCK_DGRAM,0);

    int buffer=1;

    sendto(sock,&size,sizeof(size),0,
           (struct sockaddr *)&receiver,
           sizeof(receiver));

    sendto(sock,&tt,sizeof(tt),0,
           (struct sockaddr *)&receiver,
           sizeof(receiver));

    sendto(sock,&tp,sizeof(tp),0,
           (struct sockaddr *)&receiver,
           sizeof(receiver));

    int ack=0;
    socklen_t len = sizeof(receiver);

    do
    {
        sleep(tt);

        printf("\nSender Window: [%d]\n",buffer);

        printf("[T=%d] Packet %d sent to receiver\n",
               total_time+tt,buffer);

        sendto(sock,&buffer,sizeof(buffer),0,
               (struct sockaddr *)&receiver,
               sizeof(receiver));

        recvfrom(sock,&ack,sizeof(ack),0,
                 (struct sockaddr *)&receiver,
                 &len);

        total_time+=2*tt+2*tp;

        if(ack==1)
        {
            printf("[T=%d] ACK for Packet %d received\n",
                   total_time,buffer);

            buffer++;
        }

    }while(buffer<=size && ack==1);

    printf("\nTotal sender time: %d seconds\n",
           total_time);

    close(sock);

    return 0;
}