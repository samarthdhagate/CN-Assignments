Let's take the following example:

- **12-bit Data:** `110101101011`
- **5-bit Key:** `10011`
- **Key length:** 5
- **n = Key length - 1 = 4**

We will see the complete output of both the **Transmitter and Receiver**, following your exact code.

## **1. Transmitter Output**

Run transmitter after starting receiver

**Input:**

```
Enter Data: 110101101011
Enter Key: 10011
```

**Step 1: Append 4 zeros to the data**

Original Data = `110101101011`

New Data = `1101011010110000`

**Step 2: Perform XOR division**

Your code will print:

```
New Data = 1101011010110000

XOR starting at position 0
After XOR = 0100111010110000

XOR starting at position 1
After XOR = 0000001010110000

XOR starting at position 6
After XOR = 0000000011010000

XOR starting at position 8
After XOR = 0000000001001000

XOR starting at position 9
After XOR = 0000000000000100
```

**Step 3: Extract the remainder**

The last 4 bits are the remainder.

```
Remainder = 0100
```

**Step 4: Append remainder to original data**

Original Data = `110101101011`

Remainder = `0100`

Final Data = `1101011010110100`

**Complete Transmitter Output:**

```
Enter Data: 110101101011
Enter Key: 10011

New Data = 1101011010110000

XOR starting at position 0
After XOR = 0100111010110000

XOR starting at position 1
After XOR = 0000001010110000

XOR starting at position 6
After XOR = 0000000011010000

XOR starting at position 8
After XOR = 0000000001001000

XOR starting at position 9
After XOR = 0000000000000100

Remainder = 0100
Final Data = 1101011010110100

Key = 10011
Final Data = 1101011010110100
```

## **2. Receiver Output**

The receiver gets the following information through UDP:

- Key = `10011`
- Final Data = `1101011010110100`

It performs XOR division again to check whether the remainder is zero.

**Complete Receiver Output:**

```
UDP Receiver waiting for data...

Data received from Transmitter.

Received Data = 1101011010110100
Key = 10011
n = 4

After Division = 0000000000000000

All final 4 bits are 0.
Data Accepted - No Error Detected
```

## **3. Important calculations for viva**

| Term                   | Value              |
| ---------------------- | ------------------ |
| Original Data          | `110101101011`     |
| Data length            | 12 bits            |
| Key                    | `10011`            |
| Key length             | 5 bits             |
| n                      | 5 - 1 = 4          |
| Appended zeros         | `0000`             |
| Remainder              | `0100`             |
| Final transmitted data | `1101011010110100` |
| Receiver remainder     | `0000`             |

## **4. What should you remember?**

1. **Why append 4 zeros?** Because the key has 5 bits, so we append 5 - 1 = 4 zeros.
2. **Why do we perform XOR?** XOR is used for binary division in CRC.
3. **Why send the key along with final data?** So the receiver can perform the same division.
4. **What does a zero remainder mean?** No error is detected.
5. **What happens if the remainder is non-zero?** The receiver prints `Data Rejected - Error Detected`.



Expected result

&#x20;Both programs should show successful transmission and acceptance because the receiver gets the original CRC-generated data without corruption.
