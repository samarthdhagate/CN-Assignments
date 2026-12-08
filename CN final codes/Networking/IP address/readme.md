# **README – IPv4 Address Classification in C**

## **1. Aim**

To write a C program to identify the class of an IPv4 address (Class A, B, C, D or E) and display its Network ID (NID), Host ID (HID), number of networks, number of hosts per network, Limited Broadcast Address (LBA) and Directed Broadcast Address (DBA).

## **2. Concept Used – Classful IP Addressing**

IPv4 addresses are divided into five classes based on their first octet.

| Class | First octet range | Default NID | Default HID |
| ----- | ----------------- | ----------- | ----------- |
| A     | 1–126             | 8 bits      | 24 bits     |
| B     | 128–191           | 16 bits     | 16 bits     |
| C     | 192–223           | 24 bits     | 8 bits      |
| D     | 224–239           | N/A         | N/A         |
| E     | 240–255           | N/A         | N/A         |

- **NID (Network ID):** Identifies the network.
- **HID (Host ID):** Identifies a device within the network.
- **LBA (Limited Broadcast Address):** `255.255.255.255`, used to broadcast within the local network.
- **DBA (Directed Broadcast Address):** The broadcast address of a particular classful network.

## **3. Important Variables**

| Variable     | Purpose                                          |
| ------------ | ------------------------------------------------ |
| `ip[]`       | Stores the IPv4 address                          |
| `a, b, c, d` | Store the four octets of the IP address          |
| `extra`      | Detects unwanted characters after the IP address |
| `NID`        | Number of network bits                           |
| `HID`        | Number of host bits                              |
| `class_no`   | Stores the identified IP class                   |
| `networks`   | Stores the number of networks                    |
| `hosts`      | Stores the number of hosts per network           |
| `power`      | Used to calculate powers of 2                    |
| `DBA[]`      | Stores the directed broadcast address            |

## **4. Main Logic with Code Explanation**

### **Step 1: Read the IP address**

```
printf("Enter IPv4 address: ");
scanf("%49s", ip);
```

**Explanation:**

- Accepts an IPv4 address from the user.
- Stores it in the character array `ip`.
- `%49s` limits the input length to avoid overflowing the array.

### **Step 2: Validate the IPv4 address**

```
if (sscanf(ip, "%d.%d.%d.%d%c",
           &a, &b, &c, &d, &extra) != 4 ||
    a < 0 || a > 255 ||
    b < 0 || b > 255 ||
    c < 0 || c > 255 ||
    d < 0 || d > 255) {
    printf("Invalid IP address\n");
    return 0;
}
```

**Explanation:**

- Checks whether the address contains exactly four octets.
- Checks whether each octet is between 0 and 255.
- `%c` detects unwanted characters after the fourth octet.
- If the address is invalid, the program displays an error and stops.

For example:

- `192.168.1.10` → Valid
- `192.168.1.300` → Invalid
- `192.168.1` → Invalid
- `192.168.1.10abc` → Invalid

### **Step 3: Identify Class A**

```
if (a >= 1 && a <= 126) {
    class_no = 1;
    NID = 8;
    HID = 24;

    networks = 126;

    power = 1;
    for (int i = 0; i < HID; i++)
        power = power * 2;

    hosts = power - 2;

    sprintf(DBA, "%d.255.255.255", a);
}
```

**Explanation:**

- If the first octet is between 1 and 126, the address belongs to Class A.
- NID = 8 bits and HID = 24 bits.
- Number of networks = 126.
- Number of hosts is calculated using \\(2^{24}-2\\).
- DBA is formed by keeping the first octet and setting the remaining octets to 255.

### **Step 4: Identify Class B**

```
else if (a >= 128 && a <= 191) {
    class_no = 2;
    NID = 16;
    HID = 16;

    power = 1;
    for (int i = 0; i < 14; i++)
        power = power * 2;

    networks = power;

    power = 1;
    for (int i = 0; i < HID; i++)
        power = power * 2;

    hosts = power - 2;

    sprintf(DBA, "%d.%d.255.255", a, b);
}
```

**Explanation:**

- If the first octet is between 128 and 191, it belongs to Class B.
- NID = 16 bits and HID = 16 bits.
- Number of networks = \\(2^{14}\\).
- Number of hosts per network = \\(2^{16}-2\\).
- DBA is formed by keeping the first two octets and setting the remaining two to 255.

### **Step 5: Identify Class C**

```
else if (a >= 192 && a <= 223) {
    class_no = 3;
    NID = 24;
    HID = 8;

    power = 1;
    for (int i = 0; i < 21; i++)
        power = power * 2;

    networks = power;

    power = 1;
    for (int i = 0; i < HID; i++)
        power = power * 2;

    hosts = power - 2;

    sprintf(DBA, "%d.%d.%d.255", a, b, c);
}
```

**Explanation:**

- If the first octet is between 192 and 223, it belongs to Class C.
- NID = 24 bits and HID = 8 bits.
- Number of networks = \\(2^{21}\\).
- Number of hosts per network = \\(2^8-2\\).
- DBA is formed by keeping the first three octets and setting the last octet to 255.

### **Step 6: Identify Class D and Class E**

```
else if (a >= 224 && a <= 239) {
    class_no = 4;
    NID = -1;
    HID = -1;
    networks = -1;
    hosts = -1;
    sprintf(DBA, "N/A");
}
else if (a >= 240 && a <= 255) {
    class_no = 5;
    NID = -1;
    HID = -1;
    networks = -1;
    hosts = -1;
    sprintf(DBA, "N/A");
}
```

**Explanation:**

- First octet 224–239 belongs to Class D.
- First octet 240–255 belongs to Class E.
- Both classes do not use the normal network and host division.
- Therefore, NID, HID, number of networks and number of hosts are displayed as `N/A`.

### **Step 7: Display the class**

```
printf("\nClass: %c\n",
       class_no == 1 ? 'A' :
       class_no == 2 ? 'B' :
       class_no == 3 ? 'C' :
       class_no == 4 ? 'D' : 'E');
```

**Explanation:**

The conditional operator (`?:`) checks `class_no` and displays the corresponding class alphabet.

### **Step 8: Display the final output**

```
if (class_no <= 3) {
    printf("NID: %d\n", NID);
    printf("HID: %d\n", HID);
    printf("No of networks: %lld\n", networks);
    printf("No of hosts/network: %lld\n", hosts);
}
else {
    printf("NID: N/A\n");
    printf("HID: N/A\n");
    printf("No of networks: N/A\n");
    printf("No of hosts/network: N/A\n");
}

printf("LBA: 255.255.255.255\n");
printf("DBA: %s\n", DBA);
```

**Explanation:**

- Displays NID, HID, networks and hosts for Class A, B and C.
- Displays `N/A` for these fields for Class D and E.
- Displays the LBA and DBA.

## **5. Important Formulas**

| Class | Number of networks | Hosts per network |
| ----- | ------------------ | ----------------- |
| A     | 126                | \\(2^{24}-2\\)    |
| B     | \\(2^{14}\\)       | \\(2^{16}-2\\)    |
| C     | \\(2^{21}\\)       | \\(2^8-2\\)       |

**Why do we subtract 2 when calculating hosts?**

Because two addresses are reserved:

1. Network address.
2. Broadcast address.

Calculated values:

| Class | Networks  | Hosts per network |
| ----- | --------- | ----------------- |
| A     | 126       | 16,777,214        |
| B     | 16,384    | 65,534            |
| C     | 2,097,152 | 254               |

## **6. Worked Examples**

### **Example 1: Class A**

**Input:**

```
Enter IPv4 address: 10.20.30.40
```

**Expected output:**

```
Class: A
NID: 8
HID: 24
No of networks: 126
No of hosts/network: 16777214
LBA: 255.255.255.255
DBA: 10.255.255.255
```

**Explanation:**

- First octet = 10.
- 10 belongs to the range 1–126.
- Therefore, it is Class A.
- NID = 8 and HID = 24.
- DBA = `10.255.255.255`.

### **Example 2: Class B**

**Input:**

```
Enter IPv4 address: 172.16.5.10
```

**Expected output:**

```
Class: B
NID: 16
HID: 16
No of networks: 16384
No of hosts/network: 65534
LBA: 255.255.255.255
DBA: 172.16.255.255
```

**Explanation:**

- First octet = 172.
- 172 belongs to the range 128–191.
- Therefore, it is Class B.
- NID = 16 and HID = 16.
- DBA = `172.16.255.255`.

### **Example 3: Class C**

**Input:**

```
Enter IPv4 address: 192.168.1.10
```

**Expected output:**

```
Class: C
NID: 24
HID: 8
No of networks: 2097152
No of hosts/network: 254
LBA: 255.255.255.255
DBA: 192.168.1.255
```

**Explanation:**

- First octet = 192.
- 192 belongs to the range 192–223.
- Therefore, it is Class C.
- NID = 24 and HID = 8.
- DBA = `192.168.1.255`.

### **Example 4: Class D**

**Input:**

```
Enter IPv4 address: 230.10.20.30
```

**Expected output:**

```
Class: D
NID: N/A
HID: N/A
No of networks: N/A
No of hosts/network: N/A
LBA: 255.255.255.255
DBA: N/A
```

### **Example 5: Class E**

**Input:**

```
Enter IPv4 address: 245.10.20.30
```

**Expected output:**

```
Class: E
NID: N/A
HID: N/A
No of networks: N/A
No of hosts/network: N/A
LBA: 255.255.255.255
DBA: N/A
```

## **7. Important Functions**

| Function    | Purpose                                |
| ----------- | -------------------------------------- |
| `scanf()`   | Reads the IP address                   |
| `sscanf()`  | Extracts and validates the four octets |
| `sprintf()` | Creates the directed broadcast address |
| `printf()`  | Displays the result                    |

## **8. Important Viva Questions**

**1. What is an IPv4 address?**

An IPv4 address is a 32-bit logical address used to identify a device on a network.

**2. How many bits are there in an IPv4 address?**

32 bits, divided into four octets of 8 bits each.

**3. How many classes are there in classful addressing?**

There are five classes: A, B, C, D and E.

**4. How do you identify the class of an IP address?**

By checking its first octet.

**5. What is NID?**

Network ID identifies the network to which a device belongs.

**6. What is HID?**

Host ID identifies a particular device within a network.

**7. What is LBA?**

Limited Broadcast Address is `255.255.255.255`. It is used to broadcast within the local network.

**8. What is DBA?**

Directed Broadcast Address is used to send a packet to all devices in a particular network.

**9. Why do we subtract 2 when calculating hosts?**

Because the network address and broadcast address cannot normally be assigned to individual hosts.

**10. What is the use of Class D?**

Class D is used for multicast communication.

**11. What is the use of Class E?**

Class E is reserved for experimental and research purposes.

**12. What is the default subnet mask of Class A, B and C?**

| Class | Default subnet mask |
| ----- | ------------------- |
| A     | 255.0.0.0           |
| B     | 255.255.0.0         |
| C     | 255.255.255.0       |

## **9. Quick Practical Revision**

Remember these steps:

1. Read the IPv4 address.
2. Validate all four octets.
3. Check the first octet.
4. Identify the IP class.
5. Calculate NID and HID.
6. Calculate the number of networks and hosts.
7. Generate the DBA.
8. Display LBA and all results.

**One-line explanation to tell mam:**

"Ma'am, this program accepts an IPv4 address, validates it, identifies its class using the first octet, calculates the network and host bits, finds the number of networks and hosts, and displays the broadcast addresses."

## **10. Important Note About This Code**

This program follows traditional **classful IPv4 addressing**. It does not calculate subnet information using CIDR or custom subnet masks.

Also, the program accepts some special-use addresses as Class A, B or C based only on the first octet. For example, `127.x.x.x` is not a normal Class A host address; it is reserved for loopback. For your practical, follow the classification logic implemented in your code.