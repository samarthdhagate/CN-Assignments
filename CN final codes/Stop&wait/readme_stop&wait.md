# **README – Stop and Wait Protocol using UDP Socket Programming in C**

## **1. Aim**

To implement the Stop and Wait protocol using UDP socket programming in C, where the sender transmits one packet at a time and waits for an acknowledgement (ACK) from the receiver before transmitting the next packet.

The program demonstrates:

- Packet transmission from sender to receiver.
- Acknowledgement (ACK) transmission.
- Transmission time and propagation time.
- Sender and receiver window.
- Calculation of total communication time.
- Sequential packet transmission.

## **2. Basic Concept**

**Stop and Wait Protocol** is a flow-control protocol in which the sender sends one packet and waits for its acknowledgement before sending the next packet.

There are two programs:

1. **Sender:** Sends packets one by one and waits for an ACK after each packet.
2. **Receiver:** Receives packets, processes them and sends an ACK back to the sender.

UDP is used for communication between the two programs.

## **3. UDP Socket Communication**

UDP (User Datagram Protocol) is a connectionless transport protocol.

Unlike TCP:

- UDP does not establish a connection before sending data.
- UDP does not guarantee packet delivery.
- UDP does not automatically retransmit lost packets.
- UDP uses less overhead than TCP.

In this program, UDP is used to exchange packets and acknowledgements.

### **Socket functions used**

| Function      | Purpose                                             |
| ------------- | --------------------------------------------------- |
| `socket()`    | Creates a UDP socket.                               |
| `bind()`      | Assigns an IP address and port to the receiver.     |
| `sendto()`    | Sends data to another socket.                       |
| `recvfrom()`  | Receives data from another socket.                  |
| `htons()`     | Converts port number into network byte order.       |
| `inet_addr()` | Converts IPv4 address into network format.          |
| `sleep()`     | Pauses execution for a specified number of seconds. |
| `close()`     | Closes the socket.                                  |

### **How sender and receiver communicate**

**Sender configuration:**

```
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");
```

- `AF_INET`: Uses IPv4.
- `SOCK_DGRAM`: Specifies UDP.
- `127.0.0.1`: Loopback IP address.
- `9000`: Receiver's port number.

**Receiver configuration:**

```
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = INADDR_ANY;
```

The receiver uses `INADDR_ANY` to accept UDP datagrams addressed to any of its local network interfaces.

The receiver then uses:

```
bind(sock,
     (struct sockaddr *)&receiver,
     sizeof(receiver));
```

This assigns port 9000 to the receiver socket.

**Important:** The sender does not explicitly use `bind()`. Its local port is automatically assigned by the operating system.

## **4. Main Logic of the Program**

### **Step 1: Taking input from the sender**

The sender asks the user for three inputs:

```
printf("Enter number of packets to transmit: ");
scanf("%d",&size);

printf("Enter Transmission Time: ");
scanf("%d",&tt);

printf("Enter Propagation Time: ");
scanf("%d",&tp);
```

| Variable     | Meaning                              |
| ------------ | ------------------------------------ |
| `size`       | Total number of packets to transmit. |
| `tt`         | Transmission time of one packet.     |
| `tp`         | One-way propagation time.            |
| `total_time` | Tracks total communication time.     |

Input validation:

```
if(size<=0 || tt<=0 || tp<0)
    return 1;
```

This ensures that the number of packets and transmission time are positive, and propagation time is non-negative.

### **Step 2: Creating UDP sockets**

Both sender and receiver create UDP sockets:

```
sock = socket(AF_INET,SOCK_DGRAM,0);
```

- `AF_INET` specifies IPv4.
- `SOCK_DGRAM` specifies UDP.
- `0` selects the default protocol for UDP.

The receiver binds to port 9000, while the sender configures the receiver's IP address and port.

### **Step 3: Sending initial information**

Before transmitting packets, the sender sends the configuration values to the receiver.

```
sendto(sock,&size,sizeof(size),0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));

sendto(sock,&tt,sizeof(tt),0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));

sendto(sock,&tp,sizeof(tp),0,
       (struct sockaddr *)&receiver,
       sizeof(receiver));
```

The receiver collects these values using `recvfrom()`:

```
recvfrom(sock,&size,sizeof(size),0,
         (struct sockaddr *)&sender,&len);

recvfrom(sock,&tt,sizeof(tt),0,
         (struct sockaddr *)&sender,&len);

recvfrom(sock,&tp,sizeof(tp),0,
         (struct sockaddr *)&sender,&len);
```

Now both programs know the number of packets, transmission time and propagation time.

### **Step 4: Initializing packet and ACK variables**

Sender:

```
int buffer=1;
int ack=0;
```

- `buffer` stores the current packet number.
- `ack` stores the acknowledgement received from the receiver.

Receiver:

```
int i=0,ack=1;
```

- `i` tracks the number of packets received.
- `ack=1` represents a positive acknowledgement.

### **Step 5: Sender transmits a packet**

The sender uses a `do-while` loop:

```
do
{
    sleep(tt);

    printf("\nSender Window: [%d]\n",buffer);

    printf("[T=%d] Packet %d sent to receiver\n",
           total_time+tt,buffer);

    sendto(sock,&buffer,sizeof(buffer),0,
           (struct sockaddr *)&receiver,
           sizeof(receiver));
```

Explanation:

1. `sleep(tt)` simulates transmission time.
2. The sender displays its current window.
3. It sends the packet using `sendto()`.
4. The packet number is stored in `buffer`.

**Why is the sender window&#x20;**`[1]`**,&#x20;**`[2]`**,&#x20;**`[3]`**?**

Because Stop and Wait allows only one outstanding packet at a time. Therefore, the sender window contains only one packet.

### **Step 6: Receiver receives the packet**

The receiver uses:

```
while(i<size)
{
    sleep(tp);

    recvfrom(sock,&buffer,sizeof(buffer),0,
             (struct sockaddr *)&sender,&len);
```

Explanation:

1. `sleep(tp)` simulates propagation delay.
2. `recvfrom()` receives the packet from the sender.
3. The received packet number is stored in `buffer`.

The receiver displays:

```
printf("\nReceiver Window: [%d]\n",i+1);

printf("[T=%d] Received packet %d from transmitter\n",
       total_time+tt+tp,buffer);
```

The receiver window also contains only one packet because Stop and Wait processes packets sequentially.

### **Step 7: Receiver sends ACK**

After receiving the packet, the receiver simulates processing/transmission time:

```
sleep(tt);
```

Then it sends the acknowledgement:

```
sendto(sock,&ack,sizeof(ack),0,
       (struct sockaddr *)&sender,len);
```

It displays:

```
printf("[T=%d] ACK sent for packet %d\n",
       total_time+2*tt+tp,buffer);
```

The receiver sends `ack = 1` to indicate successful reception.

**Important:** In this implementation, ACK is a fixed value of 1, not the actual packet sequence number.

### **Step 8: Sender receives ACK**

After sending the packet, the sender waits for an acknowledgement:

```
recvfrom(sock,&ack,sizeof(ack),0,
         (struct sockaddr *)&receiver,
         &len);
```

If ACK is received:

```
if(ack==1)
{
    printf("[T=%d] ACK for Packet %d received\n",
           total_time,buffer);

    buffer++;
}
```

The sender:

1. Checks whether the ACK is 1.
2. Considers the packet successfully acknowledged.
3. Increments `buffer`.
4. Moves to the next packet.

This continues until all packets are transmitted.

### **Step 9: Calculating total time**

Both programs update total time using:

```
total_time += 2*tt + 2*tp;
```

The formula used is:

\\[ RTT = 2TT + 2TP \\]

Where:

- TT = Transmission Time.
- TP = Propagation Time.

This represents the assumed complete transmission and acknowledgement cycle.

For example, if:

- TT = 2 seconds
- TP = 3 seconds

Then:

\\[ RTT = 2(2)+2(3) \\]

\\[ RTT = 10 \text{ seconds} \\]

For 3 packets:

\\[ Total\ Time = 3 \times 10 = 30 \text{ seconds} \\]

### **Step 10: Closing the socket**

After all packets are transmitted:

```
close(sock);
```

This closes the UDP socket and releases the associated resources.

## **5. Overall Program Flow (Text Format)**

1. Start both sender and receiver programs.
2. The receiver creates a UDP socket and binds it to port 9000.
3. The sender takes three inputs: number of packets, transmission time and propagation time.
4. The sender creates a UDP socket and configures the receiver's IP address and port.
5. The sender sends the initial information (`size`, `tt`, `tp`) to the receiver.
6. The receiver receives and stores this information using `recvfrom()`.
7. The sender starts transmitting the first packet.
8. The sender simulates transmission time using `sleep(tt)`.
9. The packet is sent using `sendto()`.
10. The receiver simulates propagation delay using `sleep(tp)`.
11. The receiver receives the packet using `recvfrom()`.
12. The receiver displays the received packet and its receiver window.
13. The receiver simulates ACK transmission time using `sleep(tt)`.
14. The receiver sends ACK = 1 to the sender using `sendto()`.
15. The sender receives the ACK using `recvfrom()`.
16. If ACK = 1, the sender increments the packet number and sends the next packet.
17. The process repeats until all packets are transmitted.
18. Both programs display their total communication time.
19. Finally, both sockets are closed using `close()`.

## **6. Sample Input and Output**

**Input (Sender):**

```
Enter number of packets to transmit: 3
Enter Transmission Time: 2
Enter Propagation Time: 3
```

**Expected Sender Output:**

```
Sender Window: [1]
[T=2] Packet 1 sent to receiver
[T=10] ACK for Packet 1 received

Sender Window: [2]
[T=12] Packet 2 sent to receiver
[T=20] ACK for Packet 2 received

Sender Window: [3]
[T=22] Packet 3 sent to receiver
[T=30] ACK for Packet 3 received

Total sender time: 30 seconds
```

**Expected Receiver Output:**

```
Receiver Window: [1]
[T=5] Received packet 1 from transmitter
[T=7] ACK sent for packet 1

Receiver Window: [2]
[T=15] Received packet 2 from transmitter
[T=17] ACK sent for packet 2

Receiver Window: [3]
[T=25] Received packet 3 from transmitter
[T=27] ACK sent for packet 3

Total receiver cycle time: 30 seconds
```

*Note: The displayed timestamps are calculated logical timestamps, not actual wall-clock timestamps. Actual execution and printing can vary due to scheduling and UDP communication.*

## **7. How to Compile and Run in Ubuntu/Linux**

Save the programs separately:

- `sender.c`
- `receiver.c`

**Step 1: Compile both programs**

```
gcc sender.c -o sender
gcc receiver.c -o receiver
```

**Step 2: Run receiver first**

Terminal 1:

```
./receiver
```

The receiver starts listening on port 9000.

**Step 3: Run sender**

Terminal 2:

```
./sender
```

Enter the required values.

**Step 4: Observe the output**

- Sender displays packet transmission and ACK reception.
- Receiver displays packet reception and ACK transmission.
- Both display their total communication time.

