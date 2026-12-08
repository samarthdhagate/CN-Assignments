#include<stdio.h>
#include<stddef.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main() {
    int clientsocket;
    struct sockaddr_in serveraddress;

    clientsocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientsocket < 0)
        printf("socket is not created\n");
    else
        printf("socket is created succesfully\n");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    int constatus = connect(clientsocket, (struct sockaddr *)&serveraddress, sizeof(serveraddress));

    if (constatus == -1)
        printf("there was an error in the connection\n");
    else
        printf("connection is estableshed\n");

    char serverresponse[1000];
    int len2 = sizeof(serverresponse);
    recv(clientsocket, &serverresponse, len2, 0);

    printf("The reply from the server is:%s\n", serverresponse);

    // ---- Byte Destuffing Logic ----
    char ESC[9] = "00011011";   // escape byte
    char FLAG[9] = "01111110";  // boundary flag
    char original_bytes[2000];
    int i, j, totalBits, byteNum, byteIndex = 0, outIndex = 0;

    // Divide into bytes
    totalBits = 0;
    while (serverresponse[totalBits] != '\0') {
        totalBits++;
    }
    byteNum = totalBits / 8;

    // Byte destuffing
    for (i = 0; i < byteNum; i++) {
        char current_byte[9];
        int equalESC = 1;

        for (j = 0; j < 8; j++) {
            current_byte[j] = serverresponse[byteIndex + j];
        }
        current_byte[8] = '\0';

        for (j = 0; j < 8; j++) {
            if (current_byte[j] != ESC[j]) {
                equalESC = 0;
                break;
            }
        }

        if (equalESC) {
            byteIndex += 8;

            if (byteIndex >= totalBits) {
                printf("Invalid Byte Stuffing\n");
                close(clientsocket);
                return 0;
            }

            char next_byte[9];
            for (j = 0; j < 8; j++) {
                next_byte[j] = serverresponse[byteIndex + j];
            }
            next_byte[8] = '\0';

            int equalFlag = 1;
            int equalEsc = 1;

            for (j = 0; j < 8; j++) {
                if (next_byte[j] != FLAG[j]) equalFlag = 0;
                if (next_byte[j] != ESC[j]) equalEsc = 0;
            }

            if (equalFlag) {
                for (j = 0; j < 8; j++) {
                    original_bytes[outIndex++] = FLAG[j];
                }
            } else if (equalEsc) {
                for (j = 0; j < 8; j++) {
                    original_bytes[outIndex++] = ESC[j];
                }
            } else {
                printf("Invalid Byte Stuffing\n");
                close(clientsocket);
                return 0;
            }

            byteIndex += 8;
        } else {
            for (j = 0; j < 8; j++) {
                original_bytes[outIndex++] = current_byte[j];
            }
            byteIndex += 8;
        }
    }

    original_bytes[outIndex] = '\0';

    printf("Original data with byte count: %s\n", original_bytes);

    close(clientsocket);
    return 0;
}

