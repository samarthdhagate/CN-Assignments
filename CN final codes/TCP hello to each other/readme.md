# TCP Hello – Client and Server

## Aim
To establish TCP communication between a client and a server using socket programming in C on Ubuntu.

## Files
- `server.c` – Creates the server, accepts the client connection, receives a message and sends a reply.
- `client.c` – Connects to the server, sends a message and receives the reply.

## Concepts Used
- **TCP:** A connection-oriented protocol that provides reliable data transmission.
- **Socket:** An endpoint used for communication between two programs.
- **Server:** Waits for and accepts client connections.
- **Client:** Initiates a connection with the server.
- **IP Address:** `127.0.0.1` (localhost).
- **Port Number:** `8080`.

## Socket Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a socket. |
| `bind()` | Assigns an IP address and port to the server socket. |
| `listen()` | Makes the server ready to accept connections. |
| `accept()` | Accepts a client connection. |
| `connect()` | Connects the client to the server. |
| `send()` | Sends data through the socket. |
| `recv()` | Receives data through the socket. |
| `close()` | Closes the socket. |

## Compilation

Open the Ubuntu terminal and navigate to the folder containing the files.

Compile the server:

```bash
gcc server.c -o server
```

Compile the client:

```bash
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
Server waiting for connection...
Client: Hello Server!
```

**Client:**
```text
Connected to server.
Server: Hello Client!
```

## Result
TCP communication was successfully established between the client and server using socket programming on Ubuntu localhost.