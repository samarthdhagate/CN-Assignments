# Selective Repeat ARQ – UDP Socket Simulation (C)

Ye project **Selective Repeat (SR) sliding window protocol** ko C language mein UDP sockets ke through simulate karta hai.
Isme do programs hain:

| File | Role |
|---|---|
| `transmitter.c` | Sender. Packets bhejta hai, ACK ka wait karta hai, timeout pe sirf **lost packet** dobara bhejta hai |
| `receiver.c` | Receiver. Packets leta hai, out-of-order packets ko buffer karta hai, har `loss`-th packet ko jaan-bujhkar "lose" karta hai |

---

## 1. Compile aur Run kaise karein

```bash
gcc -o receiver receiver.c
gcc -o transmitter transmitter.c
```

**Pehle receiver** chalao (ek terminal mein), phir **transmitter** (dusre terminal mein):

```bash
./receiver
./transmitter
```

Transmitter 3 inputs maangta hai: Transmission Time, Propagation Time, Loss interval.

---

## 2. Theory aur Formulas (code ko samajhne se pehle)

| Term | Matlab |
|---|---|
| `tt` | Transmission time – ek packet ko link pe daalne mein lagne wala time |
| `tp` | Propagation time – packet ko sender se receiver tak pahunchne mein lagne wala time |
| `alpha` | `tp / tt` |
| Total packets | `1 + 2·alpha` – itne packets bhejne ke baad pehla ACK wapas aata hai (pipe full ho jata hai) |
| ACK time | Packet jis time bheja gaya + `tt + 2·tp` |
| RTO (timeout) | `tt + 2·tp + 0.5` |
| Sequence bits `m` | Sabse chhota `m` jisme `2^m >= 2 × window` ho (SR mein sequence range window ka kam se kam double chahiye) |
| Window size | `2^m / 2`, lekin `total` se zyada nahi |

**RTO mein 0.5 kyun add kiya?**
ACK theek `tt + 2tp` pe aata hai. Agar RTO bhi bilkul wahi hota to ACK aur timeout ek hi time pe tie ho jaate. 0.5 ka margin ye tie hata deta hai.

**Selective Repeat vs Go-Back-N:**
Go-Back-N mein ek packet lost hone pe uske baad ke sab packets dobara bhejte hain. Selective Repeat mein **sirf lost packet** dobara jaata hai, aur receiver baaki packets ko buffer mein rakhta hai.

---

## 3. Important Design Idea: Virtual Clock

Dono programs `127.0.0.1` (localhost) pe chalte hain, isliye asli network delay ~0 hota hai.
Isliye **time real mein measure nahi kiya gaya, calculate kiya gaya hai** (virtual clock).

- UDP socket ka use sirf ye jaanne ke liye hota hai ki **ACK aaya ya nahi** (lost packet ka ACK nahi aata).
- ACK ka **time** formula se nikalte hain: `sendTime + tt + 2·tp`.
- Isse output exact aata hai (11.00, 12.00...), `sleep()` ki wajah se 0.01 ka drift nahi hota, aur program turant khatam ho jata hai.

---

## 4. transmitter.c – Code aur Explanation

### 4.1 Headers, structures aur global variables

```c
#define MAX 1000
#define INF 1e18

typedef struct { int total, window, tt, tp, loss; } Config;
typedef struct { int seq; double arrive; } Packet;

int sock, tt, tp, active[MAX], acked[MAX];
double rto, senderFree, deadline[MAX], ackDue[MAX];
struct sockaddr_in addr;
```

**Explanation:**

- `Config` – Sabse pehla datagram yahi hota hai. Isse receiver ko pata chalta hai kitne packets aayenge (`total`), window size kya hai, aur har kitne packet pe loss simulate karna hai (`loss`).
- `Packet` – Har data packet ke saath `seq` (sequence number) aur `arrive` (receiver pe simulated arrival time) jaata hai. Receiver is time ko print karta hai.
- `active[i]` – 1 matlab packet `i` bheja ja chuka hai aur uska ACK abhi process nahi hua.
- `acked[i]` – 1 matlab packet `i` ka ACK process ho gaya.
- `deadline[i]` – packet `i` ka timeout time.
- `ackDue[i]` – packet `i` ka ACK kis time pe aayega. Agar `INF` hai to iska matlab **ACK aayega hi nahi** (packet lost hua).
- `senderFree` – sender kis time ke baad agla packet bhej sakta hai (ek packet bhejne mein `tt` lagta hai).
- `INF = 1e18` – "kabhi nahi" dikhane ke liye bahut bada number.

---

### 4.2 `sendPacket()` – Packet bhejne wala function

```c
void sendPacket(int seq, double t, const char *what)
{
    Packet p = {seq, t + tt + tp};
    senderFree = t + tt;
    deadline[seq] = t + rto;
    active[seq] = 1;
    ackDue[seq] = INF;
    printf("Timer: %.2f | %s Packet %d | Deadline: %.2f\n", t, what, seq, deadline[seq]);

    sendto(sock, &p, sizeof(p), 0, (struct sockaddr *)&addr, sizeof(addr));

    fd_set fds;
    struct timeval tv = {0, 50000};
    int ack;
    FD_ZERO(&fds);
    FD_SET(sock, &fds);
    if (select(sock + 1, &fds, NULL, NULL, &tv) > 0 &&
        recvfrom(sock, &ack, sizeof(ack), 0, NULL, NULL) > 0 && ack == seq)
        ackDue[seq] = t + tt + 2.0 * tp;
}
```

**Line-by-line explanation:**

1. `Packet p = {seq, t + tt + tp};` – packet banaya. Receiver pe ye `t + tt + tp` time pe pahunchega (transmit hone ka time + propagation).
2. `senderFree = t + tt;` – sender `tt` time tak is packet ko link pe daal raha hai, isliye agla packet `t + tt` se pehle nahi ja sakta.
3. `deadline[seq] = t + rto;` – is packet ka timer start. Is time tak ACK nahi aaya to timeout.
4. `ackDue[seq] = INF;` – pehle maan lo ACK nahi aayega. Agar niche ACK mil gaya to isko real value de denge.
5. `sendto(...)` – UDP se packet receiver ko bheja.
6. `select(..., &tv)` – socket pe **maximum 50 ms** wait karta hai. Localhost pe receiver microseconds mein jawab de deta hai, isliye 50 ms kaafi hai.
7. Agar `select` > 0 hai aur `recvfrom` se ACK mila aur `ack == seq` hai, to matlab packet **lost nahi hua**. Tab `ackDue = t + tt + 2·tp` set karte hain.
8. Agar select timeout ho gaya (kuch nahi aaya) to `ackDue` `INF` hi rehta hai, matlab receiver ne packet "lose" kar diya.

Ye function **naye packet** aur **retransmission** dono ke liye use hota hai. Sirf `what` string alag hoti hai ("Sent" ya "Retransmitted").

---

### 4.3 `main()` – Input aur parameter calculation

```c
double alpha = (double)tp / tt;
c.total = 1 + (int)(2 * alpha);

while ((1 << bits) < 2 * c.total)
    bits++;
c.window = (1 << bits) / 2;
if (c.window > c.total)
    c.window = c.total;

rto = tt + 2.0 * tp + 0.5;
```

**Explanation:**

- `alpha = tp / tt` aur `total = 1 + 2·alpha` – ye pipe mein fit hone wale packets ki ginti hai.
- `while ((1 << bits) < 2 * c.total) bits++;` – `1 << bits` matlab `2^bits`. Loop sabse chhota `bits` dhoondhta hai jiske liye `2^bits >= 2 × total`. SR mein sequence number range window ka kam se kam double honi chahiye, warna receiver purane aur naye packets mein confuse ho jata hai.
- `window = 2^bits / 2` – SR ka maximum window. Agar ye `total` se bada ho to `total` pe cap kar dete hain.
- `rto = tt + 2tp + 0.5` – ACK time se thoda zyada.

Input validation bhi hai:

```c
if (c.tt <= 0 || c.tp <= 0 || c.loss < 2) { printf("Invalid input!\n"); return 1; }
```

`loss < 2` isliye invalid hai ki `loss = 1` hone pe har packet lost hota aur kabhi recover nahi hota.

Phir socket banta hai (`SOCK_DGRAM` = UDP), receiver ka address `127.0.0.1:9000` set hota hai, aur `Config` pehle datagram ke roop mein bheja jata hai.

---

### 4.4 Main event loop (sabse important logic)

Har iteration mein 3 tarah ke events ke time nikalte hain aur **jo sabse pehle hota hai wahi process hota hai**:

```c
double tAck = INF, tTO = INF, tSend = INF;
int iAck = 0, iTO = 0;

if (next <= c.total && next < base + c.window)
    tSend = senderFree > clock ? senderFree : clock;

for (int i = base; i < next; i++)
{
    if (active[i] && ackDue[i] < tAck)
        tAck = ackDue[i], iAck = i;
    if (active[i] && ackDue[i] >= INF && deadline[i] < tTO)
        tTO = deadline[i], iTO = i;
}
```

**Explanation:**

| Variable | Matlab |
|---|---|
| `tSend` | Agla naya packet kab bheja ja sakta hai. Sirf tab jab packets bache hain **aur** `next < base + window` (window mein jagah hai). Time = `max(senderFree, clock)` |
| `tAck` | Saare pending ACKs mein se sabse pehle aane wale ACK ka time. `iAck` = us packet ka number |
| `tTO` | Un packets mein se sabse pehla timeout jinka **ACK aane wala hi nahi** (`ackDue >= INF`). `iTO` = us packet ka number |

Ye sab `base` se `next - 1` tak ke packets pe dekhte hain, yaani sirf current window ke andar.

**Teen cases (priority order: ACK, phir Timeout, phir Send):**

**Case 1 – ACK aaya**

```c
if (tAck <= tTO && tAck <= tSend)
{
    clock = tAck > clock ? tAck : clock;
    active[iAck] = 0;
    acked[iAck] = 1;
    ackDue[iAck] = INF;
    printf("Timer: %.2f | ACK %d received\n", tAck, iAck);

    int old = base;
    while (base <= c.total && acked[base])
        base++;
    if (base != old)
        printf("Timer: %.2f | Window slides: base %d -> %d\n", tAck, old, base);
}
```

- Packet ko acknowledged mark kiya.
- `while (acked[base]) base++;` – **window tabhi slide hota hai jab `base` wala packet acknowledged ho.** Agar beech ka koi packet (jaise packet 3) abhi tak ACK nahi hua, to uske baad ke packets (4, 5, 6...) ke ACK aane ke baad bhi `base` 3 pe hi rukta hai. Yahi Selective Repeat ka behavior hai.
- ACK ko sabse pehle priority isliye di ki isse window khulti hai.

**Case 2 – Timeout hua**

```c
else if (tTO <= tSend)
{
    printf("\nTimer: %.2f | TIMEOUT Packet %d\n", tTO, iTO);
    clock = senderFree > tTO ? senderFree : tTO;
    sendPacket(iTO, clock, "Retransmitted");
}
```

- Jis packet ka ACK nahi aaya aur deadline nikal gayi, **sirf wahi** dobara bheja jata hai (Go-Back-N ki tarah poori window nahi).
- `sendPacket` naya deadline aur naya `ackDue` set kar deta hai.

**Case 3 – Naya packet bhejna**

```c
else
{
    clock = tSend;
    sendPacket(next++, clock, "Sent");
}
```

- Jab na ACK pending hai na timeout aur window mein jagah hai, tab agla naya packet bhejte hain.

**Loop kab khatam hota hai:**

```c
while (base <= c.total)
```

Jab `base` `total + 1` ho jata hai (saare packets acknowledged), loop khatam. Last mein `clock` ki value total elapsed time hoti hai.

---

## 5. receiver.c – Code aur Explanation

### 5.1 `printBuffer()`

```c
void printBuffer(int buffer[], int total)
{
    int empty = 1;
    printf("Receiver Buffer: ");
    for (int i = 1; i <= total; i++)
        if (buffer[i]) { printf("[%d] ", i); empty = 0; }
    if (empty)
        printf("EMPTY");
    printf("\n");
}
```

Receiver ke buffer mein abhi kaun-kaun se out-of-order packets pade hain, wo print karta hai. Agar koi nahi hai to `EMPTY`.

### 5.2 Setup

```c
int sock, expected = 1, count = 0;
int buffer[MAX] = {0}, lost[MAX] = {0};
...
bind(sock, (struct sockaddr *)&receiver, sizeof(receiver));
recvfrom(sock, &c, sizeof(c), 0, (struct sockaddr *)&sender, &len);
```

- `expected` – receiver ko ab kaun sa packet **in-order** chahiye (shuru mein 1).
- `count` – loss simulate karne ke liye counter.
- `buffer[i]` – 1 matlab packet `i` out-of-order aaya aur buffer mein pada hai.
- `lost[i]` – 1 matlab packet `i` ko pehle lose kiya ja chuka hai (taaki dobara aane pe use accept kar sake).
- `bind()` – port 9000 pe sunne ke liye. UDP mein `listen()`/`accept()` nahi hota.
- Pehla `recvfrom` `Config` receive karta hai.

### 5.3 Main loop – 4 cases

Har packet `p.seq` ke liye receiver ye check karta hai:

**Case A – `packet == expected` (jo packet chahiye tha wahi aaya)**

```c
if (packet == expected)
{
    if (!lost[packet])
    {
        count++;
        if (count == c.loss)
        {
            lost[packet] = 1;
            printf("Packet %d LOST (simulated)\n", packet);
            printBuffer(buffer, c.total);
            printf("\n");
            continue;
        }
    }
    else
    {
        printf("Packet %d recovered after loss\n", packet);
        count = 1;
    }

    sendto(sock, &packet, sizeof(packet), 0, (struct sockaddr *)&sender, len);
    printf("ACK %d sent\n", packet);
    printf("Packet %d delivered to upper layer\n", packet);
    expected++;

    while (expected <= c.total && buffer[expected])
    {
        printf("Packet %d removed from buffer\n", expected);
        buffer[expected] = 0;
        printf("Packet %d delivered to upper layer\n", expected);
        expected++;
    }
}
```

- **Loss simulation:** `count` har naye in-order packet pe badhta hai. Jab `count == loss` hota hai, receiver packet ko **ACK nahi bhejta** (`continue`) aur `lost[packet] = 1` set karta hai. Isse sender ko lagta hai packet lost ho gaya.
- **Recovery:** Jab wahi packet retransmit hoke aata hai, `lost[packet]` 1 hota hai, isliye ab ise accept karta hai ("recovered after loss") aur `count = 1` kar deta hai (naya cycle shuru).
- **ACK bhejna** aur `expected++` karna.
- **Buffer flush:** `while (buffer[expected])` – ab jo packets pehle out-of-order aakar buffer mein pade the (jaise 4, 5, 6...), wo ek ke baad ek **in-order deliver** ho jaate hain.

**Case B – out-of-order packet (`packet > expected` aur window ke andar)**

```c
else if (packet > expected && packet < expected + c.window && packet <= c.total)
{
    if (!buffer[packet]) { buffer[packet] = 1; printf("... added to buffer\n"); }
    else printf("Duplicate packet %d received\n", packet);

    sendto(sock, &packet, sizeof(packet), 0, (struct sockaddr *)&sender, len);
    printf("ACK %d sent\n", packet);
}
```

Selective Repeat ki khaas baat: receiver out-of-order packet ko **phenkta nahi**, buffer mein rakhta hai aur uska **individual ACK bhi bhejta hai**.

**Case C – duplicate purana packet (`packet < expected`)**

Ye pehle hi deliver ho chuka hai. ACK dobara bhej deta hai (`ACK n resent`), kyunki ho sakta hai pehla ACK sender tak na pahuncha ho.

**Case D – window ke bahar ka packet**

`Packet n discarded (outside window)` – ignore kar diya jata hai.

Loop tab tak chalta hai jab tak `expected <= total`, yaani saare packets deliver na ho jayein.

---

## 6. Example 1 – Input aur Output

### Input (transmitter mein)

```
Enter Transmission Time: 1
Enter Propagation Time: 5
Enter loss interval: 3
```

### Calculation

- `alpha = 5 / 1 = 5`
- `total = 1 + 2×5 = 11`
- `2 × 11 = 22`, aur `2^5 = 32 >= 22`, to `bits = 5`, `range = 32`
- `window = 32 / 2 = 16`, lekin `total = 11` se zyada nahi, to **window = 11**
- ACK round trip = `1 + 2×5 = 11`
- `RTO = 11 + 0.5 = 11.5`
- `loss = 3` – har **3rd** in-order packet receiver lose karega, yaani packet 3 lost hoga

### Transmitter output

```
====== SELECTIVE REPEAT PARAMETERS ======
Alpha: 5.00 | Total Packets: 11
Sequence Bits: 5 | Range: 32 | Window: 11
Retransmission TO: 11.50 seconds
=========================================

Timer: 0.00 | Sent Packet 1 | Deadline: 11.50
Timer: 1.00 | Sent Packet 2 | Deadline: 12.50
Timer: 2.00 | Sent Packet 3 | Deadline: 13.50
Timer: 3.00 | Sent Packet 4 | Deadline: 14.50
Timer: 4.00 | Sent Packet 5 | Deadline: 15.50
Timer: 5.00 | Sent Packet 6 | Deadline: 16.50
Timer: 6.00 | Sent Packet 7 | Deadline: 17.50
Timer: 7.00 | Sent Packet 8 | Deadline: 18.50
Timer: 8.00 | Sent Packet 9 | Deadline: 19.50
Timer: 9.00 | Sent Packet 10 | Deadline: 20.50
Timer: 10.00 | Sent Packet 11 | Deadline: 21.50
Timer: 11.00 | ACK 1 received
Timer: 11.00 | Window slides: base 1 -> 2
Timer: 12.00 | ACK 2 received
Timer: 12.00 | Window slides: base 2 -> 3

Timer: 13.50 | TIMEOUT Packet 3
Timer: 13.50 | Retransmitted Packet 3 | Deadline: 25.00
Timer: 14.00 | ACK 4 received
Timer: 15.00 | ACK 5 received
Timer: 16.00 | ACK 6 received
Timer: 17.00 | ACK 7 received
Timer: 18.00 | ACK 8 received
Timer: 19.00 | ACK 9 received
Timer: 20.00 | ACK 10 received
Timer: 21.00 | ACK 11 received
Timer: 24.50 | ACK 3 received
Timer: 24.50 | Window slides: base 3 -> 12

All packets transmitted successfully.
Total elapsed time: 24.50 seconds
```

### Receiver output

```
Receiver Started (Selective Repeat)
Total Packets: 11 | Window: 11

Timer: 6.00 | Packet 1 arrives
ACK 1 sent
Packet 1 delivered to upper layer
Receiver Buffer: EMPTY

Timer: 7.00 | Packet 2 arrives
ACK 2 sent
Packet 2 delivered to upper layer
Receiver Buffer: EMPTY

Timer: 8.00 | Packet 3 arrives
Packet 3 LOST (simulated)
Receiver Buffer: EMPTY

Timer: 9.00 | Packet 4 arrives
Packet 4 received out of order
Packet 4 added to buffer
ACK 4 sent
Receiver Buffer: [4] 

Timer: 10.00 | Packet 5 arrives
Packet 5 received out of order
Packet 5 added to buffer
ACK 5 sent
Receiver Buffer: [4] [5] 

Timer: 11.00 | Packet 6 arrives
Packet 6 received out of order
Packet 6 added to buffer
ACK 6 sent
Receiver Buffer: [4] [5] [6] 

Timer: 12.00 | Packet 7 arrives
Packet 7 received out of order
Packet 7 added to buffer
ACK 7 sent
Receiver Buffer: [4] [5] [6] [7] 

Timer: 13.00 | Packet 8 arrives
Packet 8 received out of order
Packet 8 added to buffer
ACK 8 sent
Receiver Buffer: [4] [5] [6] [7] [8] 

Timer: 14.00 | Packet 9 arrives
Packet 9 received out of order
Packet 9 added to buffer
ACK 9 sent
Receiver Buffer: [4] [5] [6] [7] [8] [9] 

Timer: 15.00 | Packet 10 arrives
Packet 10 received out of order
Packet 10 added to buffer
ACK 10 sent
Receiver Buffer: [4] [5] [6] [7] [8] [9] [10] 

Timer: 16.00 | Packet 11 arrives
Packet 11 received out of order
Packet 11 added to buffer
ACK 11 sent
Receiver Buffer: [4] [5] [6] [7] [8] [9] [10] [11] 

Timer: 19.50 | Packet 3 arrives
Packet 3 recovered after loss
ACK 3 sent
Packet 3 delivered to upper layer
Packet 4 removed from buffer
Packet 4 delivered to upper layer
Packet 5 removed from buffer
Packet 5 delivered to upper layer
Packet 6 removed from buffer
Packet 6 delivered to upper layer
Packet 7 removed from buffer
Packet 7 delivered to upper layer
Packet 8 removed from buffer
Packet 8 delivered to upper layer
Packet 9 removed from buffer
Packet 9 delivered to upper layer
Packet 10 removed from buffer
Packet 10 delivered to upper layer
Packet 11 removed from buffer
Packet 11 delivered to upper layer
Receiver Buffer: EMPTY


All packets received successfully.
```

### Output ko step-by-step samjho

| Time | Kya hua | Calculation |
|---|---|---|
| 0 se 10 | Packet 1 se 11 ek-ek second ke gap pe bheje gaye | Har packet `tt = 1` lagata hai, aur window 11 hai to saare ek saath nikal jaate hain |
| 6.00 (receiver) | Packet 1 receiver pe pahuncha | `0 + tt + tp = 0 + 1 + 5 = 6` |
| 11.00 | ACK 1 sender ko mila, window 1 se 2 pe slide | `0 + tt + 2tp = 0 + 1 + 10 = 11` |
| 12.00 | ACK 2 mila, window 2 se 3 pe slide | `1 + 1 + 10 = 12` |
| 8.00 (receiver) | Packet 3 receiver pe aaya, lekin `count == 3` hone se **lost** | Isliye ACK 3 kabhi nahi gaya |
| 13.50 | **Packet 3 ka TIMEOUT** | `deadline = 2 + 11.5 = 13.5` |
| 13.50 | Sirf packet 3 dobara bheja gaya | Naya deadline `13.5 + 11.5 = 25.0` |
| 14 se 21 | ACK 4 se 11 aaye lekin **window slide nahi hui** (`base` 3 pe hi hai) | Selective Repeat ka asli behavior: packets 4 se 11 sender ne acknowledged mark kiye, par packet 3 ke bina window aage nahi badhti |
| 19.50 (receiver) | Retransmitted packet 3 pahuncha | `13.5 + 1 + 5 = 19.5` |
| 19.50 (receiver) | Packet 3 ke saath buffer ke 4 se 11 sab in-order deliver ho gaye | Buffer flush loop |
| 24.50 | ACK 3 sender ko mila, window **3 se seedha 12** pe slide | `13.5 + 1 + 10 = 24.5` |
| End | **Total time = 24.50 seconds** | Last ACK aane ka time |

---

## 7. Example 2 – Chhota Example (Dusra Test)

### Input

```
Enter Transmission Time: 2
Enter Propagation Time: 3
Enter loss interval: 2
```

### Calculation

- `alpha = 3 / 2 = 1.5`
- `total = 1 + (int)(2 × 1.5) = 1 + 3 = 4`
- `2 × 4 = 8`, aur `2^3 = 8 >= 8`, to `bits = 3`, `range = 8`, `window = 4`
- ACK round trip = `2 + 2×3 = 8`
- `RTO = 8.5`
- `loss = 2` – har **2nd** in-order packet lose hoga, yaani packet 2

### Transmitter output

```
====== SELECTIVE REPEAT PARAMETERS ======
Alpha: 1.50 | Total Packets: 4
Sequence Bits: 3 | Range: 8 | Window: 4
Retransmission TO: 8.50 seconds
=========================================

Timer: 0.00 | Sent Packet 1 | Deadline: 8.50
Timer: 2.00 | Sent Packet 2 | Deadline: 10.50
Timer: 4.00 | Sent Packet 3 | Deadline: 12.50
Timer: 6.00 | Sent Packet 4 | Deadline: 14.50
Timer: 8.00 | ACK 1 received
Timer: 8.00 | Window slides: base 1 -> 2

Timer: 10.50 | TIMEOUT Packet 2
Timer: 10.50 | Retransmitted Packet 2 | Deadline: 19.00
Timer: 12.00 | ACK 3 received
Timer: 14.00 | ACK 4 received
Timer: 18.50 | ACK 2 received
Timer: 18.50 | Window slides: base 2 -> 5

All packets transmitted successfully.
Total elapsed time: 18.50 seconds
```

### Receiver output

```
Receiver Started (Selective Repeat)
Total Packets: 4 | Window: 4

Timer: 5.00 | Packet 1 arrives
ACK 1 sent
Packet 1 delivered to upper layer
Receiver Buffer: EMPTY

Timer: 7.00 | Packet 2 arrives
Packet 2 LOST (simulated)
Receiver Buffer: EMPTY

Timer: 9.00 | Packet 3 arrives
Packet 3 received out of order
Packet 3 added to buffer
ACK 3 sent
Receiver Buffer: [3] 

Timer: 11.00 | Packet 4 arrives
Packet 4 received out of order
Packet 4 added to buffer
ACK 4 sent
Receiver Buffer: [3] [4] 

Timer: 15.50 | Packet 2 arrives
Packet 2 recovered after loss
ACK 2 sent
Packet 2 delivered to upper layer
Packet 3 removed from buffer
Packet 3 delivered to upper layer
Packet 4 removed from buffer
Packet 4 delivered to upper layer
Receiver Buffer: EMPTY


All packets received successfully.
```

### Quick verification

- Packet 1: bheja `0`, receiver pe `0 + 2 + 3 = 5` (output mein 5.00), ACK sender ko `0 + 2 + 6 = 8` (output mein 8.00)
- Packet 2 (lost): deadline `2 + 8.5 = 10.5`, wahi timeout hua. Retransmit `10.5` pe, receiver pe `10.5 + 5 = 15.5`, ACK sender ko `10.5 + 8 = 18.5`
- Total time = **18.50 s**

---

## 8. Common Doubts (Viva ke liye)

**Q1. Window size hamesha `total` ke barabar kyun aata hai?**
Kyunki sequence range `>= 2 × total` rakhi gayi hai, to `range / 2 >= total` hota hai aur `total` pe cap lag jata hai. Matlab pipe poori tarah bhar jati hai.

**Q2. Packet 3 lost hua to 4 se 11 ke ACKs kaise aaye?**
SR mein har packet ka **individual ACK** hota hai. Receiver out-of-order packets ko buffer mein rakhkar unka ACK bhej deta hai. Sirf `base` (packet 3) ACK na hone se window aage nahi badhti.

**Q3. Timeout sirf packet 3 ka kyun hua, baaki ka kyun nahi?**
Baaki packets ka `ackDue` real time hai (ACK aayega), jabki packet 3 ka `ackDue = INF` hai. Timeout sirf un packets ke liye check hota hai jinka `ackDue >= INF`.

**Q4. Real network delay kyun nahi hai?**
Dono programs localhost pe hain. Isliye delay formula se calculate hota hai (virtual clock). Isse output exact aur reproducible rehta hai.

**Q5. TCP ki jagah UDP kyun?**
SR khud reliability (ACK, timeout, retransmission) implement karta hai. TCP mein ye sab already hota hai aur packet loss dikhta hi nahi. UDP mein har datagram alag packet ki tarah jaata hai, jo SR ke concept se match karta hai.

**Q6. `loss` interval ka kya matlab hai?**
Receiver har `loss`-th in-order packet ko jaan-bujhkar drop karta hai. `loss = 3` matlab packet 3 lost, aur recovery ke baad count dobara 1 se shuru hota hai.

---

## 9. Ek Zaroori Baat

Window size ka formula (`2^bits >= 2 × total`) aapke teacher ke formula se alag ho sakta hai. Agar aapke course mein alag formula hai (jaise purane code mein tha, jisme window 4 aata tha), to `transmitter.c` mein sirf wo 5 lines badalni hain jo `bits` aur `window` calculate karti hain.
