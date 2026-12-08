# UDP Hello – Client and Server

## Aim
To establish communication between a UDP client and server using socket programming in C on Ubuntu.

## Files
- `server.c` – Receives a message from the client and sends a reply.
- `client.c` – Sends a message to the server and receives the reply.

## Concepts Used
- **UDP:** Connectionless communication protocol.
- **Socket:** Endpoint used for communication.
- **IP Address:** `127.0.0.1` (localhost).
- **Port Number:** `8080`.
- **SOCK_DGRAM:** Used to create a UDP socket.

## Socket Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `bind()` | Assigns an IP address and port to the server. |
| `sendto()` | Sends data to the receiver. |
| `recvfrom()` | Receives data from the sender. |
| `close()` | Closes the socket. |

## Compilation

```bash
gcc server.c -o server
gcc client.c -o client
```

## Execution

**Terminal 1 – Run the server:**

```bash
./server
```

**Terminal 2 – Run the client:**

```bash
./client
```

## Expected Output

**Server:**
```text
Server waiting for message...
Client: Hello Server!
Reply sent to client.
```

**Client:**
```text
Message sent to server.
Server: Hello Client!
```

## Result
Successfully implemented UDP communication between a client and server using socket programming on Ubuntu localhost.