#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
  int serverSocket, clientSocket;
  char data[100], result[200];
  int i, j = 0, count = 0;

  // Create socket
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in server;

  server.sin_family = AF_INET;
  server.sin_port = htons(8080);
  server.sin_addr.s_addr = INADDR_ANY;

  // Bind socket
  bind(serverSocket, (struct sockaddr *)&server, sizeof(server));

  // Listen for client
  listen(serverSocket, 1);

  printf("Waiting...\n");

  // Accept client connection
  clientSocket = accept(serverSocket, NULL, NULL);

  // Receive data
  recv(clientSocket, data, sizeof(data), 0);

  // Start flag
  strcpy(result, "01111110");
  j = 8;

  for (i = 0; data[i] != '\0'; i++) {
    result[j++] = data[i];

    if (data[i] == '1') {
      count++;
      if (count == 5) {
        result[j++] = '0';
        count = 0;
      }
    } else {
      count = 0;
    }
  }

  // End flag
  result[j] = '\0';
  strcat(result, "01111110");

  printf("Data: %s\n", data);
  printf("Stuffed: %s\n", result);

  // Send stuffed data back to client
  send(clientSocket, result, strlen(result) + 1, 0);

  close(clientSocket);
  close(serverSocket);

  return 0;
}
