# CRC (Cyclic Redundancy Check) Using UDP Sockets in C

## 1. Aim

To implement Cyclic Redundancy Check (CRC) using UDP sockets in C for error detection during data transmission.

## 2. Introduction

CRC stands for **Cyclic Redundancy Check**.

It is an error detection technique used in data communication to check whether the transmitted data has been corrupted.

CRC uses binary division with XOR operation instead of normal subtraction.

There are two programs:

1. **Sender:** Generates the CRC remainder, appends it to the original data, and sends the final data through UDP.
2. **Receiver:** Receives the final data, performs binary division again, and checks whether the remainder is zero.

If the remainder is zero, the receiver accepts the data. Otherwise, it rejects the data.

## 3. Basic Concepts

### A. Data

Data is the original binary message entered by the sender.

Example:

```text
Data = 1101
```

### B. Key / Generator

The key is a predefined binary sequence used for CRC division.

Example:

```text
Key = 1011
```

The key is also called the **generator polynomial** in binary form.

Both sender and receiver must use the same key.

### C. XOR Operation

CRC uses XOR instead of normal subtraction.

| A | B | A XOR B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 0 |

Important points:

- Same bits produce 0.
- Different bits produce 1.

### D. Remainder

The remainder is obtained after dividing the data (with extra zeros appended) by the key using XOR.

This remainder is appended to the original data to generate the final transmitted data.

### E. Number of Zeros to Append

The number of zeros appended is:

```text
n = Key Length - 1
```

For example:

```text
Key = 10011
Key length = 5

n = 5 - 1 = 4
```

Therefore, four zeros are appended to the original data before division.

---

# PART A: SENDER SIDE

## 4. Working of Sender

The sender performs the following steps:

1. Accepts binary data from the user.
2. Accepts the CRC key from the user.
3. Calculates the lengths of the data and key.
4. Calculates `n = keyLen - 1`.
5. Appends `n` zeros to the original data.
6. Performs binary division using XOR.
7. Extracts the final `n` bits as the CRC remainder.
8. Appends the remainder to the original data.
9. Stores the key and final data in a packet structure.
10. Sends the packet to the receiver using UDP.

## 5. Important Functions in Sender

### A. my_strlen()

```c
int my_strlen(char str[]) {
    int i = 0;
    while (str[i] != '\0')
        i++;
    return i;
}
```

**Purpose:** Calculates the length of a string.

Example:

```text
Input = 110101

Output = 6
```

It counts characters until it reaches the null character `'\0'`.

### B. my_strcpy()

```c
void my_strcpy(char destination[], char source[]) {
    int i = 0;

    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    destination[i] = '\0';
}
```

**Purpose:** Copies one string into another.

Example:

```text
Source      = 1011
Destination = 1011
```

It copies each character until the end of the source string and adds the null character.

### C. manual_xor()

```c
int manual_xor(int a, int b)
{
    if (a == 0 && b == 0)
        return 0;
    else if (a == 0 && b == 1)
        return 1;
    else if (a == 1 && b == 0)
        return 1;
    else
        return 0;
}
```

**Purpose:** Performs XOR operation between two binary bits.

The function compares two bits and returns their XOR result.

Example:

```text
1 XOR 0 = 1
1 XOR 1 = 0
0 XOR 0 = 0
```

This function is important because CRC uses XOR for binary division.

### D. Adding Zeros to Data

```c
int dataLen = my_strlen(data);
int keyLen = my_strlen(key);

int n = keyLen - 1;

my_strcpy(newData, data);

for (int i = dataLen; i < dataLen + n; i++)
    newData[i] = '0';

newData[dataLen + n] = '\0';
```

**Purpose:** Appends zeros to the original data before performing CRC division.

The number of zeros depends on the key length.

Formula:

```text
n = Key Length - 1
```

Example:

```text
Original Data = 1101
Key           = 1011

Key Length = 4
n = 4 - 1 = 3
```

After appending three zeros:

```text
New Data = 1101000
```

These extra zeros provide space for the CRC remainder.

### E. Binary Division Using XOR

```c
int totalLen = my_strlen(newData);
int pos = 0;

while (pos <= totalLen - keyLen) {

    while (pos < totalLen && newData[pos] == '0')
        pos++;

    if (pos > totalLen - keyLen)
        break;

    for (int j = 0; j < keyLen; j++) {
        int a = newData[pos + j] - '0';
        int b = key[j] - '0';

        newData[pos + j] = manual_xor(a, b) + '0';
    }

    pos++;
}
```

**Purpose:** Performs binary division using XOR.

This is the main logic of CRC.

Let's understand it:

**1. `pos = 0`**

It represents the current starting position for division.

**2. Skip leading zeros**

```c
while (pos < totalLen && newData[pos] == '0')
    pos++;
```

If the current bit is 0, the program skips it because XOR division is performed only when the current leading bit is 1.

**3. Check whether division is possible**

```c
if (pos > totalLen - keyLen)
    break;
```

If fewer bits remain than the key length, division stops.

**4. Perform XOR**

```c
for (int j = 0; j < keyLen; j++) {
    int a = newData[pos + j] - '0';
    int b = key[j] - '0';

    newData[pos + j] = manual_xor(a, b) + '0';
}
```

It performs XOR between the current section of data and the key.

**5. Move to the next position**

```c
pos++;
```

The program moves forward and repeats the division process.

The division continues until no more valid positions are available.

### F. Extracting the Remainder

```c
for (int i = 0; i < n; i++)
    remainder[i] = newData[totalLen - n + i];

remainder[n] = '\0';
```

**Purpose:** Extracts the last `n` bits after division.

Example:

```text
After Division = 0000000000101
n = 3

Remainder = 101
```

Only the last `n` bits are considered the CRC remainder.

### G. Generating Final Data

```c
my_strcpy(newData, data);

for (int i = 0; i < n; i++)
    newData[dataLen + i] = remainder[i];

newData[dataLen + n] = '\0';
```

**Purpose:** Appends the CRC remainder to the original data.

Formula:

```text
Final Data = Original Data + CRC Remainder
```

Example:

```text
Original Data = 1101
Remainder     = 101

Final Data    = 1101101
```

This final data is transmitted to the receiver.

## 6. UDP Transmission in Sender

### A. Packet Structure

```c
struct Packet {
    char key[100];
    char finalData[200];
};
```

This structure stores both:

- `key` – The generator key.
- `finalData` – The original data combined with the CRC remainder.

Both are sent together in one UDP packet.

### B. Creating the UDP Socket

```c
int sock = socket(AF_INET, SOCK_DGRAM, 0);
```

Creates a UDP socket.

- `AF_INET` – Uses IPv4.
- `SOCK_DGRAM` – Uses UDP.
- `0` – Selects the default protocol for UDP.

### C. Configuring Receiver Address

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(PORT);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");
```

- `AF_INET` – Uses IPv4.
- `htons(PORT)` – Converts the port number into network byte order.
- `127.0.0.1` – Sends data to the same computer.

### D. Sending the Packet

```c
sendto(sock, &packet, sizeof(packet), 0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));
```

Sends the complete packet containing the key and final data to the receiver.

---

# PART B: RECEIVER SIDE

## 7. Working of Receiver

The receiver performs the following steps:

1. Creates a UDP socket.
2. Binds the socket to port 8080.
3. Waits for the sender's packet.
4. Receives the packet using `recvfrom()`.
5. Extracts the key and final data.
6. Calculates the lengths of the received data and key.
7. Performs binary division again using XOR.
8. Checks the last `n` bits of the result.
9. If all the last `n` bits are 0, the data is accepted.
10. Otherwise, the data is rejected.

## 8. Important Functions in Receiver

### A. my_strlen()

```c
int my_strlen(char str[]) {
    int i = 0;
    while (str[i] != '\0')
        i++;
    return i;
}
```

Calculates the length of the received data and key.

### B. manual_xor()

The receiver uses the same XOR function as the sender.

It performs XOR between the received data and the key during division.

### C. Receiving the Packet

```c
struct Packet packet;

int received = recvfrom(
    sock,
    &packet,
    sizeof(packet),
    0,
    (struct sockaddr *)&transmitter,
    &transmitterLen
);
```

**Purpose:** Receives the packet sent by the transmitter.

The received packet contains:

```text
packet.key
packet.finalData
```

The receiver then copies these values into its local variables.

### D. Calculating n

```c
int dataLen = my_strlen(finalData);
int keyLen = my_strlen(key);

int n = keyLen - 1;
```

Calculates the number of CRC remainder bits.

Example:

```text
Key = 10011
Key Length = 5

n = 5 - 1 = 4
```

Therefore, the receiver checks the last four bits after division.

### E. Binary Division at Receiver

```c
int pos = 0;

while (pos <= dataLen - keyLen) {

    while (pos < dataLen && finalData[pos] == '0')
        pos++;

    if (pos > dataLen - keyLen)
        break;

    for (int j = 0; j < keyLen; j++) {
        int a = finalData[pos + j] - '0';
        int b = key[j] - '0';

        finalData[pos + j] = manual_xor(a, b) + '0';
    }

    pos++;
}
```

**Purpose:** Performs the same XOR division as the sender.

The main difference is:

- Sender divides the original data with appended zeros.
- Receiver divides the complete transmitted data containing the CRC remainder.

The receiver should obtain a zero remainder if the received data passes the CRC check.

### F. Checking the Remainder

```c
int error = 0;

for (int i = dataLen - n; i < dataLen; i++) {
    if (finalData[i] != '0') {
        error = 1;
        break;
    }
}
```

**Purpose:** Checks whether all the last `n` bits are zero after division.

Example:

```text
After Division = 0000000000000000

Last 4 bits = 0000
```

Since all the last four bits are zero:

```text
error = 0
```

If even one of the last four bits is 1:

```text
error = 1
```

### G. Accepting or Rejecting Data

```c
if (error == 0) {
    printf("Data Accepted - No Error Detected");
}
else {
    printf("Data Rejected - Error Detected");
}
```

If the remainder is zero, the receiver accepts the data.

If the remainder is non-zero, the receiver rejects the data.

**Important:** CRC detects errors; it does not correct the incorrect bits.

---

# 9. Main Difference Between Sender and Receiver

| Sender | Receiver |
|---|---|
| Accepts original binary data. | Receives the final transmitted data. |
| Accepts the generator key. | Receives the same generator key. |
| Appends zeros to the original data. | Does not append zeros. |
| Performs XOR division. | Performs XOR division again. |
| Extracts the remainder. | Checks the remainder. |
| Appends the remainder to original data. | Checks whether the remainder is zero. |
| Sends the final packet. | Accepts or rejects the data. |

## 10. Compilation and Execution

### Step 1: Create the files

```bash
nano receiver.c
nano sender.c
```

Paste the respective programs.

### Step 2: Compile both programs

```bash
gcc receiver.c -o receiver
gcc sender.c -o sender
```

### Step 3: Run the receiver first

Open Terminal 1:

```bash
./receiver
```

The receiver waits for incoming data.

### Step 4: Run the sender

Open Terminal 2:

```bash
./sender
```

Enter the binary data and key.

---

# 11. Important Points to Remember

1. CRC stands for Cyclic Redundancy Check.
2. CRC is used for error detection.
3. The key is also called the generator polynomial.
4. XOR is used instead of normal subtraction during binary division.
5. The number of zeros appended is `key length - 1`.
6. The remainder is extracted from the last `n` bits after division.
7. Final data = Original data + CRC remainder.
8. Both sender and receiver use the same key.
9. The receiver performs division again to verify the data.
10. A zero remainder means no error is detected.
11. A non-zero remainder means an error is detected.
12. CRC detects errors but does not correct them.

**Note:** A zero CRC remainder does not guarantee that the data is error-free. Some error patterns can go undetected. CRC is an error-detection method, not an error-correction method.

## 12. Conclusion

Thus, CRC is successfully implemented using UDP sockets in C. The sender generates a CRC remainder using XOR division and appends it to the original data. The receiver performs the same division and checks the remainder to determine whether an error is detected during transmission.