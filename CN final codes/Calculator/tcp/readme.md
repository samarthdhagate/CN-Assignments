# TCP Client-Server Calculator Using C

## 1. Introduction

This project implements a simple calculator using **TCP Socket Programming in C**.

It follows the Client-Server architecture, where:
- **Client:** Accepts two numbers and an arithmetic operator from the user and sends the request to the server.
- **Server:** Receives the request, performs the required arithmetic operation, and sends the result back to the client.

The communication takes place using TCP (Transmission Control Protocol), which provides reliable and connection-oriented communication.

## 2. Technologies Used

- Programming Language: C
- Protocol: TCP
- Socket Type: SOCK_STREAM
- IP Address: 127.0.0.1 (Localhost)
- Port Number: 5000
- Operating System: Linux

## 3. Client Program

The client program connects to the server, accepts input from the user, sends the calculation request, and displays the result received from the server.

### Important Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a TCP socket for communication. |
| `connect()` | Establishes a connection with the server. |
| `htons()` | Converts the port number into network byte order. |
| `htonl()` | Converts the IP address into network byte order. |
| `scanf()` | Accepts numbers and operators from the user. |
| `snprintf()` | Formats the input into a string. |
| `send()` | Sends the calculation request to the server. |
| `recv()` | Receives the result from the server. |
| `close()` | Closes the client socket. |

### Working of Client Code

**Step 1: Create Socket**

```c
int clientfd = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket.
- `AF_INET`: Uses IPv4 addressing.
- `SOCK_STREAM`: Uses TCP communication.
- `0`: Selects the default protocol for the socket type.

**Step 2: Configure Server Address**

```c
struct sockaddr_in serverAddress = {0};

serverAddress.sin_family = AF_INET;
serverAddress.sin_port = htons(5000);
serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
```

Configures the server's IP address and port number.

`INADDR_LOOPBACK` represents the localhost address (127.0.0.1).

**Step 3: Connect to Server**

```c
connect(clientfd, (struct sockaddr *)&serverAddress,
        sizeof(serverAddress));
```

Establishes a TCP connection with the server.

**Step 4: Accept User Input**

The client accepts:
- First number
- Arithmetic operator (+, -, *, /)
- Second number

**Step 5: Prepare and Send Request**

```c
snprintf(request, sizeof(request), "%.15g,%.15g,%c",
         num1, num2, operator);

send(clientfd, request, strlen(request), 0);
```

Converts the input into a string and sends it to the server.

Example request:

`10,5,+`

**Step 6: Receive Server Response**

```c
ssize_t received = recv(clientfd, buffer,
                        sizeof(buffer) - 1, 0);
```

Receives the calculated result from the server.

**Step 7: Display Result and Close Socket**

```c
printf("Result from server: %s\n", buffer);
close(clientfd);
```

Displays the result and closes the connection.

---

## 4. Server Program

The server program waits for client connections, receives calculation requests, performs arithmetic operations, and sends the result back to the client.

### Important Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates the server socket. |
| `bind()` | Assigns an IP address and port number to the socket. |
| `listen()` | Makes the server wait for incoming connections. |
| `accept()` | Accepts a client connection. |
| `recv()` | Receives data sent by the client. |
| `sscanf()` | Extracts numbers and operator from the received string. |
| `switch()` | Performs the required arithmetic operation. |
| `send()` | Sends the result back to the client. |
| `close()` | Closes the client and server sockets. |

### Working of Server Code

**Step 1: Create Server Socket**

```c
int serverfd = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket for the server.

**Step 2: Configure Server Address**

```c
struct sockaddr_in address = {0};

address.sin_family = AF_INET;
address.sin_port = htons(5000);
address.sin_addr.s_addr = htonl(INADDR_ANY);
```

Configures the server to use port 5000.

`INADDR_ANY` allows the server to listen on all available network interfaces.

**Step 3: Bind Socket**

```c
bind(serverfd, (struct sockaddr *)&address,
     sizeof(address));
```

Associates the server socket with the specified IP address and port number.

**Step 4: Listen for Clients**

```c
listen(serverfd, 5);
```

Places the server in listening mode.

`5` represents the maximum number of pending connections allowed in the connection queue.

**Step 5: Accept Client Connection**

```c
int clientfd = accept(serverfd, NULL, NULL);
```

Accepts an incoming client connection.

It returns a new socket descriptor (`clientfd`) used for communication with that client.

**Step 6: Receive Client Request**

```c
ssize_t received = recv(clientfd, buffer,
                        sizeof(buffer) - 1, 0);
```

Receives the calculation request sent by the client.

Example:

`10,5,+`

**Step 7: Extract Received Data**

```c
sscanf(buffer, "%lf,%lf,%c",
       &num1, &num2, &operator);
```

Extracts the two numbers and the arithmetic operator from the received string.

**Step 8: Perform Calculation**

```c
switch(operator)
{
    case '+':
        result = num1 + num2;
        break;

    case '-':
        result = num1 - num2;
        break;

    case '*':
        result = num1 * num2;
        break;

    case '/':
        result = num1 / num2;
        break;
}
```

The switch statement checks the operator and performs the corresponding calculation.

The program also handles division by zero and invalid operators.

**Step 9: Send Result to Client**

```c
sprintf(response, "%.2f", result);

send(clientfd, response, strlen(response), 0);
```

Converts the calculated result into a string and sends it back to the client.

**Step 10: Close Sockets**

```c
close(clientfd);
close(serverfd);
```

Closes the client connection and server socket.

---

## 5. Execution Steps

### Step 1: Compile Server

```bash
gcc server.c -o server
```

### Step 2: Compile Client

```bash
gcc client.c -o client
```

### Step 3: Run Server

Open the first terminal:

```bash
./server
```

The server starts listening on port 5000.

### Step 4: Run Client

Open a second terminal:

```bash
./client
```

Enter the numbers and operator when prompted.

## 6. Sample Output

### Server Terminal

```text
Server socket descriptor made successfully
Server address configured successfully
Local port bind successfully
Server is listening for the client
Client Connected
Received request 10.000000, +, 5.000000
```

### Client Terminal

```text
Client socket created successfully
Connected to server successfully

Enter first number: 10
Enter operator (+, -, *, /): +
Enter second number: 5

Request sent to server
Result from server: 15.00
```

## 8. Important Concepts

1. **TCP:** A connection-oriented protocol that provides reliable data transmission.
2. **Socket:** An endpoint used for communication between two programs over a network.
3. **IP Address:** Identifies a device on a network.
4. **Port Number:** Identifies a particular application or service.
5. **Client:** The program that initiates a connection.
6. **Server:** The program that waits for and handles client connections.
7. **Socket Descriptor:** An integer returned by `socket()` or `accept()` that identifies a socket.
8. **Localhost:** Refers to the same computer, usually represented by `127.0.0.1`.

