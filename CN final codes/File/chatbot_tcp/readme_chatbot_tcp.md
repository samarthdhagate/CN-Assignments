# TCP Chat Application Using C

## 1. Introduction

This project implements a simple **two-way chat application using TCP socket programming in C**.

The client and server communicate with each other on the same computer using the localhost IP address `127.0.0.1` and port number `9000`.

TCP provides reliable and ordered data transmission between the client and server.

## 2. Technologies Used

- Programming Language: C
- Operating System: Ubuntu Linux
- Protocol: TCP
- Port Number: 9000

## 3. Server Program

The server waits for a client connection, receives messages and sends replies.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a TCP socket. |
| `bind()` | Assigns an IP address and port to the server. |
| `listen()` | Waits for client connection requests. |
| `accept()` | Accepts the client connection. |
| `recv()` | Receives messages from the client. |
| `send()` | Sends replies to the client. |
| `close()` | Closes the socket. |

### Working

1. Create a TCP socket.
2. Configure the server address using `AF_INET`, `INADDR_ANY` and port `9000`.
3. Bind the socket to the server address.
4. Use `listen()` to wait for client connections.
5. Accept the client using `accept()`.
6. Receive messages using `recv()`.
7. Take a reply from the server user and send it using `send()`.
8. Continue until either side sends `exit`.

## 4. Client Program

The client connects to the server and exchanges messages.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a TCP socket. |
| `inet_addr()` | Converts the localhost IP address into network format. |
| `htons()` | Converts the port number into network byte order. |
| `connect()` | Establishes a connection with the server. |
| `send()` | Sends messages to the server. |
| `recv()` | Receives replies from the server. |
| `close()` | Closes the socket. |

### Server Address Configuration

```c
memset(&server, 0, sizeof(server));

server.sin_family = AF_INET;
server.sin_port = htons(PORT);
server.sin_addr.s_addr = inet_addr("127.0.0.1");
```

Here, `127.0.0.1` represents localhost, meaning communication takes place on the same computer.

### Working

1. Create a TCP socket.
2. Configure the server IP address as `127.0.0.1`.
3. Set the port number to `9000`.
4. Connect to the server using `connect()`.
5. Take a message from the client user.
6. Send the message using `send()`.
7. Receive the server reply using `recv()`.
8. Continue until either side sends `exit`.

## 5. Execution Steps (Ubuntu)

**Step 1: Compile both programs**

```bash
gcc server.c -o server
gcc client.c -o client
```

**Step 2: Run the server in Terminal 1**

```bash
./server
```

**Step 3: Run the client in Terminal 2**

```bash
./client
```

Now both programs can exchange messages.

## 6. Sample Output

**Server Terminal**

```text
Server waiting for client...
Client connected!

Client: Hello Server
Server: Hello Client

Client: How are you?
Server: I am fine

Client: exit
```

**Client Terminal**

```text
Connected to server!

Client: Hello Server
Server: Hello Client

Client: How are you?
Server: I am fine

Client: exit
```

## 7. Important Concepts

- **TCP:** A connection-oriented and reliable communication protocol.
- **IP Address:** `127.0.0.1` represents localhost.
- **Port Number:** `9000` identifies the application.
- **bind():** Assigns an address and port to the server.
- **listen():** Waits for incoming client connections.
- **accept():** Accepts a client connection.
- **connect():** Establishes a connection with the server.
- **send() and recv():** Exchange data through the TCP connection.
- **exit:** Used to terminate the chat.

## 8. Conclusion

This project demonstrates two-way communication between a client and server using TCP socket programming in C. It uses `connect()`, `accept()`, `send()` and `recv()` to establish a connection and exchange messages reliably.