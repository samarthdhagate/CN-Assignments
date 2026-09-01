#include <stdio.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #define close(s) closesocket(s)
#else
    #include <unistd.h>
    #include <arpa/inet.h>
#endif

int main() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Winsock initialization failed.\n");
        return 1;
    }
#endif

    int serverSocket, clientSocket;
    char data[100], result[200];
    int i, j = 0;

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        printf("Socket creation failed.\n");
        return 1;
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Bind failed. Port 8080 might be in use.\n");
        close(serverSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    // Listen for client
    listen(serverSocket, 1);

    printf("Waiting for client connection...\n");
    fflush(stdout);

    // Accept client connection
    clientSocket = accept(serverSocket, NULL, NULL);
    if (clientSocket < 0) {
        printf("Accept failed.\n");
        close(serverSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    printf("Client connected!\n");
    fflush(stdout);

    // Receive data
    recv(clientSocket, data, sizeof(data) - 1, 0);

    // Start flag
    result[j++] = 'F';

    for (i = 0; data[i] != '\0'; i++) {
        // Add escape character before F or E
        if (data[i] == 'F' || data[i] == 'E')
            result[j++] = 'E';

        result[j++] = data[i];
    }

    // End flag
    result[j++] = 'F';
    result[j] = '\0';

    printf("Data received: %s\n", data);
    printf("Stuffed: %s\n", result);
    fflush(stdout);

    // Send stuffed data back to client
    send(clientSocket, result, strlen(result) + 1, 0);

    close(clientSocket);
    close(serverSocket);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
