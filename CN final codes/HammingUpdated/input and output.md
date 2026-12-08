16. Expected output

Sender terminal

Enter binary data: 101101001011

Data bits = 12
Parity bits = 5
Total bits = 17

After shifting data (parity slots = 0):
Position : 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1
Hamming  : 1 0 0 1 1 0 1 0 0 0 1 0 1 0 1 0 0

Final Hamming Code:
Position : 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1
Hamming  : 1 1 0 1 1 0 1 0 0 1 1 0 1 0 1 0 0

Final Hamming code = 11011010011010100

Enter bit position to alter (0 for no error): 6

Bit at position 6 altered.
Hamming code after alteration = 11011010011110100

Hamming code sent through UDP.



Receiver terminal

Receiver waiting for Hamming code...

Hamming code received = 11011010011110100

Received Hamming Code:
Position : 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1
Hamming  : 1 1 0 1 1 0 1 0 0 1 1 1 1 0 1 0 0

P1 check = 0
P2 check = 1
P4 check = 1
P8 check = 0
P16 check = 0

altered_bit = 6

Error detected at position 6.
Bit corrected.

Position : 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1
Hamming  : 1 1 0 1 1 0 1 0 0 1 1 0 1 0 1 0 0

Original Data = 101101001011