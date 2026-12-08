# Frequency Hopping Spread Spectrum (FHSS) Using UDP Sockets in C

## 1. Aim

To implement a simple simulation of Frequency Hopping Spread Spectrum (FHSS) using UDP sockets in C, where messages are transmitted and received through different ports according to a predefined hopping sequence.

## 2. Introduction

**Frequency Hopping Spread Spectrum (FHSS)** is a spread-spectrum technique in which the transmitter rapidly changes its transmission frequency according to a predefined sequence.

The receiver follows the same sequence to receive the transmitted data.

In this program, FHSS is simulated using **five different UDP ports** instead of actual radio frequencies.

- The transmitter sends messages through different UDP ports.
- The receiver listens on all five ports.
- Both use the same hopping sequence.
- The hopping sequence repeats after all its elements are used.

## 3. Configuration Used

### Available UDP Ports

```c
int port[] = {9000, 9001, 9002, 9003, 9004};
```

Five UDP ports are used to represent five different communication channels.

### Hopping Sequence

```c
int hop[] = {3, 1, 0, 4, 2};
```

This sequence decides which port is selected for each message.

### Messages

```c
char *reply[] = {
    "Hello", ", ", "My ", "name ", "is ", "Om ", "Reddy"
};
```

A total of seven messages are transmitted.

## 4. Main Logic of FHSS

The most important logic in this program is:

```c
int currentHop = hop[i % totalHop];
```

Here:

- `i` represents the current message number, starting from 0.
- `totalHop` represents the total number of elements in the hopping sequence (5).
- `%` is the modulo operator.
- `currentHop` stores the index of the port selected for the current message.

### How does it work?

The hopping sequence is:

```c
hop[] = {3, 1, 0, 4, 2};
```

The expression `hop[i % totalHop]` selects an element from this sequence.

| Message index (i) | Calculation | Selected hop |
|---|---|---|
| 0 | `hop[0 % 5]` | 3 |
| 1 | `hop[1 % 5]` | 1 |
| 2 | `hop[2 % 5]` | 0 |
| 3 | `hop[3 % 5]` | 4 |
| 4 | `hop[4 % 5]` | 2 |
| 5 | `hop[5 % 5]` | 3 |
| 6 | `hop[6 % 5]` | 1 |

Therefore, the hopping pattern is:

**3 → 1 → 0 → 4 → 2 → 3 → 1**

After completing five hops, the sequence starts again from the beginning.

### How is the selected port calculated?

```c
int currentHop = hop[i % totalHop];

sendto(
    transmitterSocket[currentHop],
    reply[i],
    strlen(reply[i]) + 1,
    0,
    (struct sockaddr *)&receiverAddress[currentHop],
    sizeof(receiverAddress[currentHop])
);
```

The selected hop index is used to access the corresponding UDP socket and receiver address.

For example:

- If `currentHop = 3`, the message is sent through port `9003`.
- If `currentHop = 1`, the message is sent through port `9001`.
- If `currentHop = 0`, the message is sent through port `9000`.

The receiver uses the same hopping logic:

```c
int currentHop = hop[i % totalHop];

recvfrom(
    receiverSocket[currentHop],
    buffer,
    sizeof(buffer) - 1,
    0,
    (struct sockaddr *)&senderAddress,
    &len
);
```

This ensures that the receiver listens on the same port through which the transmitter sends the corresponding message.

**Important:** Both programs must use the same hopping sequence and message order.

## 5. Working of the Transmitter

1. Defines five UDP ports and a predefined hopping sequence.
2. Creates five UDP sockets using `socket()`.
3. Configures the destination address for each port.
4. Uses `INADDR_LOOPBACK` to send data to the receiver running on the same computer.
5. Selects the port using `hop[i % totalHop]`.
6. Sends the message using `sendto()`.
7. Displays the hop number, selected port and transmitted message.
8. Uses `sleep(1)` to introduce a one-second delay between transmissions.
9. Closes all sockets after transmission.

## 6. Working of the Receiver

1. Defines the same five UDP ports and hopping sequence.
2. Creates five UDP sockets using `socket()`.
3. Binds each socket to its corresponding port using `bind()`.
4. Uses `INADDR_ANY` so that the receiver can listen on the available network interfaces.
5. Selects the expected receiving socket using `hop[i % totalHop]`.
6. Receives the message using `recvfrom()`.
7. Displays the hop number, selected port and received message.
8. Closes all sockets after receiving the seven messages.

## 7. Important Socket Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a UDP socket. |
| `bind()` | Assigns a local port to the receiver socket. |
| `sendto()` | Sends a message to a specified destination. |
| `recvfrom()` | Receives a message from a sender. |
| `htons()` | Converts the port number into network byte order. |
| `htonl()` | Converts an IP address into network byte order. |
| `close()` | Closes the socket. |
| `sleep(1)` | Adds a one-second delay between messages. |

## 8. Compilation and Execution

### Step 1: Create the files

```bash
nano receiver.c
nano transmitter.c
```

Paste the respective codes and save them.

### Step 2: Compile both programs

```bash
gcc receiver.c -o receiver
gcc transmitter.c -o transmitter
```

### Step 3: Run the receiver first

Open the first terminal:

```bash
./receiver
```

### Step 4: Run the transmitter

Open another terminal:

```bash
./transmitter
```

The receiver should be started before the transmitter because it needs to bind to all five ports before messages arrive.

## 9. Expected Output

### Transmitter Output

```text
========== FREQUENCY HOPPING TRANSMITTER ==========

Available Ports : 9000 9001 9002 9003 9004
Hopping Sequence: 3 1 0 4 2

Starting Transmission...

Hop 1 | Port: 9003 | Sent: Hello
Hop 2 | Port: 9001 | Sent: ,
Hop 3 | Port: 9000 | Sent: My
Hop 4 | Port: 9004 | Sent: name
Hop 5 | Port: 9002 | Sent: is
Hop 6 | Port: 9003 | Sent: Om
Hop 7 | Port: 9001 | Sent: Reddy

Transmission Completed Successfully!
```

### Receiver Output

```text
========== FREQUENCY HOPPING RECEIVER ==========

Available Ports : 9000 9001 9002 9003 9004
Hopping Sequence: 3 1 0 4 2

Waiting for Messages...

Hop 1 | Port: 9003 | Received: Hello
Hop 2 | Port: 9001 | Received: ,
Hop 3 | Port: 9000 | Received: My
Hop 4 | Port: 9004 | Received: name
Hop 5 | Port: 9002 | Received: is
Hop 6 | Port: 9003 | Received: Om
Hop 7 | Port: 9001 | Received: Reddy

All Messages Received Successfully!
```

## 10. Important Points to Remember

- This program uses UDP, so it does not establish a connection before sending data.
- Five different UDP ports represent five simulated communication channels.
- The hopping sequence determines the order in which these ports are selected.
- Both transmitter and receiver use the same hopping sequence.
- `hop[i % totalHop]` repeats the hopping sequence after every five messages.
- `INADDR_LOOPBACK` is used by the transmitter to communicate through localhost.
- `INADDR_ANY` is used by the receiver to bind and listen on all available local interfaces.
- `sleep(1)` provides a delay between messages for this demonstration.
- UDP does not guarantee delivery or ordering. This simple program assumes messages arrive in the expected order.

**Note:** This is a software simulation of FHSS. Actual FHSS changes radio transmission frequencies, whereas this program changes UDP port selection to demonstrate the hopping concept.

## 11. Conclusion

Thus, Frequency Hopping Spread Spectrum (FHSS) is successfully simulated using UDP sockets in C. The transmitter and receiver communicate through five different UDP ports using the same predefined hopping sequence. The expression `hop[i % totalHop]` ensures that the sequence repeats after every five messages, demonstrating the basic working principle of frequency hopping.