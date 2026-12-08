# **VLSM (Variable Length Subnet Masking) – Complete Concept + Code Explanation**


## **5. What is a subnet mask?**

A subnet mask tells us which portion of the IP address represents the network and which portion represents the host.

For example:

`/24 = 255.255.255.0`

| CIDR | Subnet Mask     |
| ---- | --------------- |
| /8   | 255.0.0.0       |
| /16  | 255.255.0.0     |
| /24  | 255.255.255.0   |
| /25  | 255.255.255.128 |
| /26  | 255.255.255.192 |
| /27  | 255.255.255.224 |
| /28  | 255.255.255.240 |
| /29  | 255.255.255.248 |
| /30  | 255.255.255.252 |

**Important:** When the CIDR increases, the number of host bits decreases, so the number of available hosts decreases.

# **PART 2: What is VLSM?**

## **1. Definition**

VLSM stands for **Variable Length Subnet Masking**.

It is a subnetting technique in which we use different subnet masks for different subnets according to their host requirements.

In simple words:

**VLSM allows us to create subnets of different sizes within one large network.**

For example, suppose we have:

`192.168.1.0/24`

And we need:

| Subnet   | Required hosts |
| -------- | -------------- |
| Subnet 1 | 100            |
| Subnet 2 | 50             |
| Subnet 3 | 20             |
| Subnet 4 | 10             |

All these subnets need different sizes.

We can allocate:

| Subnet | CIDR | Total addresses | Usable hosts |
| ------ | ---- | --------------- | ------------ |
| 1      | /25  | 128             | 126          |
| 2      | /26  | 64              | 62           |
| 3      | /27  | 32              | 30           |
| 4      | /28  | 16              | 14           |

Notice that each subnet has a different CIDR.

That is VLSM!

## **2. What is FLSM?**

FLSM stands for **Fixed Length Subnet Masking**.

In FLSM, all subnets have the same subnet mask and the same number of IP addresses, regardless of their actual host requirements.

For example:

If we divide `192.168.1.0/24` into four equal subnets:

Each subnet gets `/26`.

| Subnet | CIDR | Total addresses | Usable hosts |
| ------ | ---- | --------------- | ------------ |
| 1      | /26  | 64              | 62           |
| 2      | /26  | 64              | 62           |
| 3      | /26  | 64              | 62           |
| 4      | /26  | 64              | 62           |

All subnets have the same size.

## **3. Difference between FLSM and VLSM**

This is a very important viva question.

| FLSM                                 | VLSM                                     |
| ------------------------------------ | ---------------------------------------- |
| Fixed Length Subnet Masking          | Variable Length Subnet Masking           |
| All subnets have the same mask       | Subnets can have different masks         |
| All subnets have equal size          | Subnets can have different sizes         |
| Less flexible                        | More flexible                            |
| May waste IP addresses               | Uses IP addresses more efficiently       |
| Easier to calculate                  | Comparatively more complex               |
| Suitable when requirements are equal | Suitable when requirements are different |

**Viva answer:** FLSM allocates equal-sized subnets, whereas VLSM allocates different-sized subnets based on the number of hosts required.

## **4. Why do we use VLSM?**

Suppose:

- Subnet A needs 100 hosts.
- Subnet B needs 10 hosts.

If we use FLSM, both subnets might receive space for 126 hosts.

Subnet B wastes many addresses.

With VLSM:

- Subnet A gets `/25` (126 usable hosts).
- Subnet B gets `/28` (14 usable hosts).

Thus, VLSM reduces IP address wastage.


## **4. How to calculate CIDR from the required hosts?**

This is the most important VLSM calculation.

Suppose a subnet needs 50 hosts.

**Step 1:** Add 2 for Network ID and Broadcast.

\\[ 50+2=52 \\]

**Step 2:** Find the next power of 2 greater than or equal to 52.

\\[ 64=2^6 \\]

**Step 3:** Find host bits.

\\[ h=6 \\]

**Step 4:** Calculate CIDR.

\\[ 32-6=26 \\]

Therefore:

- CIDR = `/26`
- Total addresses = 64
- Usable hosts = 62
- Subnet mask = `255.255.255.192`

Remember this formula

\\[ \boxed{\text{CIDR}=32-\log_2(\text{Next Power of 2 of }(H+2))} \\]

In practical calculations, simply find the next power of 2 instead of using a calculator.

## **5. What is block size?**

Block size means the total number of IP addresses allocated to a subnet.

\\[ \text{Block Size}=2^h \\]

Examples:

| CIDR | Host bits | Block size |
| ---- | --------- | ---------- |
| /24  | 8         | 256        |
| /25  | 7         | 128        |
| /26  | 6         | 64         |
| /27  | 5         | 32         |
| /28  | 4         | 16         |
| /29  | 3         | 8          |
| /30  | 2         | 4          |

**Important:** Block size and usable hosts are different.

For `/26`:

- Block size = 64.
- Usable hosts = 62.

## **6. Why do we sort subnets from largest to smallest?**

In VLSM, we generally allocate the largest subnet first.

Example:

Required hosts:

`20, 100, 50, 10`

We arrange them as:

`100, 50, 20, 10`

Why?

Because larger subnets need bigger continuous address blocks. Allocating them first reduces the possibility of leaving insufficient continuous space for them later.

This is also called **descending order allocation**.

## **7. What is subnet boundary or alignment?**

A subnet must begin at a valid boundary according to its block size.

For example, a `/26` subnet has a block size of 64.

Its valid network addresses in the last octet are:

- 192.168.1.0
- 192.168.1.64
- 192.168.1.128
- 192.168.1.192

You cannot start a `/26` subnet at `192.168.1.50`.

This is called subnet boundary alignment.

Your program handles this using a mathematical formula, which we will discuss below.

# **PART 4: Understand the complete VLSM calculation with an example**

Let's take:

`192.168.1.0/24`

Required hosts:

- Subnet 1 = 100
- Subnet 2 = 50
- Subnet 3 = 20
- Subnet 4 = 10

We already know that we allocate the largest subnet first.

STEP 1 — CALCULATE SUBNET REQUIREMENTS

| Subnet | Hosts + 2 | Next power of 2 | Host bits | CIDR |
| ------ | --------- | --------------- | --------- | ---- |
| 1      | 102       | 128             | 7         | /25  |
| 2      | 52        | 64              | 6         | /26  |
| 3      | 22        | 32              | 5         | /27  |
| 4      | 12        | 16              | 4         | /28  |

STEP 2 — ALLOCATE ADDRESSES

Parent network: `192.168.1.0/24`

**Subnet 1 — 100 hosts**

/25 · 128 addresses

- Network: `192.168.1.0`
- First host: `192.168.1.1`
- Last host: `192.168.1.126`
- Broadcast: `192.168.1.127`

**Subnet 2 — 50 hosts**

/26 · 64 addresses

- Network: `192.168.1.128`
- First host: `192.168.1.129`
- Last host: `192.168.1.190`
- Broadcast: `192.168.1.191`

**Subnet 3 — 20 hosts**

/27 · 32 addresses

- Network: `192.168.1.192`
- First host: `192.168.1.193`
- Last host: `192.168.1.222`
- Broadcast: `192.168.1.223`

**Subnet 4 — 10 hosts**

/28 · 16 addresses

- Network: `192.168.1.224`
- First host: `192.168.1.225`
- Last host: `192.168.1.238`
- Broadcast: `192.168.1.239`

Notice that all subnets fit inside the original `/24` network.

The remaining addresses are from `192.168.1.240` to `192.168.1.255`.

This is exactly what your program is designed to calculate automatically.

# **PART 5: Detailed explanation of your C code**

Now let's understand your actual code. I'll explain what every important variable, function and logic does, including why it is used.

## **1. Header files**

```
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <arpa/inet.h>
```

| Header file   | Purpose                                      |
| ------------- | -------------------------------------------- |
| `stdio.h`     | For `printf()` and `scanf()`                 |
| `stdlib.h`    | For `strtol()`                               |
| `stdint.h`    | For fixed-size integer types like `uint64_t` |
| `inttypes.h`  | For format macros like `PRIu64` and `SCNu64` |
| `string.h`    | For `strchr()`                               |
| `arpa/inet.h` | For IP address conversion functions          |

**Important viva question: Why are we using&#x20;**`stdint.h`**?**

Because we need integer types with a known size. For example, `uint64_t` is an unsigned 64-bit integer.

Why `uint64_t` instead of `int`?

Because IP address calculations can involve values up to \\(2^{32}\\), and we also perform multiplication and addition while calculating block sizes. A 64-bit variable provides enough space.

## **2. Structure declaration**

```
struct Subnet {
    int id, prefix, bits;
    uint64_t hosts, block, network, broadcast;
};
```

A structure is used to store different information about one subnet together.

Think of it as a record containing all details of a subnet.

Let's understand each variable:

| Variable    | Meaning                      |
| ----------- | ---------------------------- |
| `id`        | Subnet number                |
| `prefix`    | CIDR value, like /25 or /26  |
| `bits`      | Number of host bits          |
| `hosts`     | Number of hosts required     |
| `block`     | Total IP addresses allocated |
| `network`   | Network ID                   |
| `broadcast` | Broadcast address            |

For example, if a subnet requires 50 hosts:

```
hosts = 50;
block = 64;
bits = 6;
prefix = 26;
```

The structure keeps all these values together.

**Viva: Why use a structure?**

To store all related information of a subnet in one place instead of creating separate arrays for every variable.

## **3. The printIP() function**

```
void printIP(uint64_t ip) {
    struct in_addr a;
    a.s_addr = htonl((uint32_t)ip);
    printf("%s", inet_ntoa(a));
}
```

**Purpose:** Converts a numerical IP address into the normal dotted-decimal format.

For example:

`3232235776` → `192.168.1.0`

Let's understand each line.

**Line 1:**

```
void printIP(uint64_t ip)
```

- `void` means the function does not return anything.
- `printIP` is the function name.
- `ip` is the numerical IP address passed to the function.

**Line 2:**

```
struct in_addr a;
```

Creates a structure to hold an IPv4 address in the format required by networking functions.

**Line 3:**

```
a.s_addr = htonl((uint32_t)ip);
```

This line is important.

- `(uint32_t)ip` converts the value into a 32-bit unsigned integer.
- `htonl()` converts the value from host byte order to network byte order.
- `a.s_addr` stores the converted address.

**Line 4:**

```
printf("%s", inet_ntoa(a));
```

`inet_ntoa()` converts the numerical IPv4 address into dotted-decimal format.

For example:

`192.168.1.0`

**Viva questions:**

| Function      | Meaning                            |
| ------------- | ---------------------------------- |
| `htonl()`     | Host to network long               |
| `ntohl()`     | Network to host long               |
| `inet_ntoa()` | IP address to string               |
| `inet_pton()` | String IP to binary network format |

Remember:

- `htonl` = Host to Network.
- `ntohl` = Network to Host.

## **4. Main function and variable declaration**

```
int main() {
    char input[30], *slash, *end;
    int n, parentPrefix;
```

Let's understand:

- `input[30]` stores the entered IP/CIDR.
- `slash` is a pointer used to find `/`.
- `end` is used by `strtol()` to check whether the CIDR input is valid.
- `n` stores the number of subnets.
- `parentPrefix` stores the original network's CIDR value.

Example input:

`192.168.1.0/24`

## **5. Taking the parent network**

```
printf("Enter Network (IP/CIDR): ");
scanf("%29s", input);
```

The user enters the network address along with the CIDR.

Example:

```
192.168.1.0/24
```

Why `%29s` instead of `%s`?

Because the array has 30 positions. `%29s` limits the input to 29 characters, leaving one position for the null character `'\0'`.

## **6. Finding the slash**

```
slash = strchr(input, '/');

if (!slash) {
    printf("Invalid format!\n");
    return 1;
}
```

`strchr()` finds the first occurrence of a given character in a string.

Here, it searches for `/`.

Example:

Input:

`192.168.1.0/24`

The pointer `slash` points to `/`.

If `/` is not present, it displays an error.

**Viva: What does&#x20;**`return 1`**&#x20;mean?**

It terminates the program and indicates an error.

## **7. Separating IP and CIDR**

```
*slash = '\0';
long p = strtol(slash + 1, &end, 10);
```

This is a very important part.

Originally:

`192.168.1.0/24`

After:

```
*slash = '\0';
```

The string is effectively divided into:

- `input` = `192.168.1.0`
- `slash + 1` = `24`

Why?

Because `'\0'` marks the end of a string in C.

Now:

```
long p = strtol(slash + 1, &end, 10);
```

`strtol()` converts the CIDR string into a long integer.

Parameters:

| Parameter   | Meaning                         |
| ----------- | ------------------------------- |
| `slash + 1` | Starting position of CIDR       |
| `&end`      | Stores where conversion stopped |
| `10`        | Number system is decimal        |

For example:

`"24"` becomes integer `24`.

If the input is `"24abc"`, conversion stops at `a`, so `*end` will not be `'\0'`.

This helps identify invalid CIDR input.

## **8. Validating the IP address**

```
struct in_addr addr;

if (*end || p < 0 || p > 32 ||
    inet_pton(AF_INET, input, &addr) != 1) {
    printf("Invalid network!\n");
    return 1;
}
```

This checks whether the entered network is valid.

Let's break it down:

| Condition             | Meaning                                                              |
| --------------------- | -------------------------------------------------------------------- |
| `*end`                | Checks whether extra invalid characters remain after CIDR conversion |
| `p < 0`               | CIDR cannot be negative                                              |
| `p > 32`              | IPv4 CIDR cannot exceed 32                                           |
| `inet_pton(...) != 1` | Checks whether the IP address is valid                               |

**What is&#x20;**`AF_INET`**?**

It represents IPv4 addressing.

**What does&#x20;**`inet_pton()`**&#x20;do?**

It converts a textual IP address into binary network format.

Example:

`192.168.1.0` → binary IPv4 representation.

It returns:

- `1` = Successful conversion.
- `0` = Invalid IP format.
- `-1` = Address family not supported.

## **9. Calculating parent network size and boundaries**

```
parentPrefix = (int)p;

uint64_t size = 1ULL << (32 - parentPrefix);

uint64_t start = ntohl(addr.s_addr);

uint64_t base = (start / size) * size;

uint64_t limit = base + size - 1;
```

This is one of the most important sections of your code.

Let's understand each variable.

**A. parentPrefix**

```
parentPrefix = (int)p;
```

Stores the parent network's CIDR.

For example:

`192.168.1.0/24`

So:

`parentPrefix = 24`

**B. size**

```
uint64_t size = 1ULL << (32 - parentPrefix);
```

Calculates the total number of addresses in the parent network.

The formula is:

\\[ \text{Size}=2^{32-\text{CIDR}} \\]

For `/24`:

\\[ 2^{32-24}=2^8=256 \\]

Therefore:

`size = 256`

What does `1ULL` mean?

- `1` = starting value.
- `U` = unsigned.
- `LL` = long long integer.
- `<<` = left shift operator.

Shifting 1 to the left by 8 positions gives 256.

**C. start**

```
uint64_t start = ntohl(addr.s_addr);
```

Converts the IP address from network byte order to host byte order and stores its numerical value.

**D. base**

```
uint64_t base = (start / size) * size;
```

Calculates the actual starting network boundary.

This is important because the user might enter a host address instead of the actual network address.

Example:

Suppose the user enters:

`192.168.1.50/24`

The actual parent network is:

`192.168.1.0/24`

This formula automatically finds the correct network boundary.

**E. limit**

```
uint64_t limit = base + size - 1;
```

Calculates the last address of the parent network.

For `/24`:

- Base = `192.168.1.0`
- Size = 256
- Limit = `192.168.1.255`

So the parent network range is:

`192.168.1.0 – 192.168.1.255`

## **10. Taking the number of subnets**

```
printf("Enter number of subnets: ");
scanf("%d", &n);

if (n <= 0 || n > 100) {
    printf("Invalid number of subnets!\n");
    return 1;
}
```

Takes the number of subnets from the user.

Why `n > 100`?

Because the array is declared for a maximum of 100 subnets.

```
struct Subnet s[100];
```

This creates an array capable of storing 100 subnet structures.

# **PART 6: Main VLSM calculation logic**

This is the most important part of your entire program.

## **11. Taking host requirements and calculating block size**

```
for (int i = 0; i < n; i++) {
    s[i].id = i + 1;

    printf("Enter hosts for Subnet %d: ", i + 1);

    if (scanf("%" SCNu64, &s[i].hosts) != 1 ||
        s[i].hosts == 0 || s[i].hosts > 4294967293ULL) {
        printf("Invalid host requirement!\n");
        return 1;
    }
```

This loop runs once for every subnet.

For example, if `n = 3`, it asks for host requirements of Subnet 1, Subnet 2 and Subnet 3.

`SCNu64` is a format macro used to read an unsigned 64-bit integer.

Now comes the actual VLSM calculation.

```
uint64_t required = s[i].hosts + 2;
```

Adds 2 to the required hosts.

Why?

Because we need two additional addresses:

1. Network ID.
2. Broadcast address.

Example:

If 50 hosts are required:

`required = 50 + 2 = 52`

**Next:**

```
s[i].block = 1;
s[i].bits = 0;
```

Initially:

- Block size = 1.
- Host bits = 0.

**Now the most important loop:**

```
while (s[i].block < required) {
    s[i].block *= 2;
    s[i].bits++;
}
```

This finds the next power of 2 that can accommodate the required addresses.

Let's dry-run it for 50 hosts.

Required = 52.

| Iteration | Block before | Block after | Host bits |
| --------- | ------------ | ----------- | --------- |
| 1         | 1            | 2           | 1         |
| 2         | 2            | 4           | 2         |
| 3         | 4            | 8           | 3         |
| 4         | 8            | 16          | 4         |
| 5         | 16           | 32          | 5         |
| 6         | 32           | 64          | 6         |

Now:

`block = 64`

`bits = 6`

The loop stops because 64 is greater than 52.

**Why are we multiplying by 2?**

Because IP subnet sizes must be powers of 2.

For example:

1, 2, 4, 8, 16, 32, 64, 128, 256...

**Next:**

```
s[i].prefix = 32 - s[i].bits;
```

Calculates CIDR.

For our example:

\\[ 32-6=26 \\]

Therefore, prefix = `/26`.

**Next:**

```
if (s[i].prefix < parentPrefix || s[i].prefix > 30) {
    printf("Subnet cannot fit in parent network!\n");
    return 1;
}
```

Checks whether the subnet is valid.

Two conditions:

1. Subnet prefix cannot be smaller than the parent prefix.
2. Subnet prefix cannot exceed 30 in this program.

Why cannot it be smaller than the parent prefix?

Suppose the parent is `/24`.

If the calculated subnet is `/23`, it needs more addresses than the parent network provides.

Therefore, it cannot fit.

Why is the maximum `/30`?

Because this program follows conventional IPv4 subnetting, where at least two addresses are reserved for network and broadcast.

It does not handle `/31` point-to-point subnets or `/32` single-host routes.

## **12. Sorting subnets from largest to smallest**

```
for (int i = 0; i < n - 1; i++)
    for (int j = i + 1; j < n; j++)
        if (s[i].hosts < s[j].hosts) {
            struct Subnet temp = s[i];
            s[i] = s[j];
            s[j] = temp;
        }
```

This is a sorting algorithm.

It sorts the subnets according to their required number of hosts in descending order.

Example:

Initially:

| Subnet | Hosts |
| ------ | ----- |
| 1      | 20    |
| 2      | 100   |
| 3      | 50    |

After sorting:

| Subnet | Hosts |
| ------ | ----- |
| 2      | 100   |
| 3      | 50    |
| 1      | 20    |

Notice something important:

The program swaps the complete structure, not just the host value.

```
struct Subnet temp = s[i];
s[i] = s[j];
s[j] = temp;
```

This means all related information, including the original subnet ID, is preserved.

**Viva: Which sorting technique is used?**

It is a simple nested-loop comparison and swapping technique, similar to selection sort.

**Why do we sort?**

To allocate the largest subnet first and avoid wasting continuous address space.

# **PART 7: Actual IP address allocation**

This is the most important logic for your VLSM practical.

## **13. Initializing current**

```
uint64_t current = base;
```

`current` stores the next available address from which a subnet can be allocated.

Initially, it starts from the first address of the parent network.

Example:

`current = 192.168.1.0`

## **14. Aligning the subnet boundary**

```
current = ((current + s[i].block - 1) / s[i].block) * s[i].block;
```

This is probably the most important formula in your code.

It moves `current` to the next valid subnet boundary according to the block size.

Formula:

\\[ \text{Aligned Address}= \left\lceil\frac{\text{Current}}{\text{Block Size}}\right\rceil \times \text{Block Size} \\]

Let's understand with a simple example.

Suppose:

- Current address = 192.168.1.130
- Block size = 32

The last octet is 130.

The next valid multiple of 32 is 160.

Therefore, the subnet starts at:

`192.168.1.160`

Why?

Because valid boundaries for block size 32 are:

`0, 32, 64, 96, 128, 160, 192, 224`

130 is not a valid boundary.

160 is the next valid boundary.

**Why do we need this formula?**

Because every subnet must start at a valid network boundary. Otherwise, the subnet allocation will be incorrect.

## **15. Calculating Network ID and Broadcast**

```
s[i].network = current;

s[i].broadcast = current + s[i].block - 1;
```

The current aligned address becomes the Network ID.

Broadcast address is calculated using:

\\[ \text{Broadcast}=\text{Network ID}+\text{Block Size}-1 \\]

Example:

- Network ID = `192.168.1.128`
- Block size = 64

Broadcast:

`192.168.1.128 + 63`

Result:

`192.168.1.191`

Therefore:

- Network ID = `192.168.1.128`
- Broadcast = `192.168.1.191`

## **16. Checking available network space**

```
if (s[i].broadcast > limit) {
    printf("ERROR: Not enough network space!\n");
    return 1;
}
```

Checks whether the allocated subnet exceeds the parent network's last address.

Example:

Parent network ends at:

`192.168.1.255`

Suppose the calculated subnet broadcast is:

`192.168.2.63`

This is outside the parent network.

So the program displays an error.

**Viva: What happens if there is insufficient network space?**

The program terminates and displays `ERROR: Not enough network space!`.

## **17. Moving to the next available address**

```
current = s[i].broadcast + 1;
```

After allocating a subnet, the next subnet must start after its broadcast address.

Example:

Current subnet:

- Network = `192.168.1.128`
- Broadcast = `192.168.1.191`

Next current address:

`192.168.1.192`

The loop repeats for the next subnet.

**Remember the entire allocation logic**

1. Start from the parent network's base address.
2. Align the address according to the subnet's block size.
3. Assign the aligned address as Network ID.
4. Calculate Broadcast = Network + Block − 1.
5. Check whether the broadcast exceeds the parent limit.
6. Set Current = Broadcast + 1.
7. Repeat for the next subnet.

# **PART 8: Displaying the final output**

## **18. Step-by-step solution**

```
printf("\n========== STEP-BY-STEP SOLUTION ==========\n");
```

This prints the heading.

Then:

```
for (int i = 0; i < n; i++) {
    printf("\n--- Subnet %d ---\n", s[i].id);
```

Loops through all the subnets and prints their details.

For each subnet, the program prints:

```
printf("Required hosts       : %" PRIu64 "\n", s[i].hosts);

printf("Hosts + 2            : %" PRIu64 "\n", s[i].hosts + 2);

printf("Next power of 2      : %" PRIu64 "\n", s[i].block);

printf("Host bits            : %d\n", s[i].bits);

printf("CIDR                 : /%d\n", s[i].prefix);
```

These display the calculations we performed earlier.

**What is&#x20;**`PRIu64`**?**

It is a format macro used to print an unsigned 64-bit integer.

Remember:

- `SCNu64` = Read unsigned 64-bit integer.
- `PRIu64` = Print unsigned 64-bit integer.

## **19. Calculating subnet mask**

```
uint32_t mask = s[i].prefix == 0 ? 0 :
                0xFFFFFFFFU << (32 - s[i].prefix);
```

This calculates the subnet mask using bitwise left shift.

Let's understand:

`0xFFFFFFFFU` represents 32 bits, all set to 1.

For `/24`:

```
0xFFFFFFFFU << (32 - 24)
```

We shift the bits left by 8 positions.

The resulting mask is:

`255.255.255.0`

Why do we use the ternary operator `? :`?

To handle the special case of `/0`, where shifting a 32-bit value by 32 positions would be invalid.

## **20. Printing network and host details**

```
printf("Block Size           : %" PRIu64 "\n", s[i].block);
```

Prints total allocated addresses.

```
printIP(s[i].network);
```

Prints the Network ID.

```
printIP(s[i].network + 1);
```

Prints the First Host.

```
printIP(s[i].broadcast - 1);
```

Prints the Last Host.

```
printIP(s[i].broadcast);
```

Prints the Broadcast Address.

Notice that the program uses the same `printIP()` function to convert all numerical IP addresses into readable IP format.

## **21. Final VLSM table**

```
printf("\n========== FINAL VLSM TABLE ==========\n");
```

Prints the final table heading.

```
printf("%-8s %-18s %-18s %-18s %-18s %-6s\n",
       "Subnet", "Network ID", "First Host",
       "Last Host", "Broadcast", "CIDR");
```

This prints the column names.

What does `%-8s` mean?

- `%s` = Print a string.
- `8` = Allocate 8 character positions.
- `-` = Align the text to the left.

The next loop prints the details of each subnet in tabular form.

Finally:

```
return 0;
```

Terminates the program successfully.

# **PART 9: Tricky viva questions mam can ask**

These are important questions based on both the subnetting concept and your actual code.

## **A. Basic subnetting questions**

**1. What is the difference between an IP address and a subnet mask?**

An IP address identifies a device, whereas a subnet mask identifies which part of the IP address belongs to the network and which part belongs to the host.

**2. What is the difference between Network ID and Broadcast address?**

- Network ID identifies the subnet.
- Broadcast address is used to send data to all devices in that subnet.

**3. Can we assign Network ID to a computer?**

No, because it represents the entire network.

**4. Can we assign Broadcast address to a computer?**

No, because it is reserved for broadcasting.

**5. Why do we subtract 2 from total addresses?**

Because one address is reserved for Network ID and one for Broadcast.

**6. What is CIDR?**

CIDR stands for Classless Inter-Domain Routing. It represents the network prefix using slash notation, like `/24`.

**7. What happens when CIDR increases?**

Network bits increase, host bits decrease, and the number of available host addresses decreases.

**8. What is the difference between public and private IP addresses?**

- Public IP addresses are used for communication over the internet.
- Private IP addresses are used inside private networks.

**9. What are the private IPv4 ranges?**

| Class | Private range                 |
| ----- | ----------------------------- |
| A     | 10.0.0.0 – 10.255.255.255     |
| B     | 172.16.0.0 – 172.31.255.255   |
| C     | 192.168.0.0 – 192.168.255.255 |

**10. What is a default gateway?**

It is the device, usually a router, through which a device communicates with networks outside its own subnet.

## **B. VLSM-related tricky questions**

**11. Why do we allocate the largest subnet first?**

Because larger subnets require bigger continuous address blocks. Allocating them first reduces the chances of insufficient space.

**12. Can VLSM have different subnet masks?**

Yes. That is the main feature of VLSM.

**13. Can we apply VLSM to any network?**

VLSM is supported by classless routing protocols and networks. Modern routing protocols such as OSPF and RIPv2 support it.

**14. What happens if the required hosts are not a power of 2?**

We select the next power of 2 that is greater than or equal to hosts + 2.

Example:

50 hosts → 52 addresses → 64 addresses.

**15. What is the minimum subnet size in your program?**

`/30`, which provides 4 total addresses and 2 usable host addresses.

**16. What is the difference between block size and usable hosts?**

Block size is the total number of addresses allocated, whereas usable hosts are the addresses available for devices.

**17. What is subnet boundary alignment?**

It means a subnet must start at a valid multiple of its block size.

**18. Can two subnets have the same CIDR in VLSM?**

Yes. VLSM allows different subnet sizes, but it does not require every subnet to have a different size.

**19. What happens if the parent network cannot accommodate all subnets?**

The program displays `ERROR: Not enough network space!` and terminates.

**20. Can a&#x20;**`/24`**&#x20;network accommodate four&#x20;**`/26`**&#x20;subnets?**

Yes.

Each `/26` contains 64 addresses.

\\[ 4\times64=256 \\]

A `/24` contains 256 addresses.

Therefore, all four fit exactly.

## **C. Code-specific questions**

| Question                  | Answer                                                        |
| ------------------------- | ------------------------------------------------------------- |
| Why use `struct Subnet`?  | To store all subnet details together.                         |
| Why use `uint64_t`?       | To safely store large unsigned integer values.                |
| Why use `strchr()`?       | To find the `/` character.                                    |
| Why use `strtol()`?       | To convert CIDR from string to integer.                       |
| Why use `inet_pton()`?    | To validate and convert the IP address.                       |
| Why use `ntohl()`?        | To convert network byte order to host byte order.             |
| Why use `htonl()`?        | To convert host byte order to network byte order.             |
| Why use `inet_ntoa()`?    | To display IP addresses in dotted-decimal format.             |
| Why use `1ULL`?           | To perform the calculation using an unsigned long long value. |
| What does `<<` mean?      | Left shift operator.                                          |
| What does `>>` mean?      | Right shift operator.                                         |
| Why use `s[i].hosts + 2`? | To reserve network and broadcast addresses.                   |
| Why use `block *= 2`?     | To find the next power of 2.                                  |
| Why use `32 - bits`?      | To calculate the CIDR prefix.                                 |
| Why use nested loops?     | To sort subnet requirements.                                  |
| Why use `temp`?           | To swap two complete subnet structures.                       |
| Why use `current`?        | To track the next available IP address.                       |
| Why use `limit`?          | To identify the last address of the parent network.           |
| Why use `broadcast + 1`?  | To move to the next available address.                        |
| Why use `PRIu64`?         | To print an unsigned 64-bit integer.                          |
| Why use `SCNu64`?         | To read an unsigned 64-bit integer.                           |


