# 1-Bit Sliding Window Protocol Using UDP in C

## 1. Aim

To write a C program to simulate the **1-Bit Sliding Window Protocol** using UDP sockets. The program accepts Transmission Time (Tt) and Propagation Time (Tp) as input and displays the timer, transmitted packets, acknowledged packets, outstanding packets, and window status at both sender and receiver sides.

## 2. Introduction

The 1-Bit Sliding Window Protocol is also known as the **Stop-and-Wait ARQ Protocol**.

- The sender sends only one packet at a time.
- After sending a packet, the sender waits for its acknowledgement (ACK).
- Once the ACK is received, the sender sends the next packet.
- It uses a 1-bit sequence number, which means sequence numbers alternate between 0 and 1.
- If the expected ACK is not received, the sender must retransmit the packet (the current program assumes successful packet and ACK delivery).

The protocol uses a window size of 1 because only one packet can be transmitted and remain unacknowledged at a time.

## 3. Formula Used

The program uses the following formula to calculate the maximum number of packets:

**Step 1: Calculate a**

a = Tp / Tt

**Step 2: Calculate Maximum Packets**

Maximum Packets = 1 + 2 × a

**Step 3: Sequence Number Bits**

For the 1-bit protocol:

Number of Sequence Bits = 1

**Step 4: Window Size**

Window Size = 1

Where:

- Tt = Transmission Time
- Tp = Propagation Time
- a = Integer division of Propagation Time by Transmission Time.

## 4. Sender Program

The sender is responsible for calculating the number of packets, sending packets to the receiver, waiting for acknowledgements, and maintaining the sliding window.

### A. Header Files

```c
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<math.h>
```

**Explanation:**

- `stdio.h` – Used for input and output operations such as printf() and scanf().
- `stdlib.h` – Used for memory allocation and functions such as malloc() and free().
- `unistd.h` – Used for the sleep() and close() functions.
- `sys/socket.h` – Provides socket-related functions such as socket() and sendto().
- `netinet/in.h` – Provides structures for internet addresses.
- `arpa/inet.h` – Used for converting IP addresses.
- `math.h` – Used for mathematical functions, although the original sequence-number calculation has been replaced with a fixed value of 1 bit.

### B. Minimum Function

```c
int min(int x,int y)
{
    return (x<y ? x : y);
}
```

This function returns the smaller of the two given numbers.

It was present in the original program to calculate the window size. Since the 1-bit protocol always uses a window size of 1, this function is no longer required for the calculation.

### C. Queue Structure

```c
typedef struct Node
{
    int data;
    int cycle;
    int relseq;
    struct Node *next;
} node;

typedef struct Queue
{
    node *front;
    node *rear;
} queue;
```

**Explanation:**

The queue is used to maintain the packets currently present in the sender's window.

Node contains:

- `data` – Stores the packet's sequence number.
- `cycle` – Stores the cycle number.
- `relseq` – Stores the relative sequence number within that cycle.
- `next` – Points to the next node.

Queue contains:

- `front` – Points to the first packet.
- `rear` – Points to the last packet.

Since the window size is 1, the queue contains at most one packet at a time.

### D. isEmpty() Function

```c
int isEmpty(queue *q)
{
    return q->rear == NULL;
}
```

Checks whether the queue is empty.

If rear is NULL, the queue is empty and returns 1. Otherwise, it returns 0.

### E. createQueue() Function

```c
queue *createQueue()
{
    queue *q = (queue *)malloc(sizeof(queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}
```

Creates a new empty queue using dynamic memory allocation.

Initially, both front and rear are NULL because no packet is present.

### F. createNode() Function

```c
node *createNode(int data,int cycle,int relseq)
{
    node *newnode = (node *)malloc(sizeof(node));
    newnode->data = data;
    newnode->cycle = cycle;
    newnode->relseq = relseq;
    newnode->next = NULL;
    return newnode;
}
```

Creates a new node for every transmitted packet.

It stores the packet sequence number, cycle number, and relative sequence number.

### G. Enqueue() Function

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

Adds a new packet to the rear of the queue.

If the queue is empty, both front and rear point to the new node.

Otherwise, the new node is attached after the existing rear node.

### H. Dequeue() Function

```c
int Dequeue(queue *q)
{
    if(isEmpty(q)) return -1;

    node *temp = q->front;
    q->front = q->front->next;

    if(q->front == NULL)
        q->rear = NULL;

    int data = temp->data;
    free(temp);

    return data;
}
```

Removes the first packet from the queue after its acknowledgement is received.

It moves front to the next node and frees the memory occupied by the removed node.

If the queue becomes empty, rear is also set to NULL.

### I. printQueue() Function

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

Displays all the packets currently present in the sender's window.

For example:

`Window: 0(C1:0)`

Here:
- 0 = Packet sequence number.
- C1 = Cycle 1.
- 0 = Relative sequence number.

### J. Taking Input and Calculating Packets

```c
int main()
{
    int sock;
    struct sockaddr_in receiver;

    int tp,tt,total_time=0;

    printf("Enter Transmission Time: ");
    scanf("%d",&tt);

    printf("Enter Propagation Time: ");
    scanf("%d",&tp);

    int a = tp / tt;

    int max_packets = 1 + 2 * a;

    int no_of_sequence_bits = 1;

    int window_size = 1;
```

**Explanation:**

- `tt` stores the transmission time.
- `tp` stores the propagation time.
- `total_time` maintains the simulated timer.
- `a` calculates the integer division of Tp by Tt.
- `max_packets` calculates the maximum number of packets using the given formula.
- `no_of_sequence_bits = 1` because this is a 1-bit protocol.
- `window_size = 1` because only one packet can be sent before receiving its ACK.

### K. Displaying Calculated Values

```c
printf("\nMaximum number of Packets: %d\n",max_packets);

printf("Number of bits in sequence number: %d\n",
       no_of_sequence_bits);

printf("Window Size: %d\n\n",window_size);
```

Displays the calculated maximum packets, sequence number bits, and window size.

### L. Creating the UDP Socket

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

sock = socket(AF_INET,SOCK_DGRAM,0);

if(sock < 0)
{
    perror("Socket creation failed");
    return 1;
}
```

**Explanation:**

- `AF_INET` specifies IPv4 addressing.
- `htons(9000)` sets the receiver port number to 9000.
- `inet_addr("127.0.0.1")` specifies the localhost address.
- `SOCK_DGRAM` creates a UDP socket.
- `socket()` creates the communication endpoint.

### M. Sending Initial Information to Receiver

```c
sendto(sock,&max_packets,sizeof(max_packets),0,
       (struct sockaddr *)&receiver,sizeof(receiver));

sendto(sock,&tt,sizeof(tt),0,
       (struct sockaddr *)&receiver,sizeof(receiver));

sendto(sock,&tp,sizeof(tp),0,
       (struct sockaddr *)&receiver,sizeof(receiver));
```

Before sending actual packets, the sender sends three values to the receiver:

1. Maximum number of packets.
2. Transmission time.
3. Propagation time.

This allows the receiver to know how many packets it should receive.

### N. Creating Queue and Important Variables

```c
queue *window = createQueue();

int *ack_time = (int *)malloc(sizeof(int) * max_packets);

int next_seq = 0;
int transmitted = 0;
int acknowledged = 0;
int outstanding = max_packets;

int cycle = 1;
int c1count = 0;
int c2count = 0;
```

**Explanation:**

- `window` maintains the packets currently waiting for ACK.
- `ack_time[]` stores the expected acknowledgement time for each packet.
- `next_seq` stores the next sequence number to be sent. It alternates between 0 and 1.
- `transmitted` counts the packets currently waiting for ACK.
- `acknowledged` counts the packets whose ACKs have been received.
- `outstanding` counts the packets still remaining to be sent.
- `cycle` stores the current cycle number.
- `c1count` and `c2count` maintain relative packet counts for their respective cycles.

### O. Main Sending Loop

```c
while(acknowledged < max_packets)
{
    while(transmitted < window_size && outstanding > 0)
```

The outer loop continues until all packets are acknowledged.

The inner loop checks two conditions:

1. The number of transmitted but unacknowledged packets must be less than the window size.
2. There must be packets remaining to send.

Since the window size is 1, only one packet can be sent before the sender waits for its ACK.

### P. Calculating Timer and Cycle

```c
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
```

**Explanation:**

This part manages the transmission time and cycle information.

- `sleep(tt)` waits for the transmission time.
- For the first packet, transmission time is added to `total_time`.
- `finish` stores the transmission completion time used in the ACK calculation.
- `cycle` identifies the transmission cycle.
- `relseq` stores the relative sequence number within the cycle.

The code follows the original timing logic.

### Q. Calculating ACK Time and Sending Packet

```c
ack_time[acknowledged + transmitted] =
    finish + 2 * tp;

sendto(sock,&next_seq,sizeof(next_seq),0,
       (struct sockaddr *)&receiver,sizeof(receiver));

Enqueue(window,next_seq,cycle,relseq);

transmitted++;
outstanding--;

printf("Timer: %d\tCycle: %d\tTransmitted: %d\tAcknowledged: %d\tOutstanding: %d\tSent packet %d\n",
       total_time,cycle,transmitted,acknowledged,
       outstanding,next_seq);

printQueue(window);

next_seq = 1 - next_seq;
```

**Explanation:**

- `ack_time[]` stores the expected ACK time for the packet.
- `finish + 2 * tp` represents the expected round-trip propagation time added after transmission.
- `sendto()` sends the packet to the receiver.
- `Enqueue()` adds the packet to the sender's window.
- `transmitted++` increases the transmitted packet count.
- `outstanding--` decreases the remaining packet count.
- `printQueue()` displays the current window.

**Most Important Statement:**

```c
next_seq = 1 - next_seq;
```

This alternates the sequence number between 0 and 1.

Example:

- If next_seq = 0, it becomes 1.
- If next_seq = 1, it becomes 0.

This is the main change required for the 1-bit protocol.

### R. Waiting for ACK

```c
if(acknowledged >= max_packets)
    break;

int t_ack = ack_time[acknowledged];

if(t_ack > total_time)
{
    sleep(t_ack - total_time);
    total_time = t_ack;
}
```

The sender checks the expected ACK time of the oldest unacknowledged packet.

If the expected ACK time is greater than the current timer, the sender waits until that time.

After waiting, `total_time` is updated.

### S. Receiving ACK

```c
int ack;
socklen_t rlen = sizeof(receiver);

recvfrom(sock,&ack,sizeof(ack),0,
         (struct sockaddr *)&receiver,&rlen);

Dequeue(window);

transmitted--;
acknowledged++;
```

**Explanation:**

- `recvfrom()` receives the acknowledgement from the receiver.
- `Dequeue()` removes the acknowledged packet from the sender's window.
- `transmitted--` decreases the number of unacknowledged packets.
- `acknowledged++` increases the number of successfully acknowledged packets.

After receiving the ACK, the window becomes empty and the sender can transmit the next packet.

### T. Displaying ACK Information

```c
printf("Timer: %d\tCycle: %d\tTransmitted: %d\tAcknowledged: %d\tOutstanding: %d\tACK %d received\n",
       total_time,cycle,transmitted,acknowledged,
       outstanding,ack);

printQueue(window);
```

Displays the updated timer, cycle, transmitted packets, acknowledged packets, outstanding packets, and ACK received.

### U. Ending the Program

```c
printf("\nAll packets transmitted successfully.\n");

printf("Total time required: %d\n",total_time);

free(ack_time);
close(sock);

return 0;
```

Displays the successful completion message and total simulated time.

`free()` releases dynamically allocated memory, and `close()` closes the socket.

---

## 5. Receiver Program

The receiver accepts packets from the sender, checks their sequence numbers, and sends acknowledgements.

### A. Header Files

```c
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
```

These header files provide input/output, memory management, socket communication, and IP address functionalities.

### B. Main Function and Variables

```c
int main()
{
    int sock;
    struct sockaddr_in receiver,transmitter;

    int packet;
    int max_packets;
    int tt,tp;
    int expected = 0;
```

**Explanation:**

- `sock` stores the receiver socket descriptor.
- `receiver` stores the receiver's address.
- `transmitter` stores the sender's address.
- `packet` stores the received sequence number.
- `max_packets` stores the total number of packets to receive.
- `tt` and `tp` store transmission and propagation times.
- `expected = 0` means the receiver initially expects sequence number 0.

### C. Setting Receiver Address

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = INADDR_ANY;
```

- `AF_INET` specifies IPv4.
- `htons(9000)` sets the port number to 9000.
- `INADDR_ANY` allows the receiver to accept packets through any available network interface.

### D. Creating UDP Socket

```c
sock = socket(AF_INET,SOCK_DGRAM,0);

if(sock < 0)
{
    perror("Socket creation failed");
    return 1;
}
```

Creates a UDP socket for communication.

### E. Binding the Socket

```c
bind(sock,(struct sockaddr *)&receiver,sizeof(receiver));
```

Binds the receiver socket to port 9000.

This allows the receiver to listen for incoming packets on that port.

### F. Receiving Initial Information

```c
socklen_t len = sizeof(transmitter);

recvfrom(sock,&max_packets,sizeof(max_packets),0,
         (struct sockaddr *)&transmitter,&len);

recvfrom(sock,&tt,sizeof(tt),0,
         (struct sockaddr *)&transmitter,&len);

recvfrom(sock,&tp,sizeof(tp),0,
         (struct sockaddr *)&transmitter,&len);
```

The receiver obtains three values from the sender:

1. Maximum number of packets.
2. Transmission time.
3. Propagation time.

It also obtains the sender's address through the `transmitter` structure.

### G. Displaying Receiver Window

```c
printf("Receiver Started\n");
printf("Receiver Window Size: 1\n\n");
```

Displays the receiver starting message and its window size.

### H. Main Receiving Loop

```c
int received = 0;

while(received < max_packets)
{
    recvfrom(sock,&packet,sizeof(packet),0,
             (struct sockaddr *)&transmitter,&len);
```

- `received` counts the successfully received packets.
- The loop continues until all packets are received.
- `recvfrom()` receives the packet from the sender.

### I. Checking Sequence Number

```c
if(packet == expected)
{
    printf("Packet %d received\n",packet);

    sendto(sock,&packet,sizeof(packet),0,
           (struct sockaddr *)&transmitter,len);

    printf("ACK %d sent\n\n",packet);

    expected = 1 - expected;
    received++;
}
```

**Explanation:**

The receiver compares the incoming packet's sequence number with the expected sequence number.

If both are equal:

1. The packet is accepted.
2. An acknowledgement is sent back to the sender.
3. The expected sequence number is changed.
4. The received packet count is increased.

The statement:

```c
expected = 1 - expected;
```

alternates the receiver's expected sequence number between 0 and 1.

### J. Rejecting Unexpected Packets

```c
else
{
    printf("Packet %d rejected (Expected %d)\n\n",
           packet,expected);
}
```

If the received sequence number does not match the expected sequence number, the packet is rejected.

The receiver does not increase its received count or change its expected sequence number.

### K. Closing Receiver

```c
printf("All packets received successfully.\n");

close(sock);

return 0;
```

Displays the completion message and closes the receiver socket.

---

## 6. Sample Input

For example:

```text
Enter Transmission Time: 2
Enter Propagation Time: 5
```

### Calculation

a = Tp / Tt

a = 5 / 2 = 2 (integer division)

Maximum Packets = 1 + 2 × 2

Maximum Packets = 5

Number of Sequence Bits = 1

Window Size = 1

## 7. Sample Sender Output

```text
Enter Transmission Time: 2
Enter Propagation Time: 5

Maximum number of Packets: 5
Number of bits in sequence number: 1
Window Size: 1

Timer: 2    Cycle: 1    Transmitted: 1    Acknowledged: 0    Outstanding: 4    Sent packet 0
Window: 0(C1:0)

Timer: 12   Cycle: 1    Transmitted: 0    Acknowledged: 1    Outstanding: 4    ACK 0 received
Window:

Timer: 12   Cycle: 2    Transmitted: 1    Acknowledged: 1    Outstanding: 3    Sent packet 1
Window: 1(C2:0)

Timer: 22   Cycle: 2    Transmitted: 0    Acknowledged: 2    Outstanding: 3    ACK 1 received
Window:

Timer: 22   Cycle: 2    Transmitted: 1    Acknowledged: 2    Outstanding: 2    Sent packet 0
Window: 0(C2:1)

Timer: 32   Cycle: 2    Transmitted: 0    Acknowledged: 3    Outstanding: 2    ACK 0 received
Window:

Timer: 32   Cycle: 2    Transmitted: 1    Acknowledged: 3    Outstanding: 1    Sent packet 1
Window: 1(C2:2)

Timer: 42   Cycle: 2    Transmitted: 0    Acknowledged: 4    Outstanding: 1    ACK 1 received
Window:

Timer: 42   Cycle: 2    Transmitted: 1    Acknowledged: 4    Outstanding: 0    Sent packet 0
Window: 0(C2:3)

Timer: 52   Cycle: 2    Transmitted: 0    Acknowledged: 5    Outstanding: 0    ACK 0 received
Window:

All packets transmitted successfully.
Total time required: 52
```

## 8. Sample Receiver Output

```text
Receiver Started
Receiver Window Size: 1

Packet 0 received
ACK 0 sent

Packet 1 received
ACK 1 sent

Packet 0 received
ACK 0 sent

Packet 1 received
ACK 1 sent

Packet 0 received
ACK 0 sent

All packets received successfully.
```

## 9. Important Variables

| Variable | Meaning |
|---|---|
| Tt | Transmission Time |
| Tp | Propagation Time |
| max_packets | Total packets to be sent |
| window_size | Maximum packets allowed in the window |
| next_seq | Sequence number of the next packet |
| expected | Sequence number expected by receiver |
| transmitted | Packets sent but not yet acknowledged |
| acknowledged | Packets whose ACKs have been received |
| outstanding | Packets remaining to be sent |
| total_time | Current simulated timer |
| ack_time[] | Expected ACK time for each packet |
| packet | Received packet sequence number |
| ack | Received acknowledgement number |

## 10. Difference Between Sender and Receiver

| Sender | Receiver |
|---|---|
| Sends packets | Receives packets |
| Maintains sender window | Maintains expected sequence number |
| Waits for ACK | Sends ACK |
| Increases transmitted count | Increases received count |
| Increases acknowledged count after ACK | Checks the incoming sequence number |
| Uses next_seq | Uses expected |

## 11. Important Viva Questions

**Q1. What is the 1-Bit Sliding Window Protocol?**

It is a protocol in which the sender sends one packet at a time and waits for its acknowledgement before sending the next packet.

**Q2. Why is it called a 1-bit protocol?**

Because it uses only one bit for sequence numbering, which gives two sequence numbers: 0 and 1.

**Q3. What is its window size?**

The window size is 1 because only one unacknowledged packet can be present at a time.

**Q4. Why do sequence numbers alternate between 0 and 1?**

Because only one bit is used for sequence numbering. After 0 comes 1, and after 1 comes 0.

**Q5. What is an acknowledgement?**

An acknowledgement (ACK) is a message sent by the receiver to inform the sender that a packet has been received successfully.

**Q6. What is the purpose of the expected variable?**

It stores the sequence number that the receiver expects to receive next.

**Q7. What is the purpose of outstanding?**

It stores the number of packets that are still remaining to be sent.

**Q8. What is the purpose of transmitted?**

It stores the number of packets that have been sent but have not yet received an acknowledgement.

**Q9. What is the purpose of acknowledged?**

It stores the number of packets for which the sender has received an ACK.

**Q10. Why do we use UDP?**

UDP provides connectionless communication and allows data to be sent using sendto() and received using recvfrom().

**Q11. What happens if the received sequence number is incorrect?**

The receiver rejects the packet because it does not match the expected sequence number.

**Q12. What is the difference between Stop-and-Wait and Sliding Window?**

Stop-and-Wait sends one packet and waits for its ACK, whereas general Sliding Window protocols can send multiple packets before receiving acknowledgements.

**Q13. What is the purpose of the queue?**

The queue stores the packets currently present in the sender's transmission window.

**Q14. What does sleep(tt) do?**

It pauses program execution for the specified transmission time.

**Q15. What is the purpose of sendto() and recvfrom()?**

`sendto()` sends data to another socket, whereas `recvfrom()` receives data from another socket.

## 12. Conclusion

The 1-Bit Sliding Window Protocol was successfully simulated using UDP socket programming in C. The sender transmits one packet at a time and waits for its acknowledgement before sending the next packet. Sequence numbers alternate between 0 and 1, and the sender and receiver maintain their respective packet and acknowledgement information.