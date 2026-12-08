# Hamming Code Error Detection and Correction Using UDP

## 1. Aim

To implement Hamming Code using UDP sockets in C for detecting and correcting single-bit errors during data transmission.

## 2. Introduction

Hamming Code is an error detection and correction technique used in data communication.

It adds extra bits called **parity bits** to the original binary data.

These parity bits help the receiver:
- Detect whether an error has occurred.
- Identify the position of a single incorrect bit.
- Correct the incorrect bit.
- Recover the original data.

In this practical, the sender generates the Hamming code and sends it to the receiver using UDP sockets.

The receiver checks the parity bits and corrects an error if one is detected.

## 3. Basic Concepts

### A. Data Bits

These are the original binary bits entered by the user.

Example:

```text
1011
```

Here, the number of data bits is 4.

### B. Parity Bits

Parity bits are additional bits inserted into specific positions of the Hamming code.

Their positions are always powers of 2:

```text
1, 2, 4, 8, 16, 32, ...
```

For example, if the total number of bits is 7, the parity bits are placed at positions:

```text
1, 2, 4
```

The remaining positions contain the original data bits.

### C. Even Parity

This program uses **even parity**.

It means the total number of 1s in a parity group must be even.

- If the number of 1s is even, parity bit = 0.
- If the number of 1s is odd, parity bit = 1.

Example:

```text
Data bits = 101
Number of 1s = 2

Parity bit = 0
```

If the number of 1s is 3, the parity bit will be 1 to make the total even.

---

# PART A: SENDER SIDE

## 4. Working of Sender

The sender performs the following steps:

1. Accepts binary data from the user.
2. Checks whether the input contains only 0s and 1s.
3. Calculates the required number of parity bits.
4. Inserts parity bits at positions 1, 2, 4, 8, 16, etc.
5. Calculates the values of the parity bits.
6. Generates the final Hamming code.
7. Allows the user to select a bit position to alter (0 means no error).
8. Sends the final Hamming code through UDP using `sendto()`.

## 5. Important Functions in Sender

### A. find_length()

```c
int find_length(char str[]) {
    int i = 0;
    while (str[i] != '\0') i++;
    return i;
}
```

**Purpose:** Calculates the length of the input binary string.

Example:

```text
Input = 101101

Output = 6
```

It keeps counting characters until it reaches the null character `'\0'`.

### B. is_parity_position()

```c
int is_parity_position(int position) {
    int power = 1;

    for (int i = 0; i < 32; i++) {
        if (position > 0 && power == position)
            return 1;
        else
            power = power * 2;
    }

    return 0;
}
```

**Purpose:** Checks whether a given position is reserved for a parity bit.

Parity positions are powers of 2:

```text
1, 2, 4, 8, 16, 32...
```

Example:

| Position | Result |
|---|---|
| 1 | 1 (Parity position) |
| 2 | 1 (Parity position) |
| 3 | 0 (Data position) |
| 4 | 1 (Parity position) |
| 5 | 0 (Data position) |
| 8 | 1 (Parity position) |

It returns:
- `1` if the position is a parity position.
- `0` if it is a data position.

### C. calculate_parity_bits()

```c
int calculate_parity_bits(int data_bits) {
    int parity_bits = 0;

    for (int r = 0; r <= 20; r++) {
        int capacity = 1;

        for (int j = 0; j < r; j++)
            capacity = capacity * 2;

        if (capacity < data_bits + r + 1)
            continue;
        else {
            parity_bits = r;
            break;
        }
    }

    return parity_bits;
}
```

**Purpose:** Calculates how many parity bits are required for the given number of data bits.

The formula used is:

\[
2^r \geq m+r+1
\]

Where:

- `m` = Number of original data bits.
- `r` = Number of parity bits.

**Example: Suppose the input contains 12 data bits.**

So:

```text
m = 12
```

We try different values of `r`.

| r | 2^r | m + r + 1 | Condition |
|---|---:|---:|---|
| 1 | 2 | 14 | False |
| 2 | 4 | 15 | False |
| 3 | 8 | 16 | False |
| 4 | 16 | 17 | False |
| 5 | 32 | 18 | True |

The first value satisfying the condition is `r = 5`.

Therefore:

```text
Data bits   = 12
Parity bits = 5
Total bits  = 12 + 5 = 17
```

This means five parity bits are required.

### D. calculate_parity()

```c
void calculate_parity(int *hamming,
                      int total_bits,
                      int parity_position)
```

**Purpose:** Calculates the value of an individual parity bit.

It counts the number of 1s in the positions covered by that parity bit.

The program uses these groups:

| Parity bit | Positions checked |
|---|---|
| P1 | 1, 3, 5, 7, 9, 11, 13, 15, 17 |
| P2 | 2, 3, 6, 7, 10, 11, 14, 15 |
| P4 | 4, 5, 6, 7, 12, 13, 14, 15 |
| P8 | 8, 9, 10, 11, 12, 13, 14, 15 |
| P16 | 16, 17 |

The parity bit's own position is initially 0, so it is included in the group without changing the initial count.

**Example:**

Suppose the positions covered by P1 contain:

```text
1, 0, 1, 1
```

Number of 1s = 3.

Since 3 is odd:

```text
P1 = 1
```

Now the total number of 1s becomes 4, which is even.

Similarly, all other parity bits are calculated.

**Important:** The program uses fixed parity groups designed for Hamming codes up to 17 total bits.

### E. print_hamming()

```c
void print_hamming(int *hamming, int total_bits)
```

**Purpose:** Displays the Hamming code along with its position numbers.

The positions are displayed from highest to lowest, from left to right.

For example:

```text
Position : 7 6 5 4 3 2 1
Hamming  : 1 0 1 1 0 1 0
```

Position 1 is always the rightmost bit.

### F. array_to_string()

```c
void array_to_string(int *hamming,
                     int total_bits,
                     char result[])
```

**Purpose:** Converts the Hamming array into a binary string.

The array stores bits using their position numbers, where position 1 is the rightmost bit.

Therefore, the function reverses the array order while creating the string.

Example:

```text
Array positions: 1 2 3 4 5 6 7
Array values   : 0 1 0 1 1 0 1

Final string   : 1011010
```

## 6. How Data Bits and Parity Bits Are Arranged

Suppose the original data is:

```text
1011
```

The data bits are inserted into positions that are not powers of 2.

For a 7-bit Hamming code:

| Position | 7 | 6 | 5 | 4 | 3 | 2 | 1 |
|---|---|---|---|---|---|---|---|
| Type | D4 | D3 | D2 | P4 | D1 | P2 | P1 |

The parity positions are:

```text
1, 2, 4
```

The remaining positions contain the original data.

In the sender code:

```c
for (int position = total_bits; position >= 1; position--) {
    if (is_parity_position(position)) {
        arr[position] = 0;
    } else {
        arr[position] = arr[data_index];
        data_index--;
    }
}
```

This loop places the data bits into the non-parity positions and initially sets all parity positions to 0.

After that, `calculate_parity()` calculates the actual parity values.

## 7. Error Simulation in Sender

```c
printf("\nEnter bit position to alter (0 for no error): ");
scanf("%d", &error_position);
```

The user can enter a position to simulate an error.

```c
if (error_position != 0) {
    arr[error_position] = !arr[error_position];
}
```

The `!` operator reverses the bit:

```text
0 becomes 1
1 becomes 0
```

Example:

```text
Original bit at position 6 = 0
Altered bit at position 6 = 1
```

The altered Hamming code is then sent to the receiver.

## 8. UDP Transmission in Sender

```c
sockfd = socket(AF_INET, SOCK_DGRAM, 0);
```

Creates a UDP socket.

```c
receiver_address.sin_family = AF_INET;
receiver_address.sin_port = htons(PORT);
receiver_address.sin_addr.s_addr = inet_addr("127.0.0.1");
```

Configures the receiver's address.

- `AF_INET` – Uses IPv4.
- `SOCK_DGRAM` – Uses UDP.
- `PORT` – Uses port 8080.
- `127.0.0.1` – Sends data to the same computer.

```c
sendto(sockfd, final_data,
       find_length(final_data) + 1,
       0,
       (struct sockaddr *)&receiver_address,
       sizeof(receiver_address));
```

Sends the generated Hamming code to the receiver.

The `+1` includes the null character `'\0'` in the transmitted string.

---

# PART B: RECEIVER SIDE

## 9. Working of Receiver

The receiver performs the following steps:

1. Creates a UDP socket.
2. Binds the socket to port 8080.
3. Waits for the Hamming code.
4. Receives the code using `recvfrom()`.
5. Calculates the number of parity bits from the received code length.
6. Checks all parity groups.
7. Calculates the error position using the syndrome.
8. Corrects the incorrect bit if an error is detected.
9. Removes the parity bits.
10. Displays the original data.

## 10. Important Functions in Receiver

### A. find_length()

It calculates the length of the received Hamming code.

Example:

```text
Received code = 11011010011010100

Length = 17
```

### B. is_parity_position()

It checks whether a position is reserved for a parity bit.

The parity positions are:

```text
1, 2, 4, 8, 16...
```

The receiver uses this function later to remove parity bits and recover the original data.

### C. calculate_parity_bits()

This function is different from the sender's function.

Receiver code:

```c
int calculate_parity_bits(int total_bits) {
    int parity_bits = 0;

    for (int r = 0; r <= 20; r++) {
        int power = 1;

        for (int j = 0; j < r; j++)
            power = power * 2;

        if (power > total_bits)
            break;
        else
            parity_bits = r + 1;
    }

    return parity_bits;
}
```

**Purpose:** Calculates the number of parity bits from the total length of the received Hamming code.

Unlike the sender, the receiver already has the complete Hamming code, so it does not need to calculate the number of parity bits using the original data length.

**Example:**

Suppose the received Hamming code has 17 bits.

```text
total_bits = 17
```

The function checks powers of 2:

| r | power = 2^r | Is power ≤ 17? | parity_bits |
|---|---:|---|---:|
| 0 | 1 | Yes | 1 |
| 1 | 2 | Yes | 2 |
| 2 | 4 | Yes | 3 |
| 3 | 8 | Yes | 4 |
| 4 | 16 | Yes | 5 |
| 5 | 32 | No | Loop stops |

Therefore:

```text
Parity bits = 5
```

The receiver knows:

```text
Total bits  = 17
Parity bits = 5
Data bits   = 17 - 5 = 12
```

**Simple difference:**

- Sender calculates parity bits using the number of original data bits.
- Receiver calculates parity bits using the total received Hamming code length.

### D. check_parity()

```c
int check_parity(int *hamming,
                 int total_bits,
                 int parity_position)
```

**Purpose:** Checks whether a parity group contains an error.

It uses the same parity groups as the sender.

Unlike the sender's `calculate_parity()`, this function does not generate a parity bit. It checks whether the received parity group follows even parity.

If the number of 1s is:

- Even → Returns `0` (No error in this parity group).
- Odd → Returns `1` (Error indicated by this parity group).

Example:

```text
Received parity group = 1 0 1 1

Number of 1s = 3

Odd number of 1s
Therefore, parity check = 1
```

### E. How is the Error Position Calculated?

This is the most important logic on the receiver side.

```c
int altered_bit = 0;

for (int i = 0; i < parity_bits; i++) {
    int parity_position = 1;

    for (int j = 0; j < i; j++)
        parity_position = parity_position * 2;

    int error = check_parity(arr, total_bits, parity_position);

    if (error == 1)
        altered_bit += parity_position;
}
```

The receiver checks all parity groups.

Every failed parity check contributes its position value to `altered_bit`.

This sum is called the **syndrome value**.

Example:

Suppose the results are:

| Parity check | Result |
|---|---:|
| P1 | 0 |
| P2 | 1 |
| P4 | 1 |
| P8 | 0 |
| P16 | 0 |

The failed parity checks are P2 and P4.

Therefore:

```text
altered_bit = 2 + 4

altered_bit = 6
```

This means the error is at position 6.

### F. Correcting the Error

```c
if (altered_bit == 0) {
    printf("\nNo error detected.\n");
}
else {
    printf("\nError detected at position %d.\n", altered_bit);

    arr[altered_bit] = !arr[altered_bit];

    printf("Bit corrected.\n");
}
```

If `altered_bit` is 0, no error is indicated.

Otherwise, the receiver reverses the bit at the calculated position.

Example:

```text
Incorrect bit at position 6 = 1

After correction:

Correct bit at position 6 = 0
```

The original Hamming code is recovered.

### G. Removing Parity Bits

After correcting the error, the receiver removes the parity bits to recover the original data.

```c
int data_bits = total_bits - parity_bits;
int data_index = 1;

for (int position = 1; position <= total_bits; position++) {
    if (is_parity_position(position))
        continue;
    else {
        arr[data_index] = arr[position];
        data_index++;
    }
}
```

**How does this work?**

- It checks every position.
- If the position is a parity position, it skips it.
- Otherwise, it copies the data bit into the beginning of the array.

Example:

```text
Positions:  7 6 5 4 3 2 1
Code:       1 0 1 1 0 1 0
```

Parity positions are 1, 2 and 4.

After removing them:

```text
Data bits = 1 0 1 0
```

### H. Recovering the Original Data

```c
for (int i = 1; i <= data_bits; i++)
    original_data[data_bits - i] = arr[i] + '0';

original_data[data_bits] = '\0';
```

The receiver converts the extracted array back into a binary string.

The order is reversed while creating the string because position 1 is stored at the rightmost side of the Hamming code.

Finally, the original data is displayed.

## 11. UDP Functions Used in Receiver

### socket()

```c
socket(AF_INET, SOCK_DGRAM, 0);
```

Creates a UDP socket.

### bind()

```c
bind(sockfd, (struct sockaddr *)&receiver_address,
     sizeof(receiver_address));
```

Assigns port 8080 to the receiver socket so that it can receive data on that port.

### recvfrom()

```c
recvfrom(sockfd, received_data, MAX_SIZE - 1, 0,
         (struct sockaddr *)&transmitter_address,
         &address_length);
```

Receives the Hamming code sent by the transmitter.

### close()

```c
close(sockfd);
```

Closes the socket after communication is completed.

---

# 12. Compilation and Execution

### Step 1: Create the files

```bash
nano receiver.c
nano sender.c
```

Paste the respective receiver and sender code.

### Step 2: Compile both files

```bash
gcc receiver.c -o receiver
gcc sender.c -o sender
```

### Step 3: Run the receiver first

Open Terminal 1:

```bash
./receiver
```

The receiver waits for the Hamming code.

### Step 4: Run the sender

Open Terminal 2:

```bash
./sender
```

Enter the binary data and the bit position to alter.

---

# 13. Important Points to Remember

1. Hamming Code adds parity bits to the original data.
2. Parity bit positions are powers of 2: 1, 2, 4, 8, 16, etc.
3. This program uses even parity.
4. The sender calculates and inserts the parity bits.
5. The sender can intentionally alter one bit to simulate an error.
6. The receiver checks the parity groups.
7. The sum of failed parity positions gives the error position (syndrome).
8. The receiver corrects the identified single-bit error by reversing that bit.
9. Finally, the receiver removes parity bits to recover the original data.
10. UDP is used to transmit the Hamming code through port 8080.

**Important limitation:** This implementation is designed for single-bit error correction. Its parity groups are hardcoded for a maximum of 17 total bits (12 data bits and 5 parity bits). It does not reliably handle multiple-bit errors or larger inputs.

## 14. Conclusion

Thus, Hamming Code is successfully implemented using UDP sockets in C. The sender generates the Hamming code by adding parity bits and transmits it to the receiver. The receiver checks the parity groups, identifies and corrects a single-bit error, and extracts the original binary data.