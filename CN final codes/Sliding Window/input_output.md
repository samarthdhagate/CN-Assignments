9. Complete Example Execution
We will use:
Tt = 1
Tp = 5


As calculated:
Maximum Packets = 11
Sequence Bits = 3
Window Size = 8


A. Sender Output
Run sender after receiver is started
The following is the output according to your current code. The sender initially transmits 8 packets and then sends new packets as ACKs arrive.
Enter Transmission Time: 1
Enter Propagation Time: 5

Maximum number of Packets: 11
Number of bits in sequence number: 3
Window Size: 8

Timer: 1    Cycle: 1    Transmitted: 1    Acknowledged: 0    Outstanding: 10    Sent packet 0
Window: 0(C1:0)

Timer: 2    Cycle: 1    Transmitted: 2    Acknowledged: 0    Outstanding: 9     Sent packet 1
Window: 0(C1:0) 1(C1:1)

Timer: 3    Cycle: 1    Transmitted: 3    Acknowledged: 0    Outstanding: 8     Sent packet 2
Window: 0(C1:0) 1(C1:1) 2(C1:2)

Timer: 4    Cycle: 1    Transmitted: 4    Acknowledged: 0    Outstanding: 7     Sent packet 3
Window: 0(C1:0) 1(C1:1) 2(C1:2) 3(C1:3)

Timer: 5    Cycle: 1    Transmitted: 5    Acknowledged: 0    Outstanding: 6     Sent packet 4
Window: 0(C1:0) 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4)

Timer: 6    Cycle: 1    Transmitted: 6    Acknowledged: 0    Outstanding: 5     Sent packet 5
Window: 0(C1:0) 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5)

Timer: 7    Cycle: 1    Transmitted: 7    Acknowledged: 0    Outstanding: 4     Sent packet 6
Window: 0(C1:0) 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6)

Timer: 8    Cycle: 1    Transmitted: 8    Acknowledged: 0    Outstanding: 3     Sent packet 7
Window: 0(C1:0) 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7)

Timer: 11   Cycle: 1    Transmitted: 7    Acknowledged: 1    Outstanding: 3     ACK 0 received
Window: 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7)

Timer: 11   Cycle: 2    Transmitted: 8    Acknowledged: 1    Outstanding: 2     Sent packet 8
Window: 1(C1:1) 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0)

Timer: 12   Cycle: 2    Transmitted: 7    Acknowledged: 2    Outstanding: 2     ACK 1 received
Window: 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0)

Timer: 12   Cycle: 2    Transmitted: 8    Acknowledged: 2    Outstanding: 1     Sent packet 9
Window: 2(C1:2) 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1)

Timer: 13   Cycle: 2    Transmitted: 7    Acknowledged: 3    Outstanding: 1     ACK 2 received
Window: 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1)

Timer: 13   Cycle: 2    Transmitted: 8    Acknowledged: 3    Outstanding: 0     Sent packet 10
Window: 3(C1:3) 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 14   Cycle: 2    Transmitted: 7    Acknowledged: 4    Outstanding: 0     ACK 3 received
Window: 4(C1:4) 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 15   Cycle: 2    Transmitted: 6    Acknowledged: 5    Outstanding: 0     ACK 4 received
Window: 5(C1:5) 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 16   Cycle: 2    Transmitted: 5    Acknowledged: 6    Outstanding: 0     ACK 5 received
Window: 6(C1:6) 7(C1:7) 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 17   Cycle: 2    Transmitted: 4    Acknowledged: 7    Outstanding: 0     ACK 6 received
Window: 7(C1:7) 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 18   Cycle: 2    Transmitted: 3    Acknowledged: 8    Outstanding: 0     ACK 7 received
Window: 8(C2:0) 9(C2:1) 10(C2:2)

Timer: 21   Cycle: 2    Transmitted: 2    Acknowledged: 9    Outstanding: 0     ACK 8 received
Window: 9(C2:1) 10(C2:2)

Timer: 22   Cycle: 2    Transmitted: 1    Acknowledged: 10   Outstanding: 0     ACK 9 received
Window: 10(C2:2)

Timer: 23   Cycle: 2    Transmitted: 0    Acknowledged: 11   Outstanding: 0     ACK 10 received
Window:

All packets transmitted successfully.
Total time required: 23


B. Receiver Output
The receiver accepts packets in sequential order and sends an ACK for each packet.
Receiver Started
Receiver Window Size: 1

Packet 0 received
ACK 0 sent

Packet 1 received
ACK 1 sent

Packet 2 received
ACK 2 sent

Packet 3 received
ACK 3 sent

Packet 4 received
ACK 4 sent

Packet 5 received
ACK 5 sent

Packet 6 received
ACK 6 sent

Packet 7 received
ACK 7 sent

Packet 8 received
ACK 8 sent

Packet 9 received
ACK 9 sent

Packet 10 received
ACK 10 sent

All packets received successfully.


