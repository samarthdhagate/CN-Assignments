
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <stdint.h>

#define PORT 8080
#define SIZE 1024

struct packet {
    uint32_t seq;
    uint16_t len;
    char data[SIZE];
};

int main()
{
    int sock, n;
    struct sockaddr_in server, client, sender;
    socklen_t client_len;
    struct packet p;
    char *filename = NULL;
    FILE *fp = NULL;
    uint32_t expected = 0;
    uint32_t ack;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    printf("Receiver waiting for sender...\n");

    /* Receive file type (packet 0) */
    while (1) {
        client_len = sizeof(client);

        n = recvfrom(sock, &p, sizeof(p), 0,
                     (struct sockaddr *)&client, &client_len);

        if (n != sizeof(p))
            continue;

        if (p.seq == 0 && p.len == 1) {
            switch (p.data[0]) {
                case 1:
                    filename = "received.txt";
                    break;
                case 2:
                    filename = "received.mp3";
                    break;
                case 3:
                    filename = "received.mp4";
                    break;
                default:
                    continue;
            }
            break;
        }
    }

    printf("Sender connected\n");

    fp = fopen(filename, "wb");

    if (fp == NULL) {
        perror("Output file opening failed");
        close(sock);
        return 1;
    }

    expected = 1;

    /* Acknowledge file type */
    ack = 0;

    sendto(sock, &ack, sizeof(ack), 0,
           (struct sockaddr *)&client, client_len);

    printf("Receiving file: %s\n", filename);

    /* Receive file data */
    while (1) {
        client_len = sizeof(sender);

        n = recvfrom(sock, &p, sizeof(p), 0,
                     (struct sockaddr *)&sender, &client_len);

        if (n != sizeof(p))
            continue;

        /* Accept packets only from the original sender */
        if (sender.sin_addr.s_addr != client.sin_addr.s_addr ||
            sender.sin_port != client.sin_port)
            continue;

        if (p.len > SIZE)
            continue;

        if (p.seq == expected) {

            /* END packet */
            if (p.len == 0) {
                ack = p.seq;

                sendto(sock, &ack, sizeof(ack), 0,
                       (struct sockaddr *)&client, sizeof(client));

                break;
            }

            /* Write received data */
            if (fwrite(p.data, 1, p.len, fp) != p.len) {
                perror("Writing file failed");
                fclose(fp);
                close(sock);
                return 1;
            }

            expected++;
        }
        else if (p.seq > expected) {
            /* Missing packet: do not acknowledge */
            continue;
        }

        /* ACK current packet or duplicate packet */
        ack = p.seq;

        sendto(sock, &ack, sizeof(ack), 0,
               (struct sockaddr *)&client, sizeof(client));
    }

    fclose(fp);

    /*
       Wait briefly for a retransmitted END packet.
       This allows the sender to receive its final ACK
       if the first END acknowledgement was lost.
    */
    struct timeval timeout;
    timeout.tv_sec = 6;
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    while (1) {
        client_len = sizeof(sender);

        n = recvfrom(sock, &p, sizeof(p), 0,
                     (struct sockaddr *)&sender, &client_len);

        if (n < 0)
            break;

        if (n == sizeof(p) &&
            sender.sin_addr.s_addr == client.sin_addr.s_addr &&
            sender.sin_port == client.sin_port &&
            p.seq == expected && p.len == 0) {

            ack = p.seq;

            sendto(sock, &ack, sizeof(ack), 0,
                   (struct sockaddr *)&client, sizeof(client));
        }
    }

    printf("File received successfully: %s\n", filename);

    close(sock);
    return 0;
}