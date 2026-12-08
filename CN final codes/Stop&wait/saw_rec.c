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
    struct sockaddr_in sender,receiver;

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = INADDR_ANY;

    sock = socket(AF_INET,SOCK_DGRAM,0);

    bind(sock,
         (struct sockaddr *)&receiver,
         sizeof(receiver));

    socklen_t len = sizeof(sender);

    int buffer;
    int tt,tp,size,total_time=0;

    recvfrom(sock,&size,sizeof(size),0,
             (struct sockaddr *)&sender,&len);

    recvfrom(sock,&tt,sizeof(tt),0,
             (struct sockaddr *)&sender,&len);

    recvfrom(sock,&tp,sizeof(tp),0,
             (struct sockaddr *)&sender,&len);

    int i=0,ack=1;

    while(i<size)
    {
        sleep(tp);

        recvfrom(sock,&buffer,sizeof(buffer),0,
                 (struct sockaddr *)&sender,&len);

        printf("\nReceiver Window: [%d]\n",i+1);

        printf("[T=%d] Received packet %d from transmitter\n",
               total_time+tt+tp,buffer);

        sleep(tt);

        sendto(sock,&ack,sizeof(ack),0,
               (struct sockaddr *)&sender,len);

        printf("[T=%d] ACK sent for packet %d\n",
               total_time+2*tt+tp,buffer);

        total_time+=2*tt+2*tp;

        i++;
    }

    printf("\nTotal receiver cycle time: %d seconds\n",
           total_time);

    close(sock);

    return 0;
}