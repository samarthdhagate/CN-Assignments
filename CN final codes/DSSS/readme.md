# Direct Sequence Spread Spectrum (DSSS) Using UDP in C

## 1. Aim

To write a C program to simulate Direct Sequence Spread Spectrum (DSSS) using UDP socket programming.

The program spreads the original binary message using a predefined PN (Pseudo Noise) sequence at the transmitter and recovers the original message at the receiver.

## 2. What is DSSS?

DSSS stands for **Direct Sequence Spread Spectrum**.

It is a technique in which each original data bit is converted into multiple smaller bits called **chips** using a predefined PN sequence.

- The transmitter XORs each data bit with the PN sequence.
- The resulting spread sequence is sent to the receiver.
- The receiver uses the same PN sequence to recover the original message.

### Important concepts

- **Data bit:** Original binary bit (0 or 1).
- **PN sequence:** Predefined binary sequence used for spreading.
- **Chip:** Each individual bit of the spread sequence.
- **Spreading:** Converting one data bit into multiple chips.
- **Despreading:** Recovering the original data using the same PN sequence.

## 3. PN Sequence Used

```c
#define PORT 9000
#define PN_SEQUENCE "10110"
```

The program uses `10110` as the PN sequence.

Its length is 5, meaning every original data bit produces 5 chips.

Both transmitter and receiver must use the same PN sequence.

## 4. Basic XOR Operation

XOR is used for both spreading and despreading.

| A | B | A XOR B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 0 |

Important property:

```text
A XOR B XOR B = A
```

This is why applying XOR with the same PN sequence again recovers the original data.

## 5. Working of the Program

The program consists of two files:

1. `transmitter.c` – UDP client
2. `receiver.c` – UDP server

### Overall flow

```text
             TRANSMITTER
                  |
                  v
          Enter Binary Message
                  |
                  v
          Validate Binary Input
                  |
                  v
         Apply XOR with PN Sequence
                  |
                  v
           Generate Spread Data
                  |
                  v
             sendto()
                  |
                  v
          UDP Communication
                  |
                  v
             recvfrom()
                  |
                  v
              RECEIVER
                  |
                  v
        Validate Received Sequence
                  |
                  v
          Divide into Blocks
                  |
                  v
       Apply XOR with Same PN Sequence
                  |
                  v
           Recover Original Bits
                  |
                  v
          Display Decoded Message
```

# PART A: TRANSMITTER (UDP CLIENT)

## 6. Working of Transmitter

The transmitter accepts the original binary message, spreads it using the PN sequence, and sends the resulting sequence to the receiver.

### A. Header Files

```c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
```

| Header | Purpose |
|---|---|
| stdio.h | Input and output functions |
| string.h | String operations like strlen() |
| stdlib.h | General utility functions |
| unistd.h | Provides close() |
| arpa/inet.h | IP address and network conversion functions |
| sys/socket.h | Socket programming functions |

### B. Manual XOR Function

```c
int manual_xor(int a, int b)
```

- Performs XOR between two binary integers.
- Returns 0 when both bits are equal.
- Returns 1 when both bits are different.

### C. Spread Function

```c
void spread(const char *msg, char *spread_sequence)
```

This is the main function responsible for spreading the original message.

Working:

1. Calculate the original message length using `strlen(msg)`.
2. Calculate the PN sequence length.
3. The outer loop selects each original data bit.
4. The inner loop traverses every bit of the PN sequence.
5. XOR the data bit with each PN bit.
6. Store the result in the spread sequence.
7. Add `'\0'` at the end of the resulting string.

**Why are two loops used?**

The outer loop processes every original data bit, while the inner loop processes every bit of the PN sequence.

For a 2-bit message and a 5-bit PN sequence:

Total iterations = 2 × 5 = 10.

### D. Taking User Input

```c
char msg[100];

printf("Enter binary message: ");
scanf("%99s", msg);
```

- Accepts the original binary message.
- `%99s` limits the input to 99 characters, leaving one position for the null character.

### E. Input Validation

```c
if (msg[i] != '0' && msg[i] != '1')
```

Checks whether the entered message contains only binary digits.

If any other character is entered, the program displays an error and terminates.

### F. Creating Spread Array

```c
char spread_sequence[msg_length * PN_length + 1];
```

Allocates sufficient memory for the spread sequence.

Example:

- Original message length = 2
- PN sequence length = 5
- Total chips = 2 × 5 = 10
- Array size = 10 + 1 = 11

The additional position stores `'\0'`.

### G. Creating UDP Socket

```c
int clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
```

Creates a UDP socket.

| Parameter | Meaning |
|---|---|
| AF_INET | Uses IPv4 |
| SOCK_DGRAM | Uses UDP |
| 0 | Selects the default protocol for UDP |

### H. Configuring Server Address

```c
struct sockaddr_in serverAddress;

serverAddress.sin_family = AF_INET;
serverAddress.sin_port = htons(PORT);
serverAddress.sin_addr.s_addr = INADDR_LOOPBACK;
```

- `sin_family`: Specifies IPv4.
- `sin_port`: Specifies port number 9000.
- `sin_addr.s_addr`: Specifies the receiver's IP address.

`INADDR_LOOPBACK` represents the localhost address (127.0.0.1).

For localhost testing, use this instead of `INADDR_ANY` in the transmitter.

### I. Sending Data

```c
sendto(clientSocket, spread_sequence,
       strlen(spread_sequence), 0,
       (struct sockaddr *)&serverAddress,
       sizeof(serverAddress));
```

Sends the spread sequence to the receiver.

| Parameter | Meaning |
|---|---|
| clientSocket | Sending socket |
| spread_sequence | Data to send |
| strlen(spread_sequence) | Number of bytes to send |
| 0 | Default flags |
| serverAddress | Destination address |
| sizeof(serverAddress) | Size of address structure |

`sendto()` is used because UDP is connectionless and the destination address is specified during sending.

### J. Closing Socket

```c
close(clientSocket);
```

Closes the socket and releases the resources.

# PART B: RECEIVER (UDP SERVER)

## 7. Working of Receiver

The receiver accepts the spread sequence, validates it, divides it into blocks, and recovers the original binary message.

### A. Creating UDP Socket

```c
int receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);
```

Creates a UDP socket for receiving the spread data.

### B. Configuring Receiver Address

```c
struct sockaddr_in receiverAddress;

receiverAddress.sin_family = AF_INET;
receiverAddress.sin_port = htons(PORT);
receiverAddress.sin_addr.s_addr = INADDR_ANY;
```

- Uses IPv4.
- Listens on port 9000.
- `INADDR_ANY` allows the receiver to accept packets through any available local network interface.

### C. Binding Socket

```c
bind(receiverSocket,
     (struct sockaddr *)&receiverAddress,
     sizeof(receiverAddress));
```

Associates the socket with port 9000.

**Why is bind() required?**

The receiver must reserve a particular port so that incoming UDP packets can be delivered to it.

### D. Receiving Data

```c
int received = recvfrom(receiverSocket,
                        received_sequence,
                        sizeof(received_sequence) - 1,
                        0, NULL, NULL);
```

Receives the spread sequence from the transmitter.

| Parameter | Meaning |
|---|---|
| receiverSocket | Receiving socket |
| received_sequence | Buffer to store received data |
| sizeof(buffer) - 1 | Maximum bytes to receive |
| 0 | Default flags |
| NULL | Sender address not required |
| NULL | Sender address length not required |

The `-1` reserves one extra position for the null character.

```c
received_sequence[received] = '\0';
```

Marks the end of the received string.

### E. Validating Received Data

The receiver checks:

1. Whether the received sequence is empty.
2. Whether its length is divisible by the PN sequence length.
3. Whether the received characters contain only 0 and 1.

Example:

If PN length is 5:

- 10 chips = Valid
- 15 chips = Valid
- 12 chips = Invalid

### F. Calculating Number of Blocks

```c
int num_blocks = total_chips / PN_length;
```

Calculates how many original data bits were transmitted.

Example:

- Total received chips = 10
- PN sequence length = 5
- Number of blocks = 10 / 5 = 2

Each block represents one original data bit.

## 8. Despread Function

```c
void despread(const char *received_sequence,
              int num_blocks, char *decoded_msg)
```

This is the most important function in the receiver.

It recovers the original message using the same PN sequence.

### Step-by-step working

**1. Outer loop**

```c
for (int block = 0; block < num_blocks; block++)
```

Processes each block separately.

**2. Initialize counters**

```c
int cnt_0 = 0;
int cnt_1 = 0;
```

Counts the number of recovered zeroes and ones.

**3. Inner loop**

```c
for (int chip = 0; chip < PN_length; chip++)
```

Processes all chips in the current block.

**4. Calculate index**

```c
int index = block * PN_length + chip;
```

Finds the position of the current chip in the received sequence.

**5. Perform XOR again**

```c
int received_chip = received_sequence[index] - '0';

int pn_chip = PN_SEQUENCE[chip] - '0';

int recovered_chip = manual_xor(received_chip, pn_chip);
```

XORs each received chip with the corresponding PN bit.

Since the same PN sequence is used again, the original data bit is recovered.

**6. Count recovered bits**

```c
if (recovered_chip == 0)
    cnt_0++;
else
    cnt_1++;
```

Counts the recovered zeroes and ones.

**7. Apply decision logic**

- If all chips are zero, decoded bit is 0.
- If all chips are one, decoded bit is 1.
- If chips disagree, majority voting is used.

Majority voting helps make a decision when some chips are corrupted.

**8. Terminate decoded string**

```c
decoded_msg[num_blocks] = '\0';
```

Adds the null character to mark the end of the decoded message.

### Why is majority voting used?

Suppose the recovered chips are:

```text
11010
```

- Number of ones = 3
- Number of zeroes = 2

Since ones are in the majority, the decoded bit is 1.

Note: Majority voting is an additional feature of this program, not a mandatory part of basic DSSS.

# 9. Complete Numerical Example

Given:

```text
Original Message = 10
PN Sequence      = 10110
PN Length        = 5
```

### Spreading

For the first bit (1):

```text
  1 1 1 1 1
XOR
  1 0 1 1 0
-------------
  0 1 0 0 1
```

Result = `01001`

For the second bit (0):

```text
  0 0 0 0 0
XOR
  1 0 1 1 0
-------------
  1 0 1 1 0
```

Result = `10110`

Final spread sequence:

```text
01001 + 10110 = 0100110110
```

### Despreading

First block:

```text
Received = 01001
PN       = 10110
XOR      = 11111
```

All recovered chips are 1, so the first original bit is 1.

Second block:

```text
Received = 10110
PN       = 10110
XOR      = 00000
```

All recovered chips are 0, so the second original bit is 0.

Final decoded message:

```text
10
```

# 10. Execution Steps

Open two separate terminals.

### Terminal 1: Receiver

```bash
gcc receiver.c -o receiver
./receiver
```

Start the receiver first because it waits for incoming data.

### Terminal 2: Transmitter

```bash
gcc transmitter.c -o transmitter
./transmitter
```

Input:

```text
10
```

### Expected Transmitter Output

```text
Enter binary message: 10
Original message : 10
PN sequence      : 10110
Spread sequence  : 0100110110
Spread message sent successfully.
```

### Expected Receiver Output

```text
Received spread sequence: 0100110110
PN sequence           : 10110
Number of chips       : 10
Number of data blocks : 2
Decoded message       : 10
```

Result: The original message and decoded message are the same.

