# UDP Client-Server Calculator Using C

## 1. Introduction

This project implements a simple calculator using **UDP Socket Programming in C**.

The client accepts two numbers and an arithmetic operator from the user and sends them to the server. The server performs the calculation and sends the result back to the client.

The communication uses UDP (User Datagram Protocol), which is connectionless and does not require establishing a connection before sending data.

## 2. Technologies Used

- Language: C
- Protocol: UDP
- Socket Type: SOCK_DGRAM
- IP Address: 127.0.0.1 (Localhost)
- Port Number: 8000
- Operating System: Linux

## 3. Server Program

The server receives calculation requests from the client, performs the required arithmetic operation, and sends the result back.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `bind()` | Assigns an IP address and port to the server. |
| `recvfrom()` | Receives data from the client. |
| `sscanf()` | Extracts numbers and operator from the received message. |
| `switch()` | Performs the arithmetic operation. |
| `sendto()` | Sends the result back to the client. |
| `strcmp()` | Checks whether the client sent the exit message. |
| `close()` | Closes the socket. |

### Working of Server

1. **Socket Creation:** Creates a UDP socket using `socket(AF_INET, SOCK_DGRAM, 0)`.

2. **Address Configuration:** Sets the server IP address, address family (IPv4), and port number 8000.

3. **Binding:** Uses `bind()` to associate the socket with port 8000.

4. **Receive Request:** Uses `recvfrom()` to receive numbers and the operator from the client.

5. **Check Exit:** Uses `strcmp()` to check whether the received message is `exit`. If yes, the server stops.

6. **Extract Data:** Uses `sscanf()` to extract two integers and an operator from the received message.

7. **Perform Calculation:** Uses a `switch` statement to perform addition, subtraction, multiplication, or division.

8. **Send Result:** Uses `sendto()` to send the calculated result or an error message to the client.

9. **Close Socket:** Closes the server socket using `close()` after exiting the loop.

## 4. Client Program

The client accepts input from the user, sends the calculation request to the server, receives the result, and displays it.

### Important Functions

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `inet_addr()` | Converts the IP address into network format. |
| `htons()` | Converts the port number into network byte order. |
| `sprintf()` | Formats the numbers and operator into a string. |
| `sendto()` | Sends the request to the server. |
| `recvfrom()` | Receives the server response. |
| `scanf()` | Accepts user input. |
| `strcpy()` | Copies the exit message into the buffer. |
| `close()` | Closes the client socket. |

### Working of Client

1. **Socket Creation:** Creates a UDP socket using `socket(AF_INET, SOCK_DGRAM, 0)`.

2. **Server Configuration:** Sets the server IP address to `127.0.0.1` and port number to 8000.

3. **Accept Input:** Takes two numbers and an arithmetic operator from the user.

4. **Prepare Request:** Uses `sprintf()` to convert the input into a string.

   Example: `10 + 5`

5. **Send Request:** Uses `sendto()` to send the calculation request to the server.

6. **Receive Result:** Uses `recvfrom()` to receive the calculated result.

7. **Display Result:** Displays the result received from the server.

8. **Continue or Exit:** Asks the user whether to continue or stop. If the user enters 0, the client sends an `exit` message to the server.

9. **Close Socket:** Closes the client socket.

## 5. Execution Steps

**Step 1: Compile the Server**

```bash
gcc server.c -o server
```

**Step 2: Compile the Client**

```bash
gcc client.c -o client
```

**Step 3: Run the Server**

Open the first terminal:

```bash
./server
```

**Step 4: Run the Client**

Open a second terminal:

```bash
./client
```

Enter the numbers and operator to perform calculations.

## 6. Sample Output

### Server Terminal

```text
Server is waiting...
Result sent: 15
Result sent: 5
```

### Client Terminal

```text
Enter first Number: 10
Enter operator (+ - * /): +
Enter second Number: 5

Result = 15

Enter 1 to continue, 0 to Stop: 1

Enter first Number: 10
Enter operator (+ - * /): -
Enter second Number: 5

Result = 5

Enter 1 to continue, 0 to Stop: 0
```

## 7. UDP Communication Flow

```text
        CLIENT                       SERVER
           |                            |
           |                         socket()
           |                         bind()
           |                            |
           |                            |
           |-------- sendto() --------->|
           |                            |
           |                         recvfrom()
           |                         Calculate
           |                            |
           |<------- sendto() ----------|
           |                            |
           |-------- recvfrom()         |
           |                            |
           |      Display Result        |
           |                            |
           |---- Send exit message ---->|
           |                            |
           |                         Close Socket
           |
        Close Socket
```

## 8. Important Concepts

1. **UDP:** A connectionless transport protocol that sends data without establishing a connection.
2. **Socket:** An endpoint used for communication between two programs.
3. **SOCK_DGRAM:** Specifies a datagram socket used by UDP.
4. **IP Address:** Identifies a device on a network.
5. **Port Number:** Identifies a particular application or service.
6. **sendto():** Sends data to a specified destination.
7. **recvfrom():** Receives data and provides information about the sender.
8. **Connectionless Communication:** UDP does not require connection establishment or a handshake.

## 9. Conclusion

This project demonstrates UDP socket programming using C. It shows how a client and server communicate using `sendto()` and `recvfrom()` to perform arithmetic operations. It provides practical understanding of socket creation, binding, data transmission, receiving messages, and closing sockets.