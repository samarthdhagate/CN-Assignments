For the input **Tt = 2 and Tp = 5**, the output will be as follows, assuming both programs run successfully and packets/ACKs are received normally.

## **1. Sender input and calculated values**

```
Enter Transmission Time: 2
Enter Propagation Time: 5

Maximum number of Packets: 5
Number of bits in sequence number: 1
Window Size: 1
```

Calculation:

\\[ a = 5/2 = 2 \\]

\\[ Maximum\ Packets = 1 + 2(2) = 5 \\]

## **2. Sender output**

```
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

## **3. Receiver output**

```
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

## **4. Understand the output for viva**

| Packet | Sequence number | ACK | Timer   |
| ------ | --------------- | --- | ------- |
| 1      | 0               | 0   | 2 → 12  |
| 2      | 1               | 1   | 12 → 22 |
| 3      | 0               | 0   | 22 → 32 |
| 4      | 1               | 1   | 32 → 42 |
| 5      | 0               | 0   | 42 → 52 |

**Important observations:**

- `Transmitted` = Number of packets currently waiting for ACK.
- `Acknowledged` = Number of packets whose ACK has been received.
- `Outstanding` = Number of packets still remaining to be sent.
- `Window` = Packets currently present in the sender's window.
- Sequence numbers alternate between 0 and 1.

Final result

**Total packets = 5, Window size = 1, Sequence bits = 1, Total simulated time = 52.**

*Note: The timer values above follow your exact sender code. In particular, after the first packet, the code sleeps for Tt but does not add Tt to `total_time`, so the displayed timer does not increase by 2 at each subsequent transmission.*