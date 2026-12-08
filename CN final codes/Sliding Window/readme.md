# Sliding Window Protocol Simulation using UDP in C

## 1. Aim

To implement Sliding Window Protocol using UDP socket programming in C.

The program reads Transmission Time (Tt) and Propagation Time (Tp), calculates the maximum number of packets and sender window size, and simulates packet transmission and acknowledgement using the sender and receiver.

It displays:
- Timer
- Cycle number
- Transmitted packets
- Acknowledged packets
- Outstanding packets
- Current sender window
- Total time required

## 2. Basic Concepts

**1. Transmission Time (Tt):**

The time required to transmit one packet from sender to receiver.

**2. Propagation Time (Tp):**

The time required for a packet to travel from sender to receiver.

**3. Acknowledgement (ACK):**

A confirmation sent by the receiver to indicate that a packet has been received successfully.

**4. Outstanding Packets:**

Packets that have been transmitted but have not yet been acknowledged.

**5. Sliding Window:**

It allows the sender to transmit multiple packets before receiving acknowledgements, depending on the sender window size.

**6. Timer:**

It represents the simulated time used to track packet transmission and acknowledgement.

## 3. Main Logic of the Sender Program

### Step 1: Read Transmission Time and Propagation Time

**Code:**

```c
printf("Enter Transmission Time: ");
scanf("%d",&tt);

printf("Enter Propagation Time: ");
scanf("%d",&tp);
```

**Explanation:**

- `tt` stores the transmission time.
- `tp` stores the propagation time.
- Both values are entered by the user.

### Step 2: Calculate Maximum Packets and Window Size

**Code:**

```c
int a = tp / tt;

int max_packets = 1 + 2 * a;

int no_of_sequence_bits =
    (int)floor(log2(max_packets));

int window_size =
    min((int)pow(2,no_of_sequence_bits), max_packets);
```

**Explanation:**

This calculates the maximum number of packets, sequence number bits and sender window size.

Formulas:

```text
a = Tp / Tt

Maximum Packets = 1 + 2a

Sequence Bits = floor(log2(Maximum Packets))

Window Size = min(2^Sequence Bits, Maximum Packets)
```

**Example:**

```text
Tt = 1
Tp = 5

a = 5 / 1
  = 5

Maximum Packets = 1 + 2(5)
                = 11

Sequence Bits = floor(log2(11))
              = 3

Window Size = min(2^3, 11)
            = 8
```

### Step 3: Create UDP Socket and Send Initial Information

**Code:**

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

sock = socket(AF_INET,SOCK_DGRAM,0);
```

**Explanation:**

- `socket()` creates a UDP socket.
- `AF_INET` specifies IPv4.
- `SOCK_DGRAM` specifies UDP communication.
- Port number 9000 is used for communication.
- `127.0.0.1` represents localhost.

The sender sends the initial information to the receiver:

```c
sendto(sock,&max_packets,sizeof(max_packets),0,
       (struct sockaddr *)&receiver,sizeof(receiver));

sendto(sock,&tt,sizeof(tt),0,
       (struct sockaddr *)&receiver,sizeof(receiver));

sendto(sock,&tp,sizeof(tp),0,
       (struct sockaddr *)&receiver,sizeof(receiver));
```

The receiver gets the maximum packets, transmission time and propagation time.

### Step 4: Initialize Queue and Variables

**Code:**

```c
queue *window = createQueue();

int *ack_time =
    (int *)malloc(sizeof(int) * max_packets);

int next_seq = 0;
int transmitted = 0;
int acknowledged = 0;
int outstanding = max_packets;
int cycle = 1;

int c1count = 0;
int c2count = 0;
```

**Explanation:**

- `window` maintains the packets currently inside the sender window.
- `ack_time` stores the expected ACK arrival time of each packet.
- `next_seq` stores the next packet number.
- `transmitted` counts packets currently transmitted and not yet acknowledged.
- `acknowledged` counts successfully acknowledged packets.
- `outstanding` stores the packets that are yet to be transmitted.
- `cycle` identifies the transmission cycle.
- `c1count` and `c2count` maintain relative sequence positions for the two cycles.

### Step 5: Transmit Packets Using the Window

**Code:**

```c
while(transmitted < window_size && outstanding > 0)
{
    int finish;
    int relseq;

    if(acknowledged == 0)
    {
        sleep(tt);
        total_time += tt;

        finish = total_time;
        cycle = 1;
        relseq = c1count++;
    }
    else
    {
        sleep(tt);

        finish = total_time;
        cycle = 2;
        relseq = c2count++;
    }

    ack_time[next_seq] = finish + 2*tp;

    sendto(sock,&next_seq,sizeof(next_seq),0,
           (struct sockaddr *)&receiver,sizeof(receiver));

    Enqueue(window,next_seq,cycle,relseq);

    transmitted++;
    outstanding--;

    next_seq++;
}
```

**Explanation:**

- The sender checks whether the current window has space.
- If space is available, it transmits another packet.
- `sleep(tt)` represents packet transmission time.
- The packet is sent using `sendto()`.
- `Enqueue()` inserts the transmitted packet into the sender window.
- `transmitted` increases by 1.
- `outstanding` decreases by 1.

The expected ACK time is calculated using:

```text
ACK Time = Finish Time + 2 × Tp
```

The sender displays the current timer, cycle, transmitted packets, acknowledged packets and outstanding packets.

### Step 6: Wait for ACK and Slide the Window

**Code:**

```c
int head_seq = window->front->data;

int t_ack = ack_time[head_seq];

if(t_ack > total_time)
{
    sleep(t_ack - total_time);
    total_time = t_ack;
}

int ack;

recvfrom(sock,&ack,sizeof(ack),0,
         (struct sockaddr *)&receiver,&rlen);

Dequeue(window);

transmitted--;
acknowledged++;
```

**Explanation:**

- The sender checks the ACK time of the first packet in the queue.
- If the ACK has not arrived yet, it waits.
- `recvfrom()` receives the acknowledgement from the receiver.
- `Dequeue()` removes the acknowledged packet from the sender window.
- `transmitted` decreases by 1.
- `acknowledged` increases by 1.

After receiving an ACK, the sender window moves forward and makes space for another packet.

### Step 7: Display Final Result

**Code:**

```c
printf("\nAll packets transmitted successfully.\n");

printf("Total time required: %d\n",total_time);
```

**Explanation:**

When all packets are acknowledged, the sender displays the successful transmission message and total time required.

---

## 4. Main Logic of the Receiver Program

### Step 1: Create and Bind UDP Socket

**Code:**

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = INADDR_ANY;

sock = socket(AF_INET,SOCK_DGRAM,0);

bind(sock,(struct sockaddr *)&receiver,
     sizeof(receiver));
```

**Explanation:**

- Creates a UDP socket.
- Uses port 9000.
- `INADDR_ANY` allows the receiver to accept packets on its available network interfaces.
- `bind()` attaches the socket to port 9000.

### Step 2: Receive Initial Information

**Code:**

```c
recvfrom(sock,&max_packets,sizeof(max_packets),0,
         (struct sockaddr *)&transmitter,&len);

recvfrom(sock,&tt,sizeof(tt),0,
         (struct sockaddr *)&transmitter,&len);

recvfrom(sock,&tp,sizeof(tp),0,
         (struct sockaddr *)&transmitter,&len);
```

**Explanation:**

The receiver gets:
- Maximum number of packets.
- Transmission time.
- Propagation time.

It then initializes the expected packet number:

```c
int expected = 0;
```

Initially, the receiver expects packet number 0.

### Step 3: Receive Packets and Send ACK

**Code:**

```c
while(expected < max_packets)
{
    recvfrom(sock,&packet,sizeof(packet),0,
             (struct sockaddr *)&transmitter,&len);

    if(packet == expected)
    {
        printf("Packet %d received\n",packet);

        sendto(sock,&packet,sizeof(packet),0,
               (struct sockaddr *)&transmitter,len);

        printf("ACK %d sent\n\n",packet);

        expected++;
    }
    else
    {
        printf("Packet %d rejected (Expected %d)\n\n",
               packet,expected);
    }
}
```

**Explanation:**

- The receiver waits for incoming packets.
- It compares the received packet number with the expected packet number.
- If both are equal, the packet is accepted.
- An ACK is sent back to the sender.
- The expected packet number increases by 1.
- If the packet number does not match, it is rejected.

### Step 4: Display Final Message

```c
printf("All packets received successfully.\n");
```

This message is displayed after all packets have been received.

---

## 5. Important Queue Functions

The sender uses a linked-list queue to maintain its current window.

**Structure of a Node:**

```c
typedef struct Node
{
    int data;
    int cycle;
    int relseq;
    struct Node *next;
} node;
```

- `data`: Packet number.
- `cycle`: Transmission cycle.
- `relseq`: Relative sequence position.
- `next`: Pointer to the next node.

**Enqueue Function:**

```c
void Enqueue(queue *q,int data,int cycle,int relseq)
{
    node *newnode = createNode(data,cycle,relseq);

    if(isEmpty(q))
    {
        q->front = newnode;
        q->rear = newnode;
    }
    else
    {
        q->rear->next = newnode;
        q->rear = newnode;
    }
}
```

Adds a newly transmitted packet to the rear of the queue.

**Dequeue Function:**

```c
int Dequeue(queue *q)
{
    if(isEmpty(q))
        return -1;

    node *temp = q->front;

    q->front = q->front->next;

    if(q->front == NULL)
        q->rear = NULL;

    int data = temp->data;

    free(temp);

    return data;
}
```

Removes the acknowledged packet from the front of the queue.

**Print Queue Function:**

```c
void printQueue(queue *q)
{
    node *temp = q->front;

    printf("Window: ");

    while(temp != NULL)
    {
        printf("%d(C%d:%d) ",
               temp->data,temp->cycle,temp->relseq);

        temp = temp->next;
    }

    printf("\n");
}
```

Displays the current sender window, including packet number, cycle and relative sequence position.

---

## 6. Example Input and Calculations

Given:

```text
Transmission Time (Tt) = 1
Propagation Time (Tp) = 5
```

Calculations:

```text
a = Tp / Tt
  = 5 / 1
  = 5

Maximum Packets = 1 + 2a
                = 1 + 2(5)
                = 11

Sequence Bits = floor(log2(11))
              = 3

Window Size = min(2^3, 11)
            = 8
```

Final values:

| Parameter | Value |
|---|---:|
| Tt | 1 |
| Tp | 5 |
| Maximum packets | 11 |
| Sequence bits | 3 |
| Sender window size | 8 |
| Receiver window size | 1 |

## 7. Important Notes

1. Run the receiver program first and then execute the sender.
2. Both programs communicate using UDP on port 9000.
3. The sender maintains a queue of transmitted but unacknowledged packets.
4. The receiver accepts only the expected packet.
5. The sender waits for acknowledgements and slides its window.
6. This implementation is a simplified simulation and does not implement packet loss, retransmission or timeout recovery.
7. The cycle and relative sequence fields are used for displaying the sender window; they are not actual modulo-8 sequence numbers.

## 8. Conclusion

The program demonstrates the working of a Sliding Window Protocol using UDP socket programming. The sender transmits packets according to its window size, while the receiver accepts packets in order and sends acknowledgements. The sender updates its window after receiving ACKs and calculates the total simulated transmission time.