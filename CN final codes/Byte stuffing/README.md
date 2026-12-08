# Byte Stuffing and De-stuffing Using TCP Socket Programming

## 1. Aim

To implement Byte Stuffing and De-stuffing using TCP socket programming in C.

The server performs byte stuffing by inserting an ESC byte before special FLAG and ESC bytes. The client performs de-stuffing by identifying the ESC byte and recovering the original data.

---

## 2. Theory

**What is Byte Stuffing?**

Byte Stuffing is a technique used in the Data Link Layer to distinguish actual data from special control characters used for framing.

In this program, we use:

- FLAG = `01111110`
- ESC = `00011011`

**Rules of Byte Stuffing:**

1. If a data byte matches FLAG, insert ESC before it.
2. If a data byte matches ESC, insert another ESC before it.
3. If the byte is neither FLAG nor ESC, copy it directly.

**Why is Byte Stuffing required?**

It prevents special control bytes from being confused with actual data and helps identify frame boundaries.

---

## 3. Program Structure

We have two programs:

| Server | Client |
|---|---|
| Creates TCP socket | Creates TCP socket |
| Binds to port 9000 | Connects to server |
| Listens for connections | Receives stuffed data |
| Accepts client connection | Performs de-stuffing |
| Takes original binary input | Recovers original data |
| Performs byte stuffing | Displays original data |
| Sends stuffed data | Closes connection |

**Important:** In this particular program, the server takes input and performs stuffing, while the client performs de-stuffing.

---

# 4. Server Code Explanation (Byte Stuffing)

### Step 1: Create TCP socket

```c
serversocket = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket.

- `AF_INET`: Uses IPv4.
- `SOCK_STREAM`: Uses TCP.
- `0`: Automatically selects the default protocol (TCP).

### Step 2: Configure server address

```c
serveraddress.sin_family = AF_INET;
serveraddress.sin_port = htons(9000);
serveraddress.sin_addr.s_addr = INADDR_ANY;
```

- `sin_family`: Specifies IPv4.
- `sin_port`: Specifies port number 9000.
- `sin_addr.s_addr`: Allows connections through available local network interfaces.

### Step 3: Bind

```c
bindstatus = bind(serversocket,
    (struct sockaddr *)&serveraddress,
    sizeof(serveraddress));
```

Binds the server socket to port 9000.

### Step 4: Listen

```c
listen(serversocket, 3);
```

Places the server in listening mode.

- `serversocket`: Server socket descriptor.
- `3`: Maximum pending connection requests in the queue (backlog).

### Step 5: Accept connection

```c
client_socket = accept(serversocket, NULL, NULL);
```

Accepts the incoming client connection.

- `serversocket`: Listening socket.
- `NULL`: Does not store the client's address.
- `NULL`: Does not store the address length.

Returns a new socket descriptor called `client_socket` for communication.

**Important:** `serversocket` is used for listening, whereas `client_socket` is used for sending and receiving data.

### Step 6: Declare special bytes

```c
char flag[9] = "01111110";
char esc[9] = "00011011";
```

- `flag`: Special byte used as a frame delimiter.
- `esc`: Escape byte inserted before special bytes.

### Step 7: Take input

```c
scanf("%s", NewData);
```

Accepts binary data from the user.

Example:

```text
0111111000011010
```

### Step 8: Calculate input length

```c
len = 0;
while (NewData[len] != '\0') {
    len++;
}
```

Counts the total number of bits entered by the user.

### Step 9: Check whether input length is a multiple of 8

```c
if (len % 8 != 0) {
    printf("Invalid input: data length must be a multiple of 8 bits.\n");
    close(client_socket);
    close(serversocket);
    return 1;
}
```

Since Byte Stuffing operates on complete bytes, the input length must be divisible by 8.

### Step 10: Initialize stuffed array

```c
s = 0;
stuffed_bytes[0] = '\0';
```

- `s`: Tracks the position where the next bit will be inserted.
- Initializes the stuffed array as an empty string.

### Step 11: Divide input into 8-bit bytes

```c
for (i = 0; i < len; i += 8) {
    char byte[9];

    for (j = 0; j < 8; j++) {
        byte[j] = NewData[i + j];
    }

    byte[8] = '\0';
}
```

Divides the input into groups of 8 bits.

For example:

```text
01111110 00011011 10101010
```

Each group is treated as one byte.

### Step 12: Compare the byte with FLAG and ESC

```c
for (j = 0; j < 8; j++) {
    if (byte[j] != flag[j])
        matchFlag = 0;

    if (byte[j] != esc[j])
        matchEsc = 0;
}
```

Checks whether the current byte matches the FLAG or ESC pattern.

- `matchFlag = 1`: Byte matches FLAG.
- `matchEsc = 1`: Byte matches ESC.

Initially, both variables are set to 1.

### Step 13: Perform Byte Stuffing

**Case 1: If byte matches FLAG**

```c
if (matchFlag) {
    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = esc[j];

    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = flag[j];
}
```

Inserts ESC before FLAG.

Original:

```text
01111110
```

Stuffed:

```text
00011011 01111110
```

**Case 2: If byte matches ESC**

```c
else if (matchEsc) {
    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = esc[j];

    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = esc[j];
}
```

Inserts another ESC before the original ESC.

Original:

```text
00011011
```

Stuffed:

```text
00011011 00011011
```

**Case 3: If byte is neither FLAG nor ESC**

```c
else {
    for (j = 0; j < 8; j++)
        stuffed_bytes[s++] = byte[j];
}
```

Copies the byte directly without modification.

### Step 14: Terminate stuffed data

```c
stuffed_bytes[s] = '\0';
```

Adds the null character to terminate the string.

### Step 15: Send data to client

```c
send(client_socket, stuffed_bytes,
     strlen(stuffed_bytes), 0);
```

Sends the stuffed data to the client.

- `client_socket`: Connected communication socket.
- `stuffed_bytes`: Data to send.
- `strlen(stuffed_bytes)`: Number of characters to send.
- `0`: Default flags.

### Step 16: Close server socket

```c
close(serversocket);
```

Closes the listening socket.

---

# 5. Client Code Explanation (Byte De-stuffing)

### Step 1: Create TCP socket

```c
clientsocket = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket.

- `AF_INET`: IPv4.
- `SOCK_STREAM`: TCP.
- `0`: Default protocol.

### Step 2: Configure server address

```c
serveraddress.sin_family = AF_INET;
serveraddress.sin_port = htons(9000);
serveraddress.sin_addr.s_addr = INADDR_ANY;
```

Specifies the server's address information.

**Correction:** For connecting to a server running on the same machine, use `INADDR_LOOPBACK` instead of `INADDR_ANY`.

### Step 3: Connect to server

```c
int constatus = connect(clientsocket,
    (struct sockaddr *)&serveraddress,
    sizeof(serveraddress));
```

Establishes a TCP connection with the server.

- `clientsocket`: Client socket descriptor.
- `serveraddress`: Server address.
- `sizeof(serveraddress)`: Size of the address structure.

### Step 4: Receive stuffed data

```c
recv(clientsocket, &serverresponse, len2, 0);
```

Receives the stuffed data sent by the server.

- `clientsocket`: Connected socket.
- `serverresponse`: Buffer to store received data.
- `len2`: Maximum buffer size.
- `0`: Default flags.

### Step 5: Declare special bytes

```c
char ESC[9] = "00011011";
char FLAG[9] = "01111110";
```

Stores the escape byte and flag byte for comparison.

### Step 6: Calculate total bits

```c
totalBits = 0;

while (serverresponse[totalBits] != '\0') {
    totalBits++;
}
```

Counts the total number of received bits.

### Step 7: Calculate number of bytes

```c
byteNum = totalBits / 8;
```

Divides total bits by 8 to calculate the number of bytes.

### Step 8: Initialize byte processing

```c
int byteIndex = 0, outIndex = 0;
```

- `byteIndex`: Tracks the current position in received data.
- `outIndex`: Tracks the position in the original data array.

### Step 9: Extract current byte

```c
for (i = 0; i < byteNum; i++) {
    char current_byte[9];

    for (j = 0; j < 8; j++) {
        current_byte[j] = serverresponse[byteIndex + j];
    }

    current_byte[8] = '\0';
}
```

Extracts 8 bits at a time from the received data.

### Step 10: Check whether current byte is ESC

```c
int equalESC = 1;

for (j = 0; j < 8; j++) {
    if (current_byte[j] != ESC[j]) {
        equalESC = 0;
        break;
    }
}
```

Checks whether the current byte matches the ESC pattern.

If it matches, the next byte must be checked to identify the original byte.

### Step 11: Check the next byte

```c
byteIndex += 8;
```

Moves to the next byte because the current byte is ESC.

The next byte is extracted and compared with FLAG and ESC.

### Step 12: Recover original byte

**Case 1: Next byte is FLAG**

```c
if (equalFlag) {
    for (j = 0; j < 8; j++)
        original_bytes[outIndex++] = FLAG[j];
}
```

If ESC is followed by FLAG, store FLAG in the original data.

**Case 2: Next byte is ESC**

```c
else if (equalEsc) {
    for (j = 0; j < 8; j++)
        original_bytes[outIndex++] = ESC[j];
}
```

If ESC is followed by ESC, store only one ESC in the original data.

**Case 3: Invalid sequence**

```c
else {
    printf("Invalid Byte Stuffing\n");
    close(clientsocket);
    return 0;
}
```

If ESC is followed by neither FLAG nor ESC, the sequence is treated as invalid.

### Step 13: If byte is not ESC

```c
else {
    for (j = 0; j < 8; j++) {
        original_bytes[outIndex++] = current_byte[j];
    }

    byteIndex += 8;
}
```

Copies the current byte directly into the original data because it does not require de-stuffing.

### Step 14: Terminate original data

```c
original_bytes[outIndex] = '\0';
```

Adds the null character to terminate the recovered data.

### Step 15: Display original data

```c
printf("Original data with byte count: %s\n",
       original_bytes);
```

Displays the recovered original binary data.

### Step 16: Close client socket

```c
close(clientsocket);
```

Closes the client connection.

---

# 6. Dry Run / Example

### Input at Server

```text
Enter raw binary data (bits only):
011111100001101110101010
```

Divide the input into 8-bit bytes:

| Byte number | Original byte | Condition |
|---|---|---|
| 1 | 01111110 | Matches FLAG |
| 2 | 00011011 | Matches ESC |
| 3 | 10101010 | Normal byte |

### Byte Stuffing Process

**Byte 1: FLAG**

```text
Original: 01111110
Stuffed:  00011011 01111110
```

**Byte 2: ESC**

```text
Original: 00011011
Stuffed:  00011011 00011011
```

**Byte 3: Normal byte**

```text
Original: 10101010
Stuffed:  10101010
```

### Final Stuffed Data

```text
0001101101111110000110110001101110101010
```

### Output at Server

```text
binding is successful
Send reply to the client

Byte-stuffed data: 0001101101111110000110110001101110101010
```

### Output at Client

```text
socket is created succesfully
connection is estableshed

The reply from the server is:0001101101111110000110110001101110101010

Original data with byte count: 011111100001101110101010
```

**Final Result:** The client successfully removes the extra ESC bytes and recovers the original data.

---

# 7. Important Viva Questions

**Q1. What is Byte Stuffing?**

Byte Stuffing is a technique in which an ESC byte is inserted before special FLAG or ESC bytes.

**Q2. What is the difference between Bit Stuffing and Byte Stuffing?**

- Bit Stuffing inserts an extra 0 after five consecutive 1s.
- Byte Stuffing inserts an ESC byte before special bytes.

**Q3. What is FLAG in this program?**

`01111110` is the special byte used as a frame delimiter.

**Q4. What is ESC in this program?**

`00011011` is the escape byte used to identify special bytes in data.

**Q5. What happens if the original byte is FLAG?**

ESC is inserted before FLAG.

**Q6. What happens if the original byte is ESC?**

Another ESC is inserted before it.

**Q7. Why must input length be a multiple of 8?**

Because one byte contains exactly 8 bits.

**Q8. Why do we use TCP?**

TCP provides reliable, connection-oriented communication between sender and receiver.

**Q9. What is the difference between `listen()` and `accept()`?**

- `listen()` puts the server into listening mode.
- `accept()` accepts an incoming client connection.

**Q10. What is the difference between `serversocket` and `client_socket`?**

- `serversocket` is used to listen for incoming connections.
- `client_socket` is used for communication with the connected client.

**Q11. Why do we use `byteIndex += 8`?**

To move to the next 8-bit byte.

**Q12. Why do we use `outIndex++`?**

To store each recovered bit at the next position in the original data array.

**Q13. What happens if ESC is followed by a normal byte?**

The program considers the sequence invalid because ESC must be followed by FLAG or ESC.

**Q14. What is the use of `htons()`?**

It converts a port number from host byte order to network byte order.

**Q15. What is the difference between `send()` and `recv()`?**

- `send()` transmits data through a connected socket.
- `recv()` receives data through a connected socket.

---

# 8. Important Corrections Before Execution

There are a few issues in the provided code worth correcting:

1. **Client IP:** Replace `INADDR_ANY` with `INADDR_LOOPBACK` when connecting to a server running on the same machine.

2. **Initialize address structures:** Use `memset(&serveraddress, 0, sizeof(serveraddress));` before configuring the server address in both programs.

3. **Null-terminate received data:** `recv()` does not automatically add `'\0'`. Store its returned byte count and add a null terminator before treating the received buffer as a string.

4. **TCP receiving:** `recv()` may return fewer bytes than requested. For reliable execution, receive data in a loop until the complete message is received or the connection closes.

5. **Array sizes:** Ensure that the stuffed and original arrays have enough space for the additional ESC bytes and terminating null character.

6. **Close both sockets:** The server should close both `client_socket` and `serversocket` after communication.

---

# 9. Execution Order

1. Save the server code in `server.c`.
2. Save the client code in `client.c`.
3. Compile both programs:

```bash
gcc server.c -o server
gcc client.c -o client
```

4. Open two terminals.
5. Run the server first:

```bash
./server
```

6. Run the client in another terminal:

```bash
./client
```

7. Enter binary data in the server terminal.
8. Check the stuffed data at the server and recovered data at the client.

---

# 10. Conclusion

Byte Stuffing and De-stuffing were successfully implemented using TCP socket programming in C. The server inserts an ESC byte before special FLAG and ESC bytes, and the client removes the extra ESC bytes to recover the original data.