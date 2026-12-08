# Byte Count Framing

This example shows byte-count framing: each frame is prefixed with a marker
that tells the receiver how many characters belong to that frame. Unlike
sentinel-based framing, this method does not need a special delimiter between
frames. The transmitter combines the encoded frames into one message and sends
it in a UDP datagram to port `9000`.

## Files

- `transmitter.c` reads frames, adds their length markers, and sends the
  combined message.
- `receiver.c` receives the message, decodes each marker, and prints each
  recovered frame.
- `transmitter` and `receiver` are executable files. `byteCount_Trans` and
  `byteCount_Recv` are also present; the instructions below rebuild the
  executables from the C source.

## Encoding used by this code

The transmitter writes one ASCII digit before each frame. The digit represents
the number of characters in that frame **plus one for the marker itself**.
Therefore the receiver subtracts one from the digit to get the frame's actual
content length.

For example, with two frames, `ABC` and `DE`:

| Frame | Content length | Marker value | Encoded part |
|---|---:|---:|---|
| `ABC` | 3 | 3 + 1 = 4 | `4ABC` |
| `DE` | 2 | 2 + 1 = 3 | `3DE` |

The complete message sent is:

```text
4ABC3DE
```

The receiver reads `4`, copies the next `4 - 1 = 3` characters (`ABC`), then
continues at the next marker (`3`).

## Detailed walkthrough: `transmitter.c`

### Headers

The standard C headers provide input/output, memory/string helpers, and
process utilities. The POSIX headers (`unistd.h`, `arpa/inet.h`,
`sys/socket.h`, and `netinet/in.h`) provide `close()`, IP address helpers, UDP
socket functions, and socket address structures.

### `len()`

```c
int len(char len[10]) {
    int n = 0;
    while (len[n] != '\0') n++;
    return n + 1;
}
```

This function walks through a null-terminated frame until it reaches `'\0'`.
It returns the number of frame characters plus one. That extra one is the
length-marker character, so a three-character frame returns `4`. Despite its
name, the parameter `len` is an array of characters, not an integer length.

### Input and storage

```c
char data[100][10];
char res[100] = "";
int n;
```

- `data` reserves space for up to 100 frames, each stored in a 10-character
  array (including its terminating null character).
- `res` is the buffer for the encoded message.
- `n` is the number of frames the user says they will enter.

The program prompts for `n`, then reads each frame into `data[i]` using
`scanf("%s", data[i])`. The code assumes that the entered count and frame
lengths fit these arrays; it does not check either condition.

### Building the encoded message

```c
int k = 0;
for (int i = 0; i < n; i++) {
    int length = len(data[i]);
    res[k++] = length + '0';
    for (int j = 0; j < length - 1; j++) res[k++] = data[i][j];
}
res[k] = '\0';
```

- `k` is the next position to fill in `res`.
- For each frame, `len(data[i])` calculates its content length plus one.
- `length + '0'` converts a small integer such as `4` to the ASCII character
  `'4'`. This works only for single-digit values.
- The inner loop copies the frame's content characters. `length - 1` is used
  because `length` includes the marker.
- After all frames are added, `res[k] = '\0'` terminates the in-memory C
  string. The null terminator is not included in the UDP send length.

### Sending with UDP

```c
int transmitterSocket = socket(AF_INET, SOCK_DGRAM, 0);
```

This creates an IPv4 (`AF_INET`) UDP (`SOCK_DGRAM`) socket. The code then fills
`receiverAddress` with port `9000` and an address, and calls `sendto()` with
`res` and `k`. Passing `k` sends the encoded characters but not the string's
terminating null character. Finally, it prints the original frames and encoded
message and closes the socket.

There is an address issue in the current source: the sender sets
`sin_addr.s_addr` to `INADDR_ANY`. That is a wildcard bind address, not the
intended explicit destination for `sendto()`. For a receiver on the same
machine, the destination should be `127.0.0.1`; for a remote receiver, use its
reachable IP address. The receiver can use `INADDR_ANY` when binding to listen
on all local interfaces.

## Detailed walkthrough: `receiver.c`

### Buffers and socket setup

```c
char data[100] = "";
char recv[100];
struct sockaddr_in receiverAddress, transmitterAddress;
socklen_t len = sizeof(transmitterAddress);
int receivedData[400];
```

- `recv` is intended to hold the encoded datagram.
- `receiverAddress` describes the local address and port to listen on.
- `transmitterAddress` is filled with the sender's address by `recvfrom()`.
- `len` supplies the size of that sender-address structure to `recvfrom()`.
- `data` and `receivedData` are declared but are not used in the decoding.

The program creates a UDP socket, sets the listening port to `9000`, and calls
`bind()`. `INADDR_ANY` makes the socket listen on any local network interface.

### Receiving and printing

```c
recvfrom(receiverSocket, recv, sizeof(recv) - 1, 0,
         (struct sockaddr *)&transmitterAddress, &len);
printf("\nReceived Data: %s\n", recv);
```

`recvfrom()` copies a datagram into `recv` and returns the number of bytes
received, but this code ignores that return value. It reserves one byte by
passing `sizeof(recv) - 1`, apparently to leave room for a C-string terminator;
however, it never writes `'\0'` at the received length. As a result, printing
`recv` with `%s` is not guaranteed to stop at the end of the datagram.

### Decoding frames

```c
int i = 0;
while (recv[i] != '\0') {
    char frame[20] = "";
    int k = 0;
    int len = (recv[i] - '0') - 1;

    for (int j = i + 1; j < 1 + len + i; j++)
        frame[k++] = recv[j];

    i += len + 1;
    frame[k] = '\0';
    printf("\nFrame: %s", frame);
}
```

- `i` points to the marker for the next frame.
- `recv[i] - '0'` converts an ASCII digit such as `'4'` into integer `4`.
- Subtracting one gives the number of content characters, excluding the
  marker.
- The `for` loop copies those content characters, starting at `i + 1`, into
  `frame`.
- `i += len + 1` advances past both the marker and its frame content.
- `frame[k] = '\0'` makes the extracted frame a null-terminated C string for
  printing.

For the message `4ABC3DE`, the first loop iteration gets `len = 4 - 1 = 3`,
copies `ABC`, and advances `i` by `3 + 1` to the second marker. The next
iteration gets `len = 3 - 1 = 2`, copies `DE`, and advances past that frame.

The loop's `recv[i] != '\0'` condition has the same null-termination problem
described above. A robust decoder should use the exact byte count returned by
`recvfrom()` and check that every marker and frame fits within that count.

## Build and run

The source uses POSIX socket headers and `unistd.h`, so build it in a
POSIX-compatible environment such as Linux, macOS, or WSL:

```sh
gcc -Wall -Wextra -o receiver receiver.c
gcc -Wall -Wextra -o transmitter transmitter.c
```

Open two terminals in this folder. Start the receiver first:

```sh
./receiver
```

Then run the transmitter and enter the frame count followed by each frame:

```sh
./transmitter
```

For example, enter `2` as the frame count, then `ABC` and `DE` as the frames.
After correcting the transmitter destination address for loopback, the
receiver should decode and print `ABC` and `DE` separately.

## Important constraints in the current implementation

- The marker is one decimal digit and includes itself in the count. The largest
  supported frame content is therefore eight characters (`9` marker value).
  Longer frames generate a non-digit marker and cannot be decoded correctly.
- `scanf("%s", data[i])` has no width limit. A frame longer than the array can
  overflow it. The frame count is also not checked against the 100 available
  entries.
- `res` is only 100 bytes, and the combined encoded message is not checked
  against that capacity.
- The receiver does not null-terminate the received bytes or use the byte count
  returned from `recvfrom()` to control parsing.
- Socket creation, `bind()`, `recvfrom()`, and `sendto()` return values are not
  checked for errors.
- UDP does not guarantee delivery or ordering. This example has no
  acknowledgment or retransmission logic.
