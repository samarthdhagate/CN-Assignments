# **README – Stop and Wait ARQ Protocol using UDP Socket Programming**

## **1. Aim**

To implement the **Stop and Wait ARQ (Automatic Repeat reQuest) protocol** using UDP socket programming in C.

The program demonstrates:

- Sending packets one at a time.
- Waiting for an acknowledgement (ACK) after each packet.
- Simulating packet loss.
- Detecting timeout when an ACK is not received.
- Retransmitting the lost packet.
- Successfully receiving all packets.

## **2. Basic Concept**

**Stop and Wait ARQ** is a flow and error control protocol in which the sender transmits only one packet at a time and waits for its acknowledgement before sending the next packet.

There are two programs:

1. **Sender:** Sends packets, waits for ACKs and retransmits packets when a timeout occurs.
2. **Receiver:** Receives packets, simulates packet loss and sends ACKs for successfully received packets.

UDP is used for communication between the sender and receiver.

## **3. How UDP Socket Communication Works**

UDP (User Datagram Protocol) is a connectionless transport protocol.

Unlike TCP:

- UDP does not establish a connection using a three-way handshake.
- It does not guarantee packet delivery.
- It does not automatically retransmit lost packets.
- It does not guarantee packet ordering.
- It is faster and has less overhead.

In this program, we implement reliability ourselves using Stop and Wait ARQ.

### **Socket functions used**

| Function       | Purpose                                                |
| -------------- | ------------------------------------------------------ |
| `socket()`     | Creates a UDP socket.                                  |
| `bind()`       | Assigns an IP address and port to the receiver socket. |
| `sendto()`     | Sends data to another socket.                          |
| `recvfrom()`   | Receives data from another socket.                     |
| `setsockopt()` | Sets socket options, such as receive timeout.          |
| `htons()`      | Converts port number into network byte order.          |
| `inet_addr()`  | Converts an IPv4 address into network format.          |
| `memset()`     | Initializes a structure with zero values.              |
| `close()`      | Closes the socket.                                     |

### **How sender and receiver communicate**

**SENDER**

Client – sends packets and receives ACKs

`127.0.0.1 : Dynamic Port`

**UDP communication**

sendto() ↕ recvfrom()

**RECEIVER**

Server – waits for packets and sends ACKs

`127.0.0.1 : 9000`

**Important socket concepts:**

- `AF_INET`: Specifies IPv4 communication.
- `SOCK_DGRAM`: Specifies UDP communication.
- `0`: Selects the default protocol for the socket type, which is UDP here.
- `127.0.0.1`: Loopback IP address, used for communication within the same computer.
- `9000`: Port number on which the receiver listens.
- `INADDR_ANY`: Allows the receiver to accept datagrams addressed to any of its local network interfaces.

**Why does the receiver use&#x20;**`bind()`**?**

The receiver uses `bind()` to reserve port 9000 so that the operating system knows where to deliver incoming UDP packets.

The sender does not explicitly use `bind()`. The operating system automatically assigns it an available local port when it sends its first datagram.

**How does the sender know where to send data?**

The sender configures the receiver's address:

```
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");
```

This tells the sender to send UDP datagrams to port 9000 on the same computer.

## **4. Main Logic of the Program**

### **Step 1: Taking input from the user**

The sender asks for four inputs:

```
printf("Enter number of packets to transmit: ");
scanf("%d", &size);

printf("Enter Transmission Time: ");
scanf("%d", &tt);

printf("Enter Propagation Time: ");
scanf("%d", &tp);

printf("Enter loss factor (every Nth packet is lost once): ");
scanf("%d", &loss);
```

| Input  | Meaning                                |
| ------ | -------------------------------------- |
| `size` | Total number of packets to transmit.   |
| `tt`   | Transmission time of one packet.       |
| `tp`   | Propagation time for one-way travel.   |
| `loss` | Every Nth packet will be dropped once. |

For example, if the loss factor is 3, packets 3, 6, 9, etc. will be dropped once.

The receiver gets these values from the sender through UDP using `sendto()`.

### **Step 2: Calculating RTT and timers**

The sender calculates the Round Trip Time (RTT):

\\[ RTT = 2 \times TT + 2 \times TP \\]

Where:

- TT = Transmission Time.
- TP = Propagation Time.

Three timer values are calculated:

| Timer | Formula | Meaning                               |
| ----- | ------- | ------------------------------------- |
| T0    | 1 × RTT | Expected ACK arrival time             |
| T1    | 3 × RTT | Timeout threshold                     |
| T2    | 4 × RTT | ACK waiting time after retransmission |

Code:

```
int rtt = 2 * tt + 2 * tp;

int t0 = 1 * rtt;
int t1 = 3 * rtt;
int t2 = 4 * rtt;
```

**Example:**

Suppose:

- TT = 2
- TP = 3

Then:

\\[ RTT = 2(2)+2(3)=10 \\]

Therefore:

- T0 = 10
- T1 = 30
- T2 = 40

### **Step 3: Setting socket timeout**

```
struct timeval tv;

tv.tv_sec = t1;
tv.tv_usec = 0;

setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
           &tv, sizeof(tv));
```

Explanation:

- `struct timeval`: Stores the timeout duration.
- `tv_sec`: Timeout in seconds.
- `tv_usec`: Additional timeout in microseconds.
- `SOL_SOCKET`: Specifies the socket-level option.
- `SO_RCVTIMEO`: Sets the maximum waiting time for receiving data.
- `&tv`: Address of the timeout structure.
- `sizeof(tv)`: Size of the structure.

Here, the receiver timeout is set to T1.

If an ACK does not arrive within this time, `recvfrom()` returns an error and the sender handles the timeout.

**Important:** The actual socket timeout is T1, not T0. T0 is printed as the expected ACK time in this implementation.

### **Step 4: Creating the UDP socket**

Sender:

```
sock = socket(AF_INET, SOCK_DGRAM, 0);
```

Receiver:

```
sock = socket(AF_INET, SOCK_DGRAM, 0);
```

Both programs create UDP sockets using `socket()`.

The receiver then binds itself to port 9000:

```
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = INADDR_ANY;

bind(sock, (struct sockaddr *)&receiver, sizeof(receiver));
```

Now the receiver is ready to receive datagrams.

### **Step 5: Sending setup information**

Before transmitting packets, the sender sends the configuration information:

```
sendto(sock, &size, sizeof(size), 0,
       (struct sockaddr *)&receiver, sizeof(receiver));

sendto(sock, &tt, sizeof(tt), 0,
       (struct sockaddr *)&receiver, sizeof(receiver));

sendto(sock, &tp, sizeof(tp), 0,
       (struct sockaddr *)&receiver, sizeof(receiver));

sendto(sock, &loss, sizeof(loss), 0,
       (struct sockaddr *)&receiver, sizeof(receiver));
```

The receiver collects these values using `recvfrom()`:

```
recvfrom(sock, &size, sizeof(size), 0,
         (struct sockaddr *)&sender, &len);
```

The same process is repeated for TT, TP and loss.

This allows the receiver to know how many packets to expect and which packets should be dropped.

### **Step 6: Sending packets one by one**

The sender uses:

```
int frame = 1;

while (frame <= size)
```

This loop ensures that packets are transmitted one at a time.

The sender transmits the current packet:

```
printf("Packet %d sent\n", frame);

sendto(sock, &frame, sizeof(frame), 0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));
```

Here, `frame` represents the packet number.

After sending the packet, the sender waits for its ACK.

### **Step 7: Receiving ACK at T0**

```
if (recvfrom(sock, &ack, sizeof(ack), 0,
             (struct sockaddr *)&from, &len) >= 0)
```

If the ACK is received:

```
if (ack == frame)
{
    printf("ACK %d received at T0 = %d\n", ack, t0);

    total_time += t0;
    frame++;
}
```

The sender:

1. Checks whether the ACK matches the current packet.
2. Marks the packet as successfully transmitted.
3. Adds T0 to the total time.
4. Moves to the next packet.

This is the normal successful transmission case.

### **Step 8: Simulating packet loss at receiver**

The receiver uses:

```
int expected = 1;
int lastDropped = 0;
```

- `expected` stores the next packet number expected.
- `lastDropped` stores the packet that was already dropped once.

The packet loss condition is:

```
if (frame % loss == 0 && frame != lastDropped)
{
    lastDropped = frame;

    printf("Packet %d LOST on channel\n", frame);
    printf("No ACK sent for packet %d\n", frame);

    continue;
}
```

**Example:** If loss = 3:

- Packet 1: Received.
- Packet 2: Received.
- Packet 3: Dropped.
- Packet 3 retransmission: Received.

The receiver deliberately does not send an ACK when a packet is dropped.

This makes the sender wait until its timeout occurs.

### **Step 9: Sending ACK from receiver**

If the packet is received correctly:

```
if (frame == expected)
{
    printf("Packet %d received successfully\n", frame);
    expected++;
}
```

The receiver increases `expected` because the correct packet has arrived.

Then it sends the acknowledgement:

```
sendto(sock, &frame, sizeof(frame), 0,
       (struct sockaddr *)&sender, len);

printf("ACK %d sent\n", frame);
```

The receiver sends the packet number itself as the ACK.

For example, if packet 2 arrives correctly, the receiver sends ACK 2.

### **Step 10: Handling timeout and retransmission**

If the sender does not receive an ACK:

```
else
{
    printf("T0 expired - ACK not received");

    printf("TIMEOUT for packet %d\n", frame);
```

It retransmits the same packet:

```
sendto(sock, &frame, sizeof(frame), 0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));
```

After retransmission, it waits for the ACK again:

```
if (recvfrom(sock, &ack, sizeof(ack), 0,
             (struct sockaddr *)&from, &len) >= 0)
{
    if (ack == frame)
    {
        printf("ACK %d received at T2 = %d\n", ack, t2);

        total_time += t2;
        frame++;
    }
}
```

If the ACK matches, the packet is successfully recovered and the sender moves to the next packet.

**Why is retransmission required?**

UDP does not automatically recover lost packets. Therefore, Stop and Wait ARQ handles reliability by retransmitting packets when ACKs are not received.


## **6. Sample Input and Output**

**Sample input (Sender):**

```
Enter number of packets to transmit: 5
Enter Transmission Time: 2
Enter Propagation Time: 3
Enter loss factor (every Nth packet is lost once): 3
```

Calculated values:

```
RTT = 2(2) + 2(3)
RTT = 10

T0 = 10
T1 = 30
T2 = 40
```

**Expected sender output:**

```
Packet 1
Packet 1 sent
T0 = 1 RTT -> 10
ACK 1 received at T0 = 10
Packet 1 completed successfully
Total time = 10

Packet 2
Packet 2 sent
T0 = 1 RTT -> 10
ACK 2 received at T0 = 10
Packet 2 completed successfully
Total time = 20

Packet 3
Packet 3 sent
T0 = 1 RTT -> 10
T0 expired - ACK not received
T1 = 3 RTT -> 30
TIMEOUT for packet 3
Retransmitting packet 3
T2 = 4 RTT -> 40
ACK 3 received at T2 = 40
Packet 3 recovered successfully
Total time = 60

Packet 4
Packet 4 sent
ACK 4 received at T0 = 10
Packet 4 completed successfully
Total time = 70

Packet 5
Packet 5 sent
ACK 5 received at T0 = 10
Packet 5 completed successfully
Total time = 80

========================================
All 5 packets transmitted successfully.
Total time required: 80
========================================
```

**Expected receiver output (important portion):**

```
========== STOP AND WAIT RECEIVER ==========

Expecting 5 packets
Transmission Time = 2
Propagation Time  = 3
Loss factor       = 3

Packet 1 received successfully
ACK 1 sent

Packet 2 received successfully
ACK 2 sent

Packet 3 LOST on channel
No ACK sent for packet 3

Packet 3 received successfully
ACK 3 sent

Packet 4 received successfully
ACK 4 sent

Packet 5 received successfully
ACK 5 sent

All 5 packets received successfully.
```

*Note: These are the intended logical outputs. Actual terminal timing and the order of messages may vary because UDP is asynchronous.*

## **7. How to Compile and Run in Ubuntu/Linux**

Save the two programs separately:

- `sender.c`
- `receiver.c`

**Step 1: Compile both programs**

```
gcc sender.c -o sender
gcc receiver.c -o receiver
```

**Step 2: Run the receiver first**

Terminal 1:

```
./receiver
```

The receiver starts listening on port 9000.

**Step 3: Run the sender**

Open another terminal.

Terminal 2:

```
./sender
```

