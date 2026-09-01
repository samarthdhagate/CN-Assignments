#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
  int sock;
  char data[100], result[200];

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in server;

  server.sin_family = AF_INET;
  server.sin_port = htons(8080);
  server.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to server
  connect(sock, (struct sockaddr *)&server, sizeof(server));

  printf("Data: ");
  scanf("%s", data);

  // Send original data to server
  send(sock, data, strlen(data) + 1, 0);

  // Receive stuffed data
  recv(sock, result, sizeof(result), 0);

  printf("Stuffed: %s\n", result);

  close(sock);

  return 0;
}
