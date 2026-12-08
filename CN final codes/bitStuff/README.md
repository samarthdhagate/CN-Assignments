# Bit Stuffing and De-stuffing Using UDP

## 1. Aim

To implement Bit Stuffing and De-stuffing using UDP socket programming in C.

The sender performs bit stuffing by inserting a `0` after every five consecutive `1`s in the original data. The receiver removes the extra `0` bits to recover the original data.

# 4. Theory

**What is Bit Stuffing?**

Bit Stuffing is a technique used in the Data Link Layer to prevent data from accidentally containing the same pattern as the frame delimiter.

- Starting flag: `01111110`
- Ending flag: `01111110`
- Whenever five consecutive `1`s occur in the original data, the sender inserts an additional `0`.
- The receiver removes this additional `0` to recover the original data.

**Why is Bit Stuffing required?**

The flag `01111110` identifies the beginning and end of a frame. Bit stuffing ensures that this flag pattern does not accidentally occur inside the data.

---

# 5. Sender Code Explanation

### Step 1: Declare the flag and arrays

```c
char flag[] = "01111110";
char data[400];
char stuffed[500] = "";
```

- `flag`: Stores the 8-bit frame delimiter.
- `data`: Stores the original input from the user.
- `stuffed`: Stores the final data after inserting extra zeros.

### Step 2: Take input

```c
printf("Enter data: ");
scanf("%s", data);
```

Accepts the original binary data from the user.

### Step 3: Initialize variables

```c
int i = 0, k = 0, count = 0;
```

- `i`: Tracks the position in original data.
- `k`: Tracks the position in the stuffed array.
- `count`: Counts consecutive `1`s.

### Step 4: Add the starting flag

```c
for(int j=0; j<8; j++) {
    stuffed[k++] = flag[j];
}
```

Copies all 8 bits of the starting flag into the stuffed array.

### Step 5: Perform Bit Stuffing

```c
while(data[i] != '\0') {

    stuffed[k++] = data[i];

    if(data[i] == '1') {
        count++;
    }
    else {
        count = 0;
    }

    if(count == 5) {
        stuffed[k++] = '0';
        count = 0;
    }

    i++;
}
```

**Main logic:**

1. Copy the current bit into the stuffed array.
2. If the bit is `1`, increment the counter.
3. If the bit is `0`, reset the counter to zero.
4. When the counter becomes 5, insert an extra `0`.
5. Reset the counter and continue processing.

**Important:** The extra `0` is inserted immediately after the fifth consecutive `1`.

### Step 6: Add the ending flag

```c
for(int j=0; j<8; j++) {
    stuffed[k++] = flag[j];
}
```

Adds the ending flag to mark the end of the frame.

### Step 7: Terminate the string

```c
stuffed[k] = '\0';
```

Adds the null character to mark the end of the string.

### Step 8: Create UDP socket

```c
transmitterSocket = socket(AF_INET,SOCK_DGRAM,0);
```

Creates a UDP socket.

- `AF_INET`: Uses IPv4.
- `SOCK_DGRAM`: Uses UDP.
- `0`: Automatically selects the default protocol for UDP.

### Step 9: Configure receiver address

```c
receiverAddress.sin_family = AF_INET;
receiverAddress.sin_port = htons(9000);
receiverAddress.sin_addr.s_addr = INADDR_ANY;
```

- `sin_family`: Specifies IPv4.
- `sin_port`: Specifies port 9000.
- `sin_addr.s_addr`: Specifies the destination IP address.

**Note:** For sending to the receiver on the same machine, use `INADDR_LOOPBACK` instead of `INADDR_ANY` (or use `inet_pton()` to specify the receiver's actual IP).

### Step 10: Send data

```c
sendto(transmitterSocket, stuffed, k, 0,
       (struct sockaddr *)&receiverAddress,
       sizeof(receiverAddress));
```

Sends the stuffed data to the receiver using UDP.

- `transmitterSocket`: Sender socket descriptor.
- `stuffed`: Data to be transmitted.
- `k`: Number of bytes to send.
- `0`: Default flags.
- `receiverAddress`: Receiver's address.
- `sizeof(receiverAddress)`: Size of receiver address structure.

### Step 11: Close socket

```c
close(transmitterSocket);
```

Closes the sender socket.

---

# 6. Receiver Code Explanation

### Step 1: Declare variables

```c
char flag[] = "01111110";
char received[400];
char data[400] = "";
```

- `flag`: Stores the frame delimiter.
- `received`: Stores the complete received frame.
- `data`: Stores the original data after de-stuffing.

### Step 2: Create UDP socket

```c
receiverSocket = socket(AF_INET,SOCK_DGRAM,0);
```

Creates a UDP socket to receive data.

### Step 3: Configure receiver address

```c
receiverAddress.sin_family = AF_INET;
receiverAddress.sin_port = htons(9000);
receiverAddress.sin_addr.s_addr = INADDR_ANY;
```

- `sin_family`: IPv4 address family.
- `sin_port`: Port number 9000.
- `sin_addr.s_addr`: Allows the receiver to accept packets on available local interfaces.

### Step 4: Bind the socket

```c
bind(receiverSocket, (struct sockaddr *)&receiverAddress,
     sizeof(receiverAddress));
```

Binds the receiver socket to port 9000 so it can receive incoming UDP packets.

### Step 5: Receive data

```c
recvfrom(receiverSocket, received, sizeof(received)-1, 0,
         (struct sockaddr *)&transmitterAddress, &len);
```

Receives the stuffed frame from the sender.

- `receiverSocket`: Receiver socket descriptor.
- `received`: Buffer where incoming data is stored.
- `sizeof(received)-1`: Maximum number of bytes received.
- `0`: Default flags.
- `transmitterAddress`: Stores sender's address.
- `&len`: Stores the sender address structure length.

### Step 6: Initialize variables

```c
int i = 8, k = 0, count = 0;
```

- `i = 8`: Skips the first 8 bits because they represent the starting flag.
- `k = 0`: Starts storing original data from index zero.
- `count = 0`: Counts consecutive ones.

### Step 7: Check the ending flag

```c
while(received[i] != '\0') {
    int match = 1;

    for(int j=0; j<8; j++) {
        if(received[i+j] != flag[j]) {
            match = 0;
            break;
        }
    }

    if(match) {
        break;
    }
```

This checks whether the ending flag `01111110` has been reached.

- `match = 1`: Initially assumes the flag matches.
- The `for` loop compares the next 8 bits with the flag.
- If any bit differs, `match` becomes 0.
- If all 8 bits match, the loop stops using `break`.

### Step 8: Copy the data bit

```c
data[k++] = received[i];
```

Copies the current received bit into the original data array.

### Step 9: Count consecutive ones

```c
if(received[i] == '1') {
    count++;
}
else {
    count = 0;
}
```

- If the received bit is `1`, increment the counter.
- If it is `0`, reset the counter.

### Step 10: Remove the stuffed zero

```c
if(count == 5) {
    i++;
    count = 0;
}
```

When five consecutive `1`s are detected, the next bit is the stuffed `0`.

Therefore:
- `i++` skips the extra zero.
- `count = 0` resets the counter.

### Step 11: Move to the next bit

```c
i++;
```

Moves to the next bit after processing the current bit.

### Step 12: Terminate original data

```c
data[k] = '\0';
```

Adds the null character to terminate the recovered string.

### Step 13: Display the output

```c
printf("Received data: %s\n\n", received);
printf("Original data: %s\n", data);
```

- First statement prints the complete received frame.
- Second statement prints the original data after removing stuffed zeros.

### Step 14: Close socket

```c
close(receiverSocket);
```

Closes the receiver socket.

---

# 7. Sample Input and Output

### Input at Sender

```text
Enter data: 1111101111110
```

### Bit Stuffing Process

| Original bit | Consecutive 1 count | Action |
|---|---:|---|
| 1 | 1 | Copy 1 |
| 1 | 2 | Copy 1 |
| 1 | 3 | Copy 1 |
| 1 | 4 | Copy 1 |
| 1 | 5 | Insert 0 |
| 0 | 0 | Copy 0 |
| 1 | 1 | Copy 1 |
| 1 | 2 | Copy 1 |
| 1 | 3 | Copy 1 |
| 1 | 4 | Copy 1 |
| 1 | 5 | Insert 0 |
| 1 | 1 | Copy 1 |
| 0 | 0 | Copy 0 |

### Final Stuffed Data

```text
Starting Flag : 01111110

Original Data : 1111101111110

Stuffed Data  : 111110011111010

Ending Flag   : 01111110
```

**Complete transmitted frame:**

```text
0111111011111001111101001111110
```

### Output at Sender

```text
Enter data: 1111101111110

Stuffed Data : 0111111011111001111101001111110
```

### Output at Receiver

```text
Received data: 0111111011111001111101001111110

Original data: 1111101111110
```

**Final Result:** The receiver successfully removes the stuffed zeros and recovers the original data.

---

# 8. Important Viva Questions

**Q1. What is Bit Stuffing?**

Bit Stuffing is a technique in which an extra 0 is inserted after every five consecutive 1s.

**Q2. Why do we use Bit Stuffing?**

To prevent the data from accidentally matching the flag pattern.

**Q3. What is the flag used in this program?**

`01111110`

**Q4. Why is zero inserted after five consecutive ones?**

To ensure that the flag pattern does not appear inside the data.

**Q5. What is De-stuffing?**

Removing the extra zero inserted by the sender to recover the original data.

**Q6. Why is `i = 8` used in the receiver?**

To skip the first 8 bits, which represent the starting flag.

**Q7. Why is `count = 0` used after inserting or removing a zero?**

To reset the consecutive-one counter and start counting again.

**Q8. Why do we use UDP?**

UDP provides connectionless communication and allows data to be sent without establishing a connection.

**Q9. What is the difference between `sendto()` and `recvfrom()`?**

- `sendto()` sends data to a specified destination.
- `recvfrom()` receives data and can also store the sender's address.

**Q10. Why do we use `htons(9000)`?**

It converts the port number from host byte order to network byte order.

**Q11. Why do we use `bind()` in the receiver?**

To associate the receiver socket with a specific port number.

**Q12. Why is `SOCK_DGRAM` used?**

Because it specifies that the socket uses UDP communication.

---

# 9. Important Corrections Before Execution

There are two important issues in the provided code that should be corrected for reliable execution.

**1. Correct the sender destination IP**

Currently:

```c
receiverAddress.sin_addr.s_addr = INADDR_ANY;
```

Use:

```c
receiverAddress.sin_addr.s_addr = INADDR_LOOPBACK;
```

This sends to the local machine where the receiver is running.

**2. Null-terminate the received buffer**

Currently, `recvfrom()` does not automatically add `'\0'` to the received data.

Replace the receiver's `recvfrom()` statement with:

```c
int n = recvfrom(receiverSocket, received,
                 sizeof(received)-1, 0,
                 (struct sockaddr *)&transmitterAddress, &len);

if(n < 0) {
    perror("recvfrom");
    return 1;
}

received[n] = '\0';
```

This ensures that the receiver's string-processing loop has a proper terminating character.

**Execution Order:**

1. Compile both sender and receiver programs.
2. Run the receiver first.
3. Run the sender in another terminal.
4. Enter the binary data in the sender.
5. Observe the stuffed data at the sender.
6. Observe the original recovered data at the receiver.

---

# 10. Conclusion

Bit Stuffing and De-stuffing were successfully implemented using UDP socket programming in C. The sender inserts a zero after every five consecutive ones, and the receiver removes the inserted zeros to recover the original data.