Use this input to demonstrate your VLSM program in your practical. It is a good example because it has 4 subnets with different host requirements, so it demonstrates the actual purpose of VLSM.

## **1. Input to enter in your program**

**Copy this input**

&#x20;Copy

```
192.168.1.0/24
4
100
50
20
10
```

Enter the values in this order:

| Input            | Meaning            |
| ---------------- | ------------------ |
| `192.168.1.0/24` | Parent network     |
| `4`              | Number of subnets  |
| `100`            | Hosts for Subnet 1 |
| `50`             | Hosts for Subnet 2 |
| `20`             | Hosts for Subnet 3 |
| `10`             | Hosts for Subnet 4 |

## **2. Expected output**

Your program will display:

```
Enter Network (IP/CIDR): 192.168.1.0/24
Enter number of subnets: 4
Enter hosts for Subnet 1: 100
Enter hosts for Subnet 2: 50
Enter hosts for Subnet 3: 20
Enter hosts for Subnet 4: 10

========== STEP-BY-STEP SOLUTION ==========

--- Subnet 1 ---
Required hosts       : 100
Hosts + 2            : 102
Next power of 2      : 128
Host bits            : 7
CIDR                 : /25
Subnet Mask          : 255.255.255.128
Block Size           : 128
Network ID           : 192.168.1.0
First Host           : 192.168.1.1
Last Host            : 192.168.1.126
Broadcast            : 192.168.1.127


--- Subnet 2 ---
Required hosts       : 50
Hosts + 2            : 52
Next power of 2      : 64
Host bits            : 6
CIDR                 : /26
Subnet Mask          : 255.255.255.192
Block Size           : 64
Network ID           : 192.168.1.128
First Host           : 192.168.1.129
Last Host            : 192.168.1.190
Broadcast            : 192.168.1.191


--- Subnet 3 ---
Required hosts       : 20
Hosts + 2            : 22
Next power of 2      : 32
Host bits            : 5
CIDR                 : /27
Subnet Mask          : 255.255.255.224
Block Size           : 32
Network ID           : 192.168.1.192
First Host           : 192.168.1.193
Last Host            : 192.168.1.222
Broadcast            : 192.168.1.223


--- Subnet 4 ---
Required hosts       : 10
Hosts + 2            : 12
Next power of 2      : 16
Host bits            : 4
CIDR                 : /28
Subnet Mask          : 255.255.255.240
Block Size           : 16
Network ID           : 192.168.1.224
First Host           : 192.168.1.225
Last Host            : 192.168.1.238
Broadcast            : 192.168.1.239


========== FINAL VLSM TABLE ==========

Subnet   Network ID         First Host         Last Host          Broadcast          CIDR
1        192.168.1.0         192.168.1.1        192.168.1.126      192.168.1.127      /25
2        192.168.1.128       192.168.1.129      192.168.1.190      192.168.1.191      /26
3        192.168.1.192       192.168.1.193      192.168.1.222      192.168.1.223      /27
4        192.168.1.224       192.168.1.225      192.168.1.238      192.168.1.239      /28
```

## **3. What to explain while demonstrating**

**Point 1: Different subnet sizes**

We entered 100, 50, 20 and 10 hosts. Therefore, the program calculates different CIDR values: `/25`, `/26`, `/27` and `/28`.

**Point 2: Largest subnet first**

The program sorts the requirements in descending order before allocating addresses.

**Point 3: Address allocation**

The first subnet starts at `192.168.1.0`. The next subnet starts after the previous subnet's broadcast address, with proper block alignment.

**Point 4: Final table**

The final table displays Network ID, First Host, Last Host, Broadcast and CIDR for every subnet.

## **4. One more input to test whether your program detects insufficient space**

Try this separately:

```
192.168.1.0/24
3
100
100
100
```

Expected result:

```
ERROR: Not enough network space!
```

Why? Each subnet requires 128 addresses, so three subnets need 384 addresses, but the parent `/24` network contains only 256 addresses.

**My suggestion:** Use the first example for your actual demonstration. It successfully shows all the important features of your VLSM program.