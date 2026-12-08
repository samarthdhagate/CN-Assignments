#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <stdint.h>

#define PORT 8080
#define SIZE 1024
#define RETRIES 5

struct packet {
    uint32_t seq;
    uint16_t len;
    char data[SIZE];
};

/* Send packet and wait for ACK */
int send_packet(int sock, struct sockaddr_in *server,
                struct packet *p)
{
    uint32_t ack;
    int n;

    for (int i = 0; i < RETRIES; i++) {

        if (sendto(sock, p, sizeof(*p), 0,
                   (struct sockaddr *)server,
                   sizeof(*server)) != sizeof(*p)) {
            perror("Sending packet failed");
            return 0;
        }

        while (1) {
            n = recvfrom(sock, &ack, sizeof(ack), 0,
                         NULL, NULL);

            if (n < 0)
                break;

            if (n == sizeof(ack) && ack == p->seq)
                return 1;
        }

        printf("No acknowledgement. Retrying...\n");
    }

    printf("Transmission failed after retries.\n");
    return 0;
}

int main()
{
    int sock, choice, n;
    struct sockaddr_in server;
    struct packet p;
    char buf[SIZE];
    char *filename;
    FILE *fp;
    uint32_t seq = 1;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    /* Set 1-second ACK timeout */
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Select file type:\n");
    printf("1. Text file\n");
    printf("2. Audio file (MP3)\n");
    printf("3. Video file (MP4)\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input\n");
        close(sock);
        return 1;
    }

    switch (choice) {
        case 1:
            filename = "text.txt";
            break;
        case 2:
            filename = "audio.mp3";
            break;
        case 3:
            filename = "video.mp4";
            break;
        default:
            printf("Invalid choice\n");
            close(sock);
            return 1;
    }

    fp = fopen(filename, "rb");

    if (fp == NULL) {
        perror("File opening failed");
        close(sock);
        return 1;
    }

    /* Send file type as packet 0 */
    memset(&p, 0, sizeof(p));

    p.seq = 0;
    p.len = 1;
    p.data[0] = (char)choice;

    if (!send_packet(sock, &server, &p)) {
        fclose(fp);
        close(sock);
        return 1;
    }

    printf("Sending %s...\n", filename);

    /* Send file data in packets */
    while ((n = fread(buf, 1, SIZE, fp)) > 0) {

        memset(&p, 0, sizeof(p));
        p.seq = seq;
        p.len = (uint16_t)n;
        memcpy(p.data, buf, n);

        if (!send_packet(sock, &server, &p)) {
            fclose(fp);
            close(sock);
            return 1;
        }

        seq++;
    }

    if (ferror(fp)) {
        perror("Reading file failed");
        fclose(fp);
        close(sock);
        return 1;
    }

    /* Send END packet (len = 0) */
    memset(&p, 0, sizeof(p));
    p.seq = seq;
    p.len = 0;

    if (!send_packet(sock, &server, &p)) {
        fclose(fp);
        close(sock);
        return 1;
    }

    printf("File sent successfully\n");

    fclose(fp);
    close(sock);
    return 0;
}