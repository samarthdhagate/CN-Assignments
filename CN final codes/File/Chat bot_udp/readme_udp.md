# UDP Chat Application Using C

## 1. Introduction

This project implements a simple **two-way chat application using UDP socket programming in C**.

The client and server communicate with each other on the same computer using the localhost IP address `127.0.0.1` and port number `9000`.

## 2. Technologies Used

- Programming Language: C
- Operating System: Ubuntu Linux
- Protocol: UDP
- Port Number: 9000

## 3. Server Program

The server waits for messages from the client and sends replies back.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `memset()` | Initializes the server address structure with zeros. |
| `bind()` | Assigns an IP address and port to the server socket. |
| `recvfrom()` | Receives messages from the client. |
| `sendto()` | Sends replies to the client. |
| `close()` | Closes the socket. |

### Working

1. Create a UDP socket.
2. Configure the server address using `AF_INET`, `INADDR_ANY` and port `9000`.
3. Bind the socket to the server address.
4. Receive messages from the client using `recvfrom()`.
5. Display the received message.
6. Take a reply from the server user.
7. Send the reply using `sendto()`.
8. Continue until either side sends `exit`.

## 4. Client Program

The client sends messages to the server and receives replies.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `memset()` | Initializes the server address structure. |
| `inet_addr()` | Converts the localhost IP address into network format. |
| `htons()` | Converts the port number into network byte order. |
| `sendto()` | Sends messages to the server. |
| `recvfrom()` | Receives replies from the server. |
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

1. Create a UDP socket.
2. Configure the server IP address as `127.0.0.1`.
3. Set the port number to `9000`.
4. Take a message from the client user.
5. Send the message using `sendto()`.
6. Receive the server's reply using `recvfrom()`.
7. Continue until either side sends `exit`.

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
Server waiting for messages...

Client: Hello Server
Server: Hello Client

Client: How are you?
Server: I am fine

Client: exit
```

**Client Terminal**

```text
Enter message: Hello Server
Server: Hello Client

Enter message: How are you?
Server: I am fine

Enter message: exit
```

## 7. Important Concepts

- **UDP:** A connectionless communication protocol.
- **IP Address:** `127.0.0.1` represents localhost.
- **Port Number:** `9000` identifies the application.
- **INADDR_ANY:** Used by the server to accept packets on all available network interfaces.
- **sendto():** Sends data to a specified destination.
- **recvfrom():** Receives data and identifies the sender.
- **exit:** Used to terminate the chat.

## 8. Conclusion

This project demonstrates two-way communication between a client and server using UDP socket programming in C. It uses `sendto()` and `recvfrom()` for exchanging messages without establishing a connection.