# Go-Back-N (GBN) ARQ Using UDP Socket Programming in C

This project demonstrates the **Go-Back-N Automatic Repeat reQuest (ARQ)** protocol using two C programs:

- `send.c` — sender / transmitter
- `receive.c` — receiver

The programs communicate using **UDP sockets** on the local machine (`127.0.0.1`) and port `9000`. The sender calculates its packet count and window size from transmission time and propagation time, sends packets, receives cumulative acknowledgements, and retransmits outstanding packets after a timeout.

This README explains the protocol, the formula, both programs, the socket functions, how to compile and run them, and a complete dry run.

---

## 1. What is Go-Back-N ARQ?

Go-Back-N is a **sliding-window flow-control and error-control protocol**.

The sender is allowed to transmit multiple packets before it receives acknowledgements. The receiver, however, accepts packets **only in the correct order**.

If a packet is lost:

1. The receiver does not accept later out-of-order packets.
2. It repeats the acknowledgement for the last correctly received packet.
3. The sender eventually times out.
4. The sender retransmits the lost packet **and every later unacknowledged packet** in its current window.

That is why it is called *Go-Back-N*: the sender goes back to the oldest unacknowledged packet and sends the outstanding window again.

### Sender and receiver windows

- Sender window size: `N` (calculated by the sender).
- Receiver window size: `1`.

The receiver does not buffer out-of-order packets.

---

## 2. Window-size calculation used in this project

The sender uses the same starting calculation as the sliding-window program.

Let:

- `tt` = transmission time
- `tp` = propagation time

First calculate:

```c
int a = tp / tt;
int max_packets = 1 + 2 * a;
```

Then calculate the number of sequence-number bits:

```c
int bits = (int)floor(log2(max_packets));
```

The number of values available in an `m`-bit sequence-number field is:

\[
SequenceSpace = 2^m
\]

For Go-Back-N, the maximum sender window must be one less than the sequence-number space:

\[
GBNWindowMaximum = 2^m - 1
\]

Therefore, this program calculates:

```c
int sequence_space = (int)pow(2, bits);
int window_size = min(sequence_space - 1, max_packets);
```

**Why subtract one?** In Go-Back-N, the sender window must be smaller than the sequence-number space so that old and new packets can be distinguished after sequence numbers wrap around.

### Example calculation

Suppose:

```text
Transmission Time (tt) = 1
Propagation Time (tp)  = 2
```

Then:

\[
a = 2/1 = 2
\]

\[
max\_packets = 1 + 2(2) = 5
\]

\[
bits = \lfloor \log_2(5) \rfloor = 2
\]

\[
sequence\_space = 2^2 = 4
\]

\[
window\_size = \min(4-1,5) = 3
\]

The calculated values are:

| Quantity | Value |
|---|---:|
| `a` | 2 |
| Maximum packets | 5 |
| Sequence-number bits | 2 |
| Sequence-number space | 4 |
| GBN sender window | 3 |
| Receiver window | 1 |

> **Implementation note:** This educational program uses increasing packet IDs (`1, 2, 3, ...`) in its UDP messages. It does not actually wrap the transmitted packet IDs modulo `2^bits`. The formula applies the GBN window-size constraint, but this is not a full implementation of finite, wrapping sequence numbers.

### Integer division

The code uses integer division in `tp / tt`. For example, `5 / 2` evaluates to `2`, not `2.5`. This is intentional here because it follows the original calculation in the sliding-window program.

---

## 3. How the sender works

The sender maintains two important variables:

```c
int base = 1;
int next = 1;
```

- `base` is the oldest packet that has not yet been cumulatively acknowledged.
- `next` is the next packet ID to transmit.

The sender can transmit while:

```c
next <= max_packets && next < base + window_size
```

This condition means:

- Do not send beyond the total number of packets.
- Do not send beyond the current sender window.

### Example

If:

```text
base = 1
next = 1
window_size = 3
```

The condition permits packets 1, 2, and 3.

After those packets are sent:

```text
base = 1
next = 4
```

The sender window is full because `next < base + window_size` becomes `4 < 4`, which is false.

When the sender receives cumulative ACK 1:

```c
base = ack + 1;
```

So:

```text
base = 1 + 1 = 2
```

The window moves forward, allowing another packet to be transmitted.

### Cumulative acknowledgement

An ACK `k` means that the receiver has correctly received all packets up to and including packet `k` in order.

For example, ACK 3 confirms packets 1, 2, and 3. The sender can therefore move its base to 4:

```c
base = 3 + 1;
```

The sender accepts an ACK only if it advances the current window:

```c
if (ack >= base && ack < next)
```

This prevents an old duplicate ACK from moving the sender's base backwards or incorrectly acknowledging unsent packets.

### Timeout and Go-Back-N retransmission

The sender sets a UDP receive timeout:

```c
struct timeval timeout;
timeout.tv_sec = tt + 2 * tp;
timeout.tv_usec = 0;

setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
           &timeout, sizeof(timeout));
```

If `recvfrom()` does not receive an ACK before the timeout, it returns an error/timeout result.

The sender then retransmits every outstanding packet:

```c
for (int i = base; i < next; i++)
{
    sendto(sock, &i, sizeof(i), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));
}
```

For example, if `base = 3` and `next = 6`, the outstanding packets are:

```text
3, 4, 5
```

All three are retransmitted, not just packet 3.

---

## 4. How the receiver works

The receiver uses:

```c
int expected = 1;
```

`expected` stores the ID of the next packet that must arrive in order.

When a packet arrives, the receiver checks:

```c
if (packet == expected)
```

### If the packet is expected

The receiver:

1. Accepts the packet.
2. Sends an ACK containing that packet ID.
3. Increments `expected`.

Conceptually:

```c
sendto(sock, &packet, sizeof(packet), 0,
       (struct sockaddr *)&transmitter, len);

expected++;
```

For example, if `expected = 2` and packet 2 arrives, it is accepted, ACK 2 is sent, and `expected` becomes 3.

### If the packet is out of order

The receiver rejects it because it is not the packet currently expected.

It sends a duplicate cumulative ACK for the last correctly received packet:

```c
int ack = expected - 1;

sendto(sock, &ack, sizeof(ack), 0,
       (struct sockaddr *)&transmitter, len);
```

For example, if `expected = 3` and packet 5 arrives:

- Packet 5 is rejected.
- The receiver is still expecting packet 3.
- It sends ACK 2 again.

The receiver does not store packet 5 for later.

---

## 5. Packet-loss simulation

The receiver receives a `loss` value from the sender. In this implementation, that value identifies **the packet ID to drop once**.

The receiver allocates an array:

```c
int *dropped = calloc(max_packets + 1, sizeof(int));
```

When the selected packet arrives for the first time:

```c
if (packet == loss && dropped[packet] == 0)
{
    dropped[packet] = 1;
    printf("Packet %d lost!\n\n", packet);
    continue;
}
```

The receiver simulates loss by ignoring that packet and not sending an ACK for it.

When the same packet is retransmitted, `dropped[packet]` is already 1, so the packet is processed normally.

**Important:** Although the input prompt calls this a “loss interval”, the code drops the exact packet number entered, once. For example, entering `3` means “drop packet 3 once”; it does not mean “drop every third packet”.

---

## 6. Socket programming explained

The sender and receiver use **UDP (User Datagram Protocol)** sockets.

UDP is connectionless. The sender does not establish a TCP-style connection or perform a handshake. Each datagram is sent to a destination IP address and port.

### Why UDP is used here

The program implements reliability itself through:

- sequence/packet IDs
- acknowledgements
- a sliding window
- timeout handling
- retransmission

This makes UDP useful for demonstrating how an ARQ protocol can provide reliability above an unreliable transport service.

### Socket functions used

| Function | Purpose |
|---|---|
| `socket()` | Creates a communication endpoint. |
| `bind()` | Assigns the receiver's local IP/port to its socket. |
| `sendto()` | Sends a UDP datagram to a specified destination. |
| `recvfrom()` | Receives a datagram and identifies the sender. |
| `setsockopt()` | Configures socket options, here the receive timeout. |
| `close()` | Closes the socket. |
| `htons()` | Converts a port number to network byte order. |
| `inet_addr()` | Converts an IPv4 address string to its binary form. |

### Sender socket setup

```c
sock = socket(AF_INET, SOCK_DGRAM, 0);
```

- `AF_INET` means IPv4.
- `SOCK_DGRAM` means UDP.
- `0` selects the default protocol for this socket type (UDP).

The destination address is configured as:

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = inet_addr("127.0.0.1");
```

`127.0.0.1` is the loopback address, meaning the receiver is expected to run on the same computer. Port `9000` is the receiver's listening port.

The sender transmits the initial configuration (`max_packets`, `window_size`, `tt`, `tp`, and `loss`) using `sendto()` before sending packet IDs.

### Receiver socket setup

```c
sock = socket(AF_INET, SOCK_DGRAM, 0);
```

The receiver prepares its local address:

```c
receiver.sin_family = AF_INET;
receiver.sin_port = htons(9000);
receiver.sin_addr.s_addr = INADDR_ANY;
```

`INADDR_ANY` tells the operating system to accept datagrams addressed to this port on any local IPv4 interface.

The receiver then binds the socket:

```c
bind(sock, (struct sockaddr *)&receiver, sizeof(receiver));
```

After binding, it receives the sender's configuration and packet datagrams using `recvfrom()`.

### `sendto()` explained

General form:

```c
sendto(socket_fd, buffer, buffer_size, flags,
       destination_address, address_length);
```

Example:

```c
sendto(sock, &next, sizeof(next), 0,
       (struct sockaddr *)&receiver, sizeof(receiver));
```

This sends the integer packet ID stored in `next` to the receiver.

### `recvfrom()` explained

General form:

```c
recvfrom(socket_fd, buffer, buffer_size, flags,
         source_address, &address_length);
```

Example:

```c
recvfrom(sock, &ack, sizeof(ack), 0,
         (struct sockaddr *)&receiver, &len);
```

This waits for an ACK datagram and copies its integer value into `ack`. Because the sender configured `SO_RCVTIMEO`, this wait can end when the configured timeout expires.

### `setsockopt()` explained

```c
setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
           &timeout, sizeof(timeout));
```

- `SOL_SOCKET` selects the socket-level option.
- `SO_RCVTIMEO` sets the receive timeout.
- `timeout` specifies the maximum wait for a receive operation.

If no datagram arrives before the timeout, `recvfrom()` returns `-1` and sets `errno` to indicate the reason. The program treats a non-positive result as the timeout/error path.

### Communication sequence

```text
             SENDER                                  RECEIVER
               |                                        |
               |---- Configuration datagrams ---------->|
               |                                        |
               |---- Packet 1 -------------------------->|
               |<--- ACK 1 ------------------------------|
               |                                        |
               |---- Packet 2 -------------------------->|
               |<--- ACK 2 ------------------------------|
               |                                        |
               |---- Packet 3 (simulated loss) ----------X
               |                                        |
               |---- Packet 4 -------------------------->|
               |<--- Duplicate ACK 2 --------------------|
               |                                        |
               |       Receive timeout                  |
               |                                        |
               |---- Retransmit packet 3 --------------->|
               |<--- ACK 3 ------------------------------|
               |---- Retransmit packet 4 --------------->|
               |<--- ACK 4 ------------------------------|
               |                                        |
               |---- Continue until all packets ACKed --|
```

---

## 7. Complete dry run (without socket code)

This dry run focuses on the GBN algorithm. It explains what the sender and receiver do, independently of the actual UDP calls and operating-system scheduling.

### Input

```text
Transmission Time (tt): 1
Propagation Time (tp): 2
Packet to drop once: 3
```

From the formula:

```text
a = tp / tt = 2 / 1 = 2
max_packets = 1 + 2 * 2 = 5
bits = floor(log2(5)) = 2
sequence_space = 2^2 = 4
window_size = min(4 - 1, 5) = 3
```

Initial state:

| Variable | Value |
|---|---:|
| Sender `base` | 1 |
| Sender `next` | 1 |
| Receiver `expected` | 1 |
| Sender window size | 3 |
| Total packets | 5 |

### Cycle 1: Send packets 1, 2, and 3

The sender checks:

```c
next < base + window_size
```

Initially:

```text
1 < 1 + 3  -> true
2 < 1 + 3  -> true
3 < 1 + 3  -> true
4 < 1 + 3  -> false
```

So packets 1, 2, and 3 are sent.

| Sender packet | Receiver result |
|---|---|
| 1 | Accepted; ACK 1 sent |
| 2 | Accepted; ACK 2 sent |
| 3 | Simulated loss; no ACK |

The receiver's state after packets 1 and 2:

```text
expected = 3
```

The sender processes ACK 1:

```c
base = ack + 1;
base = 1 + 1;
base = 2;
```

It then processes ACK 2:

```c
base = ack + 1;
base = 2 + 1;
base = 3;
```

The next packet to send is still 4.

### Cycle 2: Send packet 4

The sender window is now:

```text
base = 3
next = 4
window_size = 3
```

The sender can send packet 4 because:

```text
4 < 3 + 3  -> true
```

But the receiver is still expecting packet 3.

Therefore:

| Received packet | Expected packet | Receiver action |
|---|---:|---|
| 4 | 3 | Reject packet 4; send duplicate ACK 2 |

The duplicate ACK 2 does not advance the sender's base because it is older than the current base.

### Cycle 3: Send packet 5

The sender can send packet 5:

```text
5 < 3 + 3  -> true
```

The receiver is still expecting packet 3.

| Received packet | Expected packet | Receiver action |
|---|---:|---|
| 5 | 3 | Reject packet 5; send duplicate ACK 2 |

The sender has not received an ACK that acknowledges packet 3. It eventually reaches its receive timeout.

### Cycle 4: Timeout and retransmission

At timeout:

```text
base = 3
next = 6
```

The sender retransmits all packets in this range:

```c
for (int i = base; i < next; i++)
```

The loop runs as follows:

| Iteration | `i` | Action |
|---|---:|---|
| 1 | 3 | Retransmit packet 3 |
| 2 | 4 | Retransmit packet 4 |
| 3 | 5 | Retransmit packet 5 |

The receiver now processes these packets in order:

| Retransmitted packet | Receiver's `expected` before arrival | Result | ACK |
|---|---:|---|---:|
| 3 | 3 | Accept | 3 |
| 4 | 4 | Accept | 4 |
| 5 | 5 | Accept | 5 |

The receiver's `expected` becomes 6.

The sender advances its base as it receives cumulative ACKs:

```text
ACK 3 -> base = 4
ACK 4 -> base = 5
ACK 5 -> base = 6
```

The sender's loop condition is:

```c
while (base <= max_packets)
```

Now:

```text
6 <= 5 -> false
```

All packets have been acknowledged.

### Dry-run summary

| Stage | Sender action | Receiver action |
|---|---|---|
| 1 | Sends 1, 2, 3 | Accepts 1 and 2; packet 3 is lost |
| 2 | Receives ACK 1 and ACK 2 | Sends ACK 1 and ACK 2 |
| 3 | Sends 4 | Rejects 4; sends duplicate ACK 2 |
| 4 | Sends 5 | Rejects 5; sends duplicate ACK 2 |
| 5 | Times out | Still expects packet 3 |
| 6 | Retransmits 3, 4, 5 | Accepts all three in order |
| 7 | Receives ACKs 3, 4, 5 | Sends cumulative ACKs |
| 8 | `base` becomes 6; exits | All packets received |

**Main concept:** In GBN, if packet 3 is lost, packets 4 and 5 are also retransmitted even though the sender transmitted them successfully the first time. This is the defining behavior of Go-Back-N.

---

## 8. Important variables at a glance

| Variable | Program | Meaning |
|---|---|---|
| `tt` | Both | Transmission time |
| `tp` | Both | Propagation time |
| `max_packets` | Both | Total number of packets |
| `window_size` | Sender | Maximum number of outstanding packets |
| `base` | Sender | Oldest unacknowledged packet |
| `next` | Sender | Next packet ID to transmit |
| `expected` | Receiver | Next packet ID expected in order |
| `ack` | Sender | Cumulative ACK received |
| `loss` | Both | Packet ID selected for one-time simulated loss |
| `dropped[]` | Receiver | Records whether the selected packet was already dropped |
| `total_transmissions` | Sender | Number of original sends plus retransmissions |
| `total_time` | Sender | Program's logical time counter |
| `cycle` | Sender | Loop-round counter used in printed output |

---

## 9. Compile and run

### Requirements

- GCC compiler
- Linux, WSL, or another POSIX-compatible environment
- Two terminal windows

### Compile

The sender uses `log2()`, `floor()`, and `pow()` from the C math library. Therefore, link the math library using `-lm`:

```bash
gcc send.c -o send -lm
gcc receive.c -o receive
```

`-lm` must appear after the source/object files.

### Run the receiver first

In terminal 1:

```bash
./receive
```

The receiver binds to UDP port `9000` and waits for the sender's initial configuration.

### Run the sender

In terminal 2:

```bash
./send
```

For the dry-run example, enter:

```text
Enter Transmission Time: 1
Enter Propagation Time: 2
Enter loss interval (every Nth packet lost once): 3
```

The program should calculate 5 packets and a sender window of 3.

> Run the receiver before the sender. Both programs must use the same port and address configuration.

---

## 10. Important implementation notes and limitations

This is a teaching implementation of GBN over UDP, not a production-grade reliable transport protocol.

1. **Packet IDs versus sequence numbers:** The program sends increasing integer packet IDs. It does not implement modulo sequence-number wraparound, even though it calculates the sequence-number space for the window formula.

2. **Timeout handling:** The sender uses a socket receive timeout. It does not maintain a separate timer for every packet. GBN normally uses one timer for the oldest unacknowledged packet (`base`).

3. **Logical time:** `total_time` is an illustrative counter updated by the program. It is not a precise wall-clock measurement of network time. Actual `recvfrom()` waiting and scheduling are controlled by the operating system.

4. **ACK handling:** The receiver sends an ACK for each correctly received packet and repeats the last cumulative ACK for out-of-order packets. UDP does not guarantee that ACK datagrams arrive in order or exactly once.

5. **Error handling:** A robust implementation should distinguish a timeout from other socket errors using `errno`, and should check the return values of `bind()`, `sendto()`, `recvfrom()`, and `setsockopt()`.

6. **Network byte order and portability:** The program sends C integers directly as UDP payloads. This works for two programs running on the same machine with the same integer representation, but a portable network protocol should encode integers in a defined byte order (for example, using `htonl()` and `ntohl()`).

7. **Timeout and delayed ACKs:** A timeout that is too short can cause unnecessary retransmissions. A real implementation would choose and adapt its timeout based on measured round-trip time.

8. **One-time loss simulation:** The receiver intentionally drops only the selected packet ID once. It is a demonstration mechanism, not a general network-loss model.

---

## 11. Viva questions

**Q1. What is Go-Back-N ARQ?**  
It is a sliding-window ARQ protocol in which the sender can send multiple packets, but if a packet is lost, it retransmits that packet and all subsequent unacknowledged packets.

**Q2. What is `base`?**  
It is the oldest packet that has not yet been acknowledged.

**Q3. What is `next`?**  
It is the ID of the next packet to be transmitted.

**Q4. Why is the receiver window size 1?**  
Because the receiver accepts only the next expected packet and does not buffer out-of-order packets.

**Q5. What is a cumulative ACK?**  
An ACK that confirms receipt of all packets up to and including the acknowledged packet.

**Q6. What happens when packet 3 is lost?**  
The receiver rejects packets 4 and 5 because it is still expecting packet 3. After timeout, the sender retransmits packets 3, 4, and 5.

**Q7. Why is UDP used?**  
UDP provides datagram communication without built-in reliability. The program demonstrates reliability using its own ACK, timeout, and retransmission logic.

**Q8. What does `SO_RCVTIMEO` do?**  
It configures the maximum time a blocking receive operation waits before returning a timeout error.

**Q9. What does `sendto()` do?**  
It sends a datagram to a specified destination address and port.

**Q10. What does `recvfrom()` do?**  
It receives a datagram and can also provide the sender's address information.

**Q11. Why does the receiver send duplicate ACKs?**  
To indicate that it has not received the expected packet and is still waiting for the same sequence position.

**Q12. Why does GBN retransmit more than one packet?**  
Because every packet after the missing packet is unacknowledged from the receiver's in-order perspective.

**Q13. What is the GBN window-size rule?**  
For `m` sequence-number bits, the sender window can be at most `2^m - 1`.

**Q14. What is the difference between Stop-and-Wait and GBN?**  
Stop-and-Wait sends one packet and waits for its ACK. GBN sends multiple packets within a sliding window and retransmits the outstanding window after a timeout.

---

## 12. Final recap

Remember the three core parts of the sender:

**1. Send while the window has space**

```c
while (next <= max_packets && next < base + window_size)
```

**2. Slide the window when a valid cumulative ACK arrives**

```c
base = ack + 1;
```

**3. On timeout, retransmit every outstanding packet**

```c
for (int i = base; i < next; i++)
{
    // Retransmit packet i
}
```

And remember the receiver's core rule:

```c
if (packet == expected)
{
    // Accept packet, ACK it, increment expected
}
else
{
    // Reject packet and send duplicate cumulative ACK
}
```

These conditions form the core logic of Go-Back-N ARQ.
