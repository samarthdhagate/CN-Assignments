# **README – File Transfer using UDP Socket Programming in C**

## **1. Aim**

To implement file transfer between a sender and receiver using UDP socket programming in C.

The program allows the sender to select and transmit different types of files (Text, Audio and Video) to the receiver.

The receiver accepts the incoming packets, reconstructs the original file and saves it with the appropriate filename.

The program demonstrates:

- UDP socket communication.
- File handling in C.
- Sending files in multiple packets.
- Sequence numbers and acknowledgements (ACK).
- Timeout and retransmission.
- Handling duplicate and missing packets.
- End-of-file detection.

## **2. Basic Concept**

UDP (User Datagram Protocol) is a connectionless transport protocol. It sends data in the form of datagrams without establishing a connection.

However, UDP does not guarantee packet delivery. Therefore, this program implements basic reliability at the application level using:

1. **Sequence Number:** Identifies each packet.
2. **Acknowledgement (ACK):** Confirms successful packet reception.
3. **Timeout:** Detects when an ACK is not received.
4. **Retransmission:** Resends a packet if its ACK is not received.
5. **End Packet:** Indicates that the complete file has been transmitted.

There are two programs:

- **Sender:** Reads a file, divides it into smaller packets and sends them to the receiver.
- **Receiver:** Receives packets, checks their sequence numbers, writes the data into a file and sends ACKs.

## **3. UDP Socket Communication**

### **Socket functions used**

| Function       | Purpose                                         |
| -------------- | ----------------------------------------------- |
| `socket()`     | Creates a UDP socket.                           |
| `bind()`       | Assigns an IP address and port to the receiver. |
| `sendto()`     | Sends data to another socket.                   |
| `recvfrom()`   | Receives data from another socket.              |
| `setsockopt()` | Sets socket options such as receive timeout.    |
| `htons()`      | Converts port number into network byte order.   |
| `inet_addr()`  | Converts IPv4 address into network format.      |
| `memset()`     | Initializes memory with zero values.            |
| `close()`      | Closes the socket.                              |

### **How sender and receiver communicate**

**Sender configuration:**

```
server.sin_family = AF_INET;
server.sin_port = htons(PORT);
server.sin_addr.s_addr = inet_addr("127.0.0.1");
```

**Receiver configuration:**

```
server.sin_family = AF_INET;
server.sin_port = htons(PORT);
server.sin_addr.s_addr = INADDR_ANY;
```

Here:

- `AF_INET`: Specifies IPv4 communication.
- `SOCK_DGRAM`: Specifies UDP communication.
- `PORT 8080`: Port on which the receiver listens.
- `127.0.0.1`: Loopback address used for communication on the same computer.
- `INADDR_ANY`: Allows the receiver to accept packets addressed to any of its local network interfaces.

The receiver uses `bind()` to reserve port 8080.

The sender does not explicitly use `bind()`. The operating system automatically assigns an available local port.

**Important:** UDP does not establish a connection like TCP. The sender simply sends datagrams to the receiver's IP address and port.

## **4. Packet Structure**

Both programs use the same packet structure:

```
#define PORT 8080
#define SIZE 1024

struct packet {
    uint32_t seq;
    uint16_t len;
    char data[SIZE];
};
```

Explanation:

| Field  | Purpose                                               |
| ------ | ----------------------------------------------------- |
| `seq`  | Stores the packet sequence number.                    |
| `len`  | Stores the actual number of data bytes in the packet. |
| `data` | Stores the actual file contents.                      |

**Why do we use&#x20;**`uint32_t`**&#x20;and&#x20;**`uint16_t`**?**

- `uint32_t` represents an unsigned 32-bit integer.
- `uint16_t` represents an unsigned 16-bit integer.

These fixed-width integer types provide predictable field sizes.

**Why is SIZE 1024?**

The file is divided into chunks of maximum 1024 bytes. Each chunk is transferred as a separate packet.

For example, if a file contains 2500 bytes:

- Packet 1: 1024 bytes.
- Packet 2: 1024 bytes.
- Packet 3: 452 bytes.

Total = 2500 bytes.

## **5. Main Logic of the Program**

### **Step 1: Creating the UDP socket**

Both sender and receiver create their UDP sockets:

```
sock = socket(AF_INET, SOCK_DGRAM, 0);
```

This creates a UDP socket using IPv4.

The receiver then binds its socket to port 8080:

```
bind(sock, (struct sockaddr *)&server,
     sizeof(server));
```

The sender configures the receiver's address using `inet_addr()`.

### **Step 2: Setting socket options**

**Sender:**

```
struct timeval timeout;

timeout.tv_sec = 1;
timeout.tv_usec = 0;

setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
           &timeout, sizeof(timeout));
```

This sets a one-second timeout for receiving acknowledgements.

If the sender does not receive an ACK within one second, `recvfrom()` returns an error and the sender attempts retransmission.

**Receiver:**

```
int opt = 1;

setsockopt(sock, SOL_SOCKET, SO_REUSEADDR,
           &opt, sizeof(opt));
```

`SO_REUSEADDR` allows the receiver to reuse the local address under applicable socket conditions instead of unnecessarily waiting for certain address states to clear.

### **Step 3: Selecting the file type**

The sender asks the user to select a file:

```
printf("Select file type:\n");
printf("1. Text file\n");
printf("2. Audio file (MP3)\n");
printf("3. Video file (MP4)\n");
scanf("%d", &choice);
```

The selected choice determines the filename:

```
switch (choice) {
    case 1:
        filename = "text.txt";
        break;

    case 2:
        filename = "audio.mp3";
        break;

    case 3:
        filename = "video.mp4";
        break;
}
```

The sender opens the selected file:

```
fp = fopen(filename, "rb");
```

**Why&#x20;**`"rb"`**?**

- `r` means read.
- `b` means binary mode.

It is used because files can contain binary data, such as audio and video.

### **Step 4: Sending file type information**

Before sending the actual file contents, the sender sends the file type as packet 0.

```
memset(&p, 0, sizeof(p));

p.seq = 0;
p.len = 1;
p.data[0] = (char)choice;
```

Here:

- `seq = 0` identifies the file information packet.
- `len = 1` indicates that one byte of information is present.
- `data[0]` stores the selected file type.

The sender calls:

```
send_packet(sock, &server, &p);
```

The receiver checks:

```
if (p.seq == 0 && p.len == 1) {
    switch (p.data[0]) {
        case 1:
            filename = "received.txt";
            break;

        case 2:
            filename = "received.mp3";
            break;

        case 3:
            filename = "received.mp4";
            break;
    }
}
```

Based on the received choice, the receiver decides the output filename.

For example:

- Text file → `received.txt`
- Audio file → `received.mp3`
- Video file → `received.mp4`

### **Step 5: Opening the output file**

The receiver creates the destination file:

```
fp = fopen(filename, "wb");
```

**Why&#x20;**`"wb"`**?**

- `w` means write.
- `b` means binary mode.

It creates a new file or overwrites an existing file with the same name.

### **Step 6: Sending ACK for file type**

After receiving the file information packet, the receiver sends ACK 0:

```
ack = 0;

sendto(sock, &ack, sizeof(ack), 0,
       (struct sockaddr *)&client, client_len);
```

This tells the sender that the file type information has been received.

The sender waits for this acknowledgement before transmitting the actual file data.

### **Step 7: Reading the file in chunks**

The sender reads the file in chunks of 1024 bytes:

```
while ((n = fread(buf, 1, SIZE, fp)) > 0)
```

Here:

- `buf` stores the file contents temporarily.
- `1` represents the size of each element in bytes.
- `SIZE` is the maximum number of bytes to read.
- `n` stores the actual number of bytes read.

Each chunk is placed into a packet:

```
memset(&p, 0, sizeof(p));

p.seq = seq;
p.len = (uint16_t)n;

memcpy(p.data, buf, n);
```

Explanation:

- `seq` stores the packet number.
- `len` stores the actual data length.
- `memcpy()` copies the file data into the packet.
- `memset()` clears the packet structure before reuse.

### **Step 8: Sending packets with ACK and retransmission**

The sender uses a separate function:

```
int send_packet(int sock, struct sockaddr_in *server,
                struct packet *p)
```

This function sends a packet and waits for its acknowledgement.

It uses:

```
#define RETRIES 5
```

This means the sender makes a maximum of five transmission attempts for a packet.

The sending operation:

```
sendto(sock, p, sizeof(*p), 0,
       (struct sockaddr *)server,
       sizeof(*server));
```

The sender then waits for an ACK:

```
n = recvfrom(sock, &ack, sizeof(ack), 0,
             NULL, NULL);
```

If the ACK matches the packet sequence number:

```
if (n == sizeof(ack) && ack == p->seq)
    return 1;
```

The function returns 1, indicating successful acknowledgement.

If no ACK arrives within one second, the sender retries:

```
printf("No acknowledgement. Retrying...\n");
```

After five unsuccessful attempts, it displays:

```
Transmission failed after retries.
```

### **Step 9: Receiving and checking packets**

The receiver continuously receives packets:

```
n = recvfrom(sock, &p, sizeof(p), 0,
             (struct sockaddr *)&sender, &client_len);
```

It checks whether the packet came from the original sender:

```
if (sender.sin_addr.s_addr != client.sin_addr.s_addr ||
    sender.sin_port != client.sin_port)
    continue;
```

This ensures that packets from a different source address or port are ignored.

It also checks:

```
if (p.len > SIZE)
    continue;
```

This prevents processing a packet whose declared data length exceeds the available data buffer.

### **Step 10: Checking sequence numbers**

The receiver maintains:

```
uint32_t expected = 0;
```

After accepting the file information packet, it sets:

```
expected = 1;
```

This means the receiver expects packet 1 next.

The receiver checks:

```
if (p.seq == expected)
```

If the packet sequence number matches the expected number, it accepts the packet.

It writes the data into the output file:

```
fwrite(p.data, 1, p.len, fp);
```

After successfully writing the packet:

```
expected++;
```

The receiver moves to the next expected sequence number.

**What if a packet is missing?**

```
else if (p.seq > expected) {
    continue;
}
```

If a higher sequence number arrives before the expected packet, the receiver does not acknowledge it.

This makes the sender retransmit the missing packet after timeout.

**What if a duplicate packet arrives?**

A duplicate packet has a sequence number lower than `expected`.

The receiver does not write it again, but sends its ACK again:

```
ack = p.seq;

sendto(sock, &ack, sizeof(ack), 0,
       (struct sockaddr *)&client, sizeof(client));
```

This prevents duplicate data from being written into the output file.

### **Step 11: Sending acknowledgements**

After successfully receiving and writing a packet, the receiver sends its sequence number as the ACK.

For example:

- Packet 1 → ACK 1
- Packet 2 → ACK 2
- Packet 3 → ACK 3

The sender checks whether the ACK matches the packet being transmitted.

This ensures that the sender moves to the next packet only after receiving the correct acknowledgement.

### **Step 12: Sending the END packet**

After the entire file has been read, the sender sends a special END packet:

```
memset(&p, 0, sizeof(p));

p.seq = seq;
p.len = 0;
```

Here:

- `seq` contains the next expected sequence number.
- `len = 0` indicates that there is no file data left.

The receiver checks:

```
if (p.len == 0) {
    ack = p.seq;

    sendto(sock, &ack, sizeof(ack), 0,
           (struct sockaddr *)&client, sizeof(client));

    break;
}
```

The receiver acknowledges the END packet and exits the main receiving loop.

This indicates that the complete file has been received.

### **Step 13: Handling lost final ACK**

The receiver sets a six-second timeout:

```
struct timeval timeout;

timeout.tv_sec = 6;
timeout.tv_usec = 0;

setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
           &timeout, sizeof(timeout));
```

Why is this needed?

Suppose the receiver sends the final ACK, but that ACK gets lost.

The sender will retransmit the END packet because it did not receive the ACK.

The receiver remains available for a short period and checks for the retransmitted END packet.

If it receives the same END packet, it sends the final ACK again.

This helps the sender complete the transmission even if the first final ACK was lost.

### **Step 14: Closing the file and socket**

After successful transmission:

Sender:

```
fclose(fp);
close(sock);
```

Receiver:

```
fclose(fp);
close(sock);
```

- `fclose()` closes the file.
- `close()` releases the socket.

## **6. Overall Program Flow (Text Format)**

1. Start the receiver and sender programs.
2. The receiver creates a UDP socket and binds it to port 8080.
3. The sender creates its UDP socket and sets a one-second ACK timeout.
4. The sender asks the user to select a file type: Text, Audio or Video.
5. The sender opens the selected file in binary read mode (`rb`).
6. The sender sends packet 0 containing the selected file type.
7. The receiver receives packet 0 and identifies the file type.
8. The receiver creates the corresponding output file in binary write mode (`wb`).
9. The receiver sends ACK 0 to confirm that the file information was received.
10. The sender starts reading the file in chunks of 1024 bytes.
11. Each chunk is placed inside a packet with a sequence number and data length.
12. The sender transmits the packet using `sendto()`.
13. The receiver receives the packet using `recvfrom()` and checks its sequence number.
14. If the packet is expected, the receiver writes its contents into the output file and increments the expected sequence number.
15. The receiver sends an ACK containing the received packet's sequence number.
16. The sender receives the ACK and checks whether it matches the transmitted packet.
17. If the correct ACK arrives, the sender reads and sends the next chunk.
18. If the ACK does not arrive within one second, the sender retransmits the packet, up to five attempts.
19. If a duplicate packet arrives, the receiver does not write it again but sends its ACK again.
20. After reading the complete file, the sender sends a special END packet with `len = 0`.
21. The receiver acknowledges the END packet and exits its main receiving loop.
22. The receiver briefly waits for a possible retransmitted END packet in case the final ACK was lost.
23. Both programs close their files and sockets.
24. The receiver displays the successful file reception message.

## **7. Sample Input and Output**

**Sender Terminal**

```
Select file type:
1. Text file
2. Audio file (MP3)
3. Video file (MP4)

Enter choice: 1

Sending text.txt...
File sent successfully
```

**Receiver Terminal**

```
Receiver waiting for sender...

Sender connected
Receiving file: received.txt

File received successfully: received.txt
```

The output above shows a successful transfer without packet loss. If an ACK is delayed or lost, the sender may display retransmission messages.

## **8. How to Compile and Run in Ubuntu/Linux**

Save the two programs separately:

- `sender.c`
- `receiver.c`

**Step 1: Compile both programs**

```
gcc sender.c -o sender
gcc receiver.c -o receiver
```

**Step 2: Keep the input files in the sender directory**

For example:

```
text.txt
audio.mp3
video.mp4
```

**Step 3: Run the receiver first**

Terminal 1:

```
./receiver
```

The receiver starts listening on port 8080.

**Step 4: Run the sender**

Terminal 2:

```
./sender
```

Select the file type.

**Step 5: Check the received file**

The receiver creates one of these files:

```
received.txt
received.mp3
received.mp4
```

You can compare the original and received files using:

```
cmp text.txt received.txt
```

If there is no output, both files are identical.

## **9. Important Viva Questions**

**Q1. What is the purpose of this program?**

To transfer text, audio and video files between two computers or processes using UDP sockets.

**Q2. Why are we using UDP instead of TCP?**

UDP is connectionless and lightweight. This program demonstrates how reliability can be implemented at the application level using ACKs and retransmissions.

**Q3. Why do we divide the file into packets?**

To transfer large files in smaller chunks instead of sending the entire file as one datagram.

**Q4. Why is the packet size 1024?**

It defines the maximum number of file data bytes stored in one packet.

**Q5. What is a sequence number?**

It uniquely identifies the position of a packet in the file transfer.

**Q6. What is the purpose of ACK?**

ACK confirms that a particular packet has been successfully received.

**Q7. Why do we use RETRIES = 5?**

It limits the number of transmission attempts if the acknowledgement is not received.

**Q8. What is the purpose of SO_RCVTIMEO?**

It sets the maximum waiting time for receiving data. Here, the sender waits for one second for an ACK before retrying.

**Q9. Why do we use&#x20;**`fread()`**?**

To read file contents in chunks from the input file.

**Q10. Why do we use&#x20;**`fwrite()`**?**

To write received packet data into the output file.

**Q11. Difference between fread() and fwrite()?**

- `fread()` reads data from a file.
- `fwrite()` writes data into a file.

**Q12. Why do we use memcpy()?**

To copy the file data from a temporary buffer into the packet's data field.

**Q13. Why do we use memset()?**

To initialize or clear the packet structure before using it again.

**Q14. Why do we use&#x20;**`"rb"`**&#x20;and&#x20;**`"wb"`**?**

- `"rb"` opens a file for binary reading.
- `"wb"` opens a file for binary writing.

These modes work for both text and binary files.

**Q15. What is the purpose of the END packet?**

It indicates that all file data has been transmitted. It is identified by `len = 0`.

**Q16. What happens if a packet is lost?**

The receiver does not acknowledge a packet with a sequence number greater than the expected sequence number. The sender eventually times out and retransmits the missing packet.

**Q17. What happens if a duplicate packet arrives?**

The receiver does not write the data again. It sends the ACK again.

**Q18. Why is the receiver checking the sender's IP address and port?**

To accept packets only from the original sender and ignore packets from other sources.

**Q19. What is SO_REUSEADDR?**

It is a socket option that allows an address to be reused under applicable socket conditions.

**Q20. Why does the receiver wait for six seconds after receiving the END packet?**

To handle the possibility that the final ACK was lost and the sender retransmits the END packet.

**Q21. Can UDP transfer audio and video files?**

Yes. UDP can transfer any type of data, including text, audio, images and video. The application must handle packet ordering and reliability if required.

**Q22. What is the difference between&#x20;**`send()`**&#x20;and&#x20;**`sendto()`**?**

- `send()` is generally used with a connected socket.
- `sendto()` allows specifying the destination address for each datagram.

**Q23. What is the difference between&#x20;**`recv()`**&#x20;and&#x20;**`recvfrom()`**?**

- `recv()` receives data from a socket.
- `recvfrom()` receives data and can also provide the sender's address.

**Q24. Why do we use&#x20;**`uint32_t`**&#x20;and&#x20;**`uint16_t`**?**

They provide fixed-width unsigned integer types for sequence numbers and data lengths.

## **10. Important Code Observations / Limitations**

1. **UDP is connectionless:** There is no TCP-style connection establishment or handshake.
2. **Reliability is implemented manually:** ACKs, timeouts and retransmissions are handled by the application.
3. **Maximum five attempts:** A packet transfer fails if its ACK is not received after five attempts.
4. **One-second timeout:** The sender waits for one second before attempting retransmission.
5. **Duplicate handling:** The receiver avoids writing the same packet data more than once.
6. **Sequence number checking:** The receiver accepts packets in the expected order.
7. **Binary file handling:** The program supports text, audio and video files using `rb` and `wb`.
8. **END packet:** A packet with zero data length indicates completion of file transfer.
9. **Fixed packet structure:** Every datagram sends the entire `struct packet`, including unused bytes in the data array. Therefore, even a small file chunk uses a full-size packet structure.
10. **Simplified implementation:** The program demonstrates reliable file transfer concepts, but does not implement a complete production-grade file transfer protocol. For example, it does not include file-size limits, integrity checks, authentication or comprehensive recovery from receiver failures.

## **11. Conclusion**

The program implements file transfer using UDP socket programming in C. The sender reads text, audio or video files and divides them into smaller packets. Each packet contains a sequence number and data length. The receiver checks the sequence number, writes the received data into a file and sends an acknowledgement.

If an acknowledgement is not received, the sender retransmits the packet. An END packet indicates the completion of file transfer.

Thus, the program demonstrates UDP communication, file handling, sequence numbers, acknowledgements, timeout and retransmission.

## **Important points to remember for practical viva**

| Concept        | One-line explanation                              |
| -------------- | ------------------------------------------------- |
| `SOCK_DGRAM`   | Creates a UDP socket.                             |
| Port 8080      | Port used by the receiver.                        |
| `SIZE 1024`    | Maximum file data bytes per packet.               |
| `seq`          | Packet sequence number.                           |
| `len`          | Actual data length in the packet.                 |
| `data`         | Stores file contents.                             |
| `fread()`      | Reads file data.                                  |
| `fwrite()`     | Writes received data.                             |
| `memcpy()`     | Copies data into the packet.                      |
| `ACK`          | Confirms packet reception.                        |
| `SO_RCVTIMEO`  | Sets receive timeout.                             |
| `RETRIES 5`    | Maximum five transmission attempts.               |
| `len = 0`      | Indicates END packet.                             |
| `SO_REUSEADDR` | Allows address reuse under applicable conditions. |

**Best answer if ma'am asks: "How does your file transfer work?"**

"The sender first sends the file type information. Then it reads the selected file in chunks of 1024 bytes and sends each chunk with a sequence number. The receiver checks the sequence number, writes the data into a file and sends an ACK. If the sender does not receive the ACK within one second, it retransmits the packet. After all data is sent, the sender sends an END packet to indicate that file transfer is complete."