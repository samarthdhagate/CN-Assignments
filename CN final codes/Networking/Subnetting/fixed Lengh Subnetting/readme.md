# **README – Dynamic IPv4 Fixed Length Subnetting in C**

## **1. Aim**

To write a C program to divide an IPv4 network into a user-requested number of equal-sized subnets. The program borrows enough bits to provide at least that many subnets, rounding up to the next power of 2 when necessary.

The program displays:

- Original network address.
- Number of borrowed bits and total possible subnets.
- New subnet mask.
- Number of usable hosts per subnet.
- First IP and last IP of each subnet.
- Usable IP address range of each subnet.
- Only the requested number of subnets, even when the subnet-bit count allows more.

## **2. Concept Used – Subnetting**

Subnetting is the process of dividing one large network into smaller networks called subnets.

In this program, you enter the number of subnets you need. The program borrows the smallest number of bits that can provide at least that many subnets. Since borrowing `b` bits creates `2^b` possible subnets, the possible count is rounded up to a power of 2. The program displays only the number you requested.

**Formula:**

```text
Borrowed bits = smallest b where 2^b >= required subnets
New prefix = Original prefix + Borrowed bits
Possible subnets = 2^Borrowed bits
Hosts per subnet = 2^(32 - New prefix) - 2
```

We subtract 2 because the network address and broadcast address cannot normally be assigned to individual hosts.

The new prefix must be `/30` or shorter so that at least two host bits remain for the network and broadcast addresses.

## **3. Important Variables**

| Variable           | Purpose                                         |
| ------------------ | ----------------------------------------------- |
| `octet[4]`         | Stores the four parts of the IPv4 address       |
| `prefix`           | Stores the original network prefix              |
| `required`         | Number of subnets requested by the user          |
| `borrowed_bits`    | Number of host bits needed for the requested subnets |
| `total_subnets`    | Power-of-2 subnet capacity from the borrowed bits |
| `new_prefix`       | Original prefix plus the borrowed bits           |
| `ip[32]`           | Stores the IP address in binary                 |
| `old_mask[32]`     | Stores the original subnet mask in binary       |
| `new_mask[32]`     | Stores the new subnet mask in binary            |
| `network[32]`      | Stores the original network address in binary   |
| `sub_bits[]`       | Dynamically stores the borrowed bits for a subnet |
| `first[32]`        | Stores the subnet network address               |
| `last[32]`         | Stores the subnet broadcast address             |
| `usable_first[32]` | Stores the first usable IP                      |
| `usable_last[32]`  | Stores the last usable IP                       |
| `total`            | Stores the total number of addresses per subnet |
| `s`                | Represents each displayed subnet, from 0 to `required - 1` |

## **4. Main Logic with Code Explanation**

### **Step 1: Convert decimal numbers into binary**

```
void decimal_to_bits(int num, int bits[], int start) {
    for (int i = 7; i >= 0; i--) {
        bits[start + i] = num % 2;
        num = num / 2;
    }
}
```

**Explanation:**

- Converts one decimal octet into 8 binary bits.
- Uses division by 2 and stores the remainder.
- Each octet is represented using 8 bits.

For example:

```
192 = 11000000
168 = 10101000
1   = 00000001
0   = 00000000
```

### **Step 2: Convert binary bits into decimal**

```
int bits_to_decimal(int bits[], int start) {
    int value = 0;

    for (int i = 0; i < 8; i++) {
        value = value * 2 + bits[start + i];
    }

    return value;
}
```

**Explanation:**

- Converts 8 binary bits back into a decimal number.
- Reads bits from left to right.
- Multiplies the current value by 2 and adds the next bit.

### **Step 3: Convert the complete IP address into binary**

```
void ip_to_bits(int octet[], int bits[]) {
    for (int i = 0; i < 4; i++) {
        decimal_to_bits(octet[i], bits, i * 8);
    }
}
```

**Explanation:**

- Converts all four IP octets into binary.
- Each octet contains 8 bits.
- Therefore, the complete IPv4 address contains 32 bits.

### **Step 4: Perform bitwise AND operation**

```
int and_bit(int x, int y) {
    if (x == 1 && y == 1) {
        return 1;
    }
    return 0;
}
```

**Explanation:**

This function performs a logical AND operation between two bits.

| Bit 1 | Bit 2 | Result |
| ----- | ----- | ------ |
| 0     | 0     | 0      |
| 0     | 1     | 0      |
| 1     | 0     | 0      |
| 1     | 1     | 1      |

It is used to calculate the original network address.

### **Step 5: Generate the subnet mask**

```
void make_mask(int prefix, int mask[]) {
    for (int i = 0; i < 32; i++) {
        if (i < prefix) {
            mask[i] = 1;
        } else {
            mask[i] = 0;
        }
    }
}
```

**Explanation:**

- Creates a 32-bit subnet mask.
- The first `prefix` bits are set to 1.
- The remaining bits are set to 0.

For example, `/27` means:

```
11111111.11111111.11111111.11100000
```

In decimal:

```
255.255.255.224
```

### **Step 6: Calculate the original network address**

```
ip_to_bits(octet, ip);
make_mask(prefix, old_mask);
make_mask(new_prefix, new_mask);

for (int i = 0; i < 32; i++) {
    network[i] = and_bit(ip[i], old_mask[i]);
}
```

**Explanation:**

- Converts the given IP address into binary.
- Creates the original subnet mask.
- Performs AND between the IP address and original mask.
- Stores the result in `network[]`.

The result is the original network address.

### **Step 7: Read the requested subnet count and validate the input**

```
int required;
printf("Enter required number of subnets: ");
scanf("%d", &required);
```

The program checks that the IPv4 address has four octets in the range `0` to `255`, that its prefix is in the IPv4 CIDR range `0` to `32`, and that `required` is greater than zero. It also checks that the resulting prefix does not exceed `/30`.

### **Step 8: Calculate borrowed bits and subnet capacity**

```
int borrowed_bits = 0;
int total_subnets = 1;

while (total_subnets < required && prefix + borrowed_bits < 30) {
    total_subnets *= 2;
    borrowed_bits++;
}

int new_prefix = prefix + borrowed_bits;
```

**Explanation:**

- `total_subnets` starts at 1 and doubles each time one more bit is borrowed.
- The loop stops when the capacity is at least the requested count, or when borrowing more bits would make the prefix longer than `/30`.
- If the request cannot fit within the `/30` limit, the program prints an error and exits.
- `new_prefix` is the original prefix plus the number of borrowed bits.

For example, requesting 5 subnets borrows 3 bits: 2 bits provide only 4, while 3 bits provide 8 possible subnets. The program displays 5 of those 8.

### **Step 9: Calculate the subnet mask and hosts per subnet**

```
make_mask(new_prefix, new_mask);

long long total = power_of_2(32 - new_prefix);
```

**Explanation:**

- The new prefix determines the subnet mask.
- `total` is the number of addresses in each equal-sized subnet.

The number of usable hosts per subnet is:

```
total - 2
```

### **Step 10: Generate only the requested subnet combinations**

```
for (int s = 0; s < required; s++) {
    int sub_bits[borrowed_bits > 0 ? borrowed_bits : 1];
    int temp = s;

    for (int k = borrowed_bits - 1; k >= 0; k--) {
        sub_bits[k] = temp % 2;
        temp = temp / 2;
    }
}
```

**Explanation:**

- The loop runs exactly `required` times, so extra possible subnets are not displayed.
- Each subnet number `s` is converted to binary using the calculated number of borrowed bits.
- The array size is based on `borrowed_bits`; it uses a size of 1 when no bits are borrowed, avoiding a zero-length array.
- The array is a C99 variable-length array, so compile with a C compiler that supports VLAs.

For a request of 5 subnets, 3 bits are borrowed and subnet IDs `000` through `100` are displayed. The remaining possible subnet IDs are not printed.

### **Step 11: Calculate the first and last IP of each subnet**

```
for (int i = 0; i < 32; i++) {
    if (i < prefix) {
        first[i] = network[i];
        last[i] = network[i];
    } else if (i < new_prefix) {
        first[i] = sub_bits[i - prefix];
        last[i] = sub_bits[i - prefix];
    } else {
        first[i] = 0;
        last[i] = 1;
    }
}
```

**Explanation:**

The program divides the 32 bits into three parts:

1. Original network bits remain unchanged.
2. The next `borrowed_bits` are filled using the subnet ID.
3. Remaining host bits are set to 0 for the first address and 1 for the last address.

Therefore:

- `first[]` represents the subnet network address.
- `last[]` represents the subnet broadcast address.

### **Step 12: Calculate the usable IP range**

```
usable_first[31] = 1;
usable_last[31] = 0;
```

**Explanation:**

- Changes the last bit of the network address to 1 to get the first usable IP.
- Changes the last bit of the broadcast address to 0 to get the last usable IP.

### **Step 13: Display subnet details**

```
printf("\nSubnet %d\n", s + 1);

printf("  1st IP       : ");
print_ip(first);

printf("\n  Last IP      : ");
print_ip(last);

printf("\n  Usable range : ");
print_ip(usable_first);
printf(" - ");
print_ip(usable_last);

printf("\n  Subnet mask  : ");
print_ip(new_mask);
printf("\n");
```

**Explanation:**

- Displays each subnet's network address.
- Displays its broadcast address.
- Displays the usable host range.
- Displays the new subnet mask.

## **5. Worked Example**

Let's request 5 subnets from the following network:

**Input**

```text
192.168.1.0/24
5
```

The first line is the network in `IPv4/prefix` format. The second line is the required number of subnets.

| Detail                     | Value           |
| -------------------------- | --------------- |
| Original prefix            | /24             |
| Original host bits         | 8               |
| Borrowed bits              | 3               |
| Requested subnets          | 5               |
| Total possible subnets     | 8               |
| New prefix                 | /27             |
| Remaining host bits        | 5               |
| Total addresses per subnet | 32              |
| Usable hosts per subnet    | 30              |
| New subnet mask            | 255.255.255.224 |

### **Step 1: Find the required borrowed bits**

Two borrowed bits provide only 4 subnets. Three borrowed bits provide 8, enough for the request of 5.

```text
2^2 = 4 < 5
2^3 = 8 >= 5
```

Therefore, `borrowed_bits = 3`, and the program has 8 possible subnet IDs. It displays only the 5 requested subnets.

### **Step 2: Calculate the new prefix and hosts**

```text
New prefix = 24 + 3 = /27
Addresses per subnet = 2^(32 - 27) = 32
Usable hosts per subnet = 32 - 2 = 30
```

```
/27 = 11111111.11111111.11111111.11100000

    = 255.255.255.224
```

### **Step 3: Calculate the requested subnet ranges**

Each subnet contains 32 addresses, so the subnet network addresses increase by 32.

| Subnet | Network address | Broadcast address | Usable IP range               |
| ------ | --------------- | ----------------- | ----------------------------- |
| 1      | 192.168.1.0     | 192.168.1.31      | 192.168.1.1 – 192.168.1.30    |
| 2      | 192.168.1.32    | 192.168.1.63      | 192.168.1.33 – 192.168.1.62   |
| 3      | 192.168.1.64    | 192.168.1.95      | 192.168.1.65 – 192.168.1.94   |
| 4      | 192.168.1.96    | 192.168.1.127     | 192.168.1.97 – 192.168.1.126  |
| 5      | 192.168.1.128   | 192.168.1.159     | 192.168.1.129 – 192.168.1.158 |

The other 3 possible subnets are not displayed because only 5 were requested.

## **6. Example Output**

**Input:**

```
Enter network: 192.168.1.0/24
Enter required number of subnets: 5
```

**Output:**

```
Borrowed bits      : 3
New prefix         : /27
Total possible subnets: 8

Original network: 192.168.1.0/24
New subnet mask : 255.255.255.224 (/27)
Hosts per subnet: 30

Subnet 1
  1st IP       : 192.168.1.0
  Last IP      : 192.168.1.31
  Usable range : 192.168.1.1 - 192.168.1.30
  Subnet mask  : 255.255.255.224

Subnet 2
  1st IP       : 192.168.1.32
  Last IP      : 192.168.1.63
  Usable range : 192.168.1.33 - 192.168.1.62
  Subnet mask  : 255.255.255.224

Subnet 3
  1st IP       : 192.168.1.64
  Last IP      : 192.168.1.95
  Usable range : 192.168.1.65 - 192.168.1.94
  Subnet mask  : 255.255.255.224

Subnet 4
  1st IP       : 192.168.1.96
  Last IP      : 192.168.1.127
  Usable range : 192.168.1.97 - 192.168.1.126
  Subnet mask  : 255.255.255.224

Subnet 5
  1st IP       : 192.168.1.128
  Last IP      : 192.168.1.159
  Usable range : 192.168.1.129 - 192.168.1.158
  Subnet mask  : 255.255.255.224
```

## **7. Important Functions**

| Function            | Purpose                                             |
| ------------------- | --------------------------------------------------- |
| `decimal_to_bits()` | Converts decimal octet into 8-bit binary            |
| `bits_to_decimal()` | Converts 8-bit binary into decimal                  |
| `ip_to_bits()`      | Converts the complete IP address into 32-bit binary |
| `and_bit()`         | Performs AND operation between two bits             |
| `make_mask()`       | Generates a subnet mask using the prefix            |
| `print_ip()`        | Displays binary IP address in decimal format        |
| `power_of_2()`      | Calculates the power of 2                           |

## **8. Important Viva Questions**

**1. What is subnetting?**

Subnetting is the process of dividing a large network into smaller networks called subnets.

**2. What is the purpose of borrowing bits?**

Borrowing bits from the host portion helps create multiple smaller subnets.

**3. How does the program choose how many bits to borrow?**

It keeps doubling the possible subnet count until it is greater than or equal to the requested count. For example, 5 requested subnets require 3 borrowed bits, which provide 8 possible subnets.

**4. What is the formula for the new prefix?**

New prefix = Original prefix + Number of borrowed bits.

**5. What is the formula for hosts per subnet?**

\\[ 2^{\text{Remaining host bits}}-2 \\]

**6. Why do we subtract 2?**

One address is reserved for the network ID and another for the broadcast address.

**7. What is a subnet mask?**

A subnet mask separates the network portion and host portion of an IP address.

**8. What is a broadcast address?**

It is an address used to send packets to all devices in a particular subnet.

**9. What is the use of the AND operation?**

It is used to calculate the network address from the IP address and subnet mask.

**10. What is the difference between network address and usable IP address?**

The network address identifies the subnet and cannot normally be assigned to a host. A usable IP address can be assigned to a device.

**11. What is the use of** `sub_bits[]`?

It stores the borrowed-bit pattern for the current subnet. Its size is based on the calculated borrowed-bit count.

**12. What is the subnet mask of `/27`?**

`255.255.255.224`

## **9. Quick Practical Revision**

Remember these steps:

1. Read the network address and prefix, then enter the required subnet count.
2. Validate the IPv4 octets, prefix, and requested count.
3. Borrow the fewest bits needed to provide enough possible subnets.
4. Reject a request if the new prefix would exceed `/30`.
5. Calculate the new prefix, subnet mask, and usable hosts per subnet.
6. Convert the IP address into 32-bit binary.
7. Perform AND operation to get the original network address.
8. Generate a dynamic subnet ID for each requested subnet.
9. Calculate the network, broadcast, and usable host addresses.
10. Display only the requested number of subnets.

**One-line explanation to tell mam:**

"Ma'am, this program asks for the number of required subnets, calculates how many bits to borrow, and displays the requested equal-sized subnets with their network address, broadcast address, usable IP range, and subnet mask."

## **10. Important Note About Your Code**

The program rounds the subnet capacity up to the next power of 2, but displays only the count requested. For example, requesting 5 subnets provides a capacity of 8, but the output contains only 5 subnet entries.

The program validates that:

- The input contains four IPv4 octets, each from `0` to `255`.
- The entered prefix is between `/0` and `/32`.
- The required subnet count is greater than zero.
- The calculated new prefix does not exceed `/30`.

Although `/31` and `/32` are valid IPv4 prefix lengths, this program rejects them because it needs at least two host bits to calculate usable host addresses by excluding the network and broadcast addresses. The `1st IP` and `Last IP` labels in the output refer to the subnet's network address and broadcast address, not the first and last usable host addresses.