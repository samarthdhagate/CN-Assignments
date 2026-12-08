#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main() {
    int serversocket, client_socket, bindstatus;
    struct sockaddr_in serveraddress;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serversocket < 0)
        printf("socket failed");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    bindstatus = bind(serversocket, (struct sockaddr *)&serveraddress, sizeof(serveraddress));
    if (bindstatus < 0)
        printf("binding failed\n");
    else
        printf("binding is successful\n");

    listen(serversocket, 3);
    printf("Send reply to the client\n");

    client_socket = accept(serversocket, NULL, NULL);
    if (client_socket < 0)
        printf("connection is rejected by server\n");
    else
        printf("connection is accepted by server\n");
    printf("\n");

    // ---- Byte Stuffing Logic for raw binary data ----
    char NewData[1000];
    char stuffed_bytes[1000];
    char flag[9] = "01111110";
    char esc[9] = "00011011";
    int i, j, len, k, s;

    printf("Enter raw binary data (bits only): ");
    scanf("%s", NewData);

    len = 0;
    while (NewData[len] != '\0') {
        len++;
    }

    if (len % 8 != 0) {
        printf("Invalid input: data length must be a multiple of 8 bits.\n");
        close(client_socket);
        close(serversocket);
        return 1;
    }

    s = 0;
    stuffed_bytes[0] = '\0';

    for (i = 0; i < len; i += 8) {
        char byte[9];
        int matchFlag = 1, matchEsc = 1;

        for (j = 0; j < 8; j++) {
            byte[j] = NewData[i + j];
        }
        byte[8] = '\0';

        for (j = 0; j < 8; j++) {
            if (byte[j] != flag[j]) matchFlag = 0;
            if (byte[j] != esc[j]) matchEsc = 0;
        }

        if (matchFlag) {
            for (j = 0; j < 8; j++) {
                stuffed_bytes[s++] = esc[j];
            }
            for (j = 0; j < 8; j++) {
                stuffed_bytes[s++] = flag[j];
            }
        } else if (matchEsc) {
            for (j = 0; j < 8; j++) {
                stuffed_bytes[s++] = esc[j];
            }
            for (j = 0; j < 8; j++) {
                stuffed_bytes[s++] = esc[j];
            }
        } else {
            for (j = 0; j < 8; j++) {
                stuffed_bytes[s++] = byte[j];
            }
        }
    }

    stuffed_bytes[s] = '\0';

    printf("Byte-stuffed data: %s\n", stuffed_bytes);

    send(client_socket, stuffed_bytes, strlen(stuffed_bytes), 0);

    close(serversocket);
    return 0;
}

