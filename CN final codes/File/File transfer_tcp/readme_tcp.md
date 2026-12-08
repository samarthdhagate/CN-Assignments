# TCP File Transfer Using C Socket Programming

## 1. Introduction

This project implements a **File Transfer System using TCP Socket Programming in C**.

It allows a sender to transfer different types of files to a receiver over a network using TCP.

The sender can select one of the following file types:
- Text File (.txt)
- Audio File (.mp3)
- Video File (.mp4)

The receiver accepts the connection, identifies the file type, receives the file data, and saves it with the appropriate filename.

The project uses TCP because it provides reliable, connection-oriented communication and ensures data is delivered in the correct order.

## 2. Technologies Used

- Programming Language: C
- Protocol: TCP (Transmission Control Protocol)
- Socket Type: SOCK_STREAM
- IP Address: 127.0.0.1 (Localhost)
- Port Number: 8080
- Buffer Size: 1024 bytes
- Operating System: Linux

## 3. Basic Theory of File Transfer

File transfer means sending data from one computer or process to another over a network.

In C, file transfer can be implemented using **file handling functions and socket programming functions**.

### How File Transfer Works

1. The sender opens the file using `fopen()`.
2. The sender reads file data using `fread()`.
3. The data is stored temporarily in a buffer.
4. The sender transmits the buffer using `send()`.
5. The receiver accepts the connection and receives data using `recv()`.
6. The receiver writes the received data into a new file using `fwrite()`.
7. After the complete transfer, both sides close their files and sockets.

### Why TCP is Used?

TCP is used because:
- It provides reliable data transmission.
- It maintains the order of transmitted bytes.
- It detects transmission errors and retransmits lost data.
- It establishes a connection before communication.

**Important:** TCP is a byte-stream protocol. It does not automatically identify file boundaries. In this project, the sender indicates the end of file transmission using `shutdown(sock, SHUT_WR)`.

## 4. Sender (Client) Program

The sender program connects to the receiver, allows the user to select a file type, opens the selected file, and transfers its contents to the receiver.

### Important Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a TCP socket. |
| `connect()` | Connects the sender to the receiver. |
| `inet_addr()` | Converts the IP address into network format. |
| `htons()` | Converts the port number into network byte order. |
| `scanf()` | Accepts the file type choice. |
| `strcpy()` | Copies the selected filename into a character array. |
| `fopen()` | Opens the file in binary reading mode. |
| `fread()` | Reads file contents into a buffer. |
| `send()` | Sends file data to the receiver. |
| `ferror()` | Checks whether an error occurred while reading the file. |
| `shutdown()` | Indicates that the sender has finished sending data. |
| `close()` | Closes the socket. |

### Working of Sender Code

**Step 1: Create Socket**

```c
sock = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket for communication.

- `AF_INET`: Uses IPv4.
- `SOCK_STREAM`: Uses TCP.
- `0`: Selects the default protocol.

**Step 2: Configure Server Address**

```c
server.sin_family = AF_INET;
server.sin_port = htons(PORT);
server.sin_addr.s_addr = inet_addr("127.0.0.1");
```

Specifies the receiver's IP address and port number.

**Step 3: Connect to Receiver**

```c
connect(sock, (struct sockaddr *)&server,
        sizeof(server));
```

Establishes a TCP connection with the receiver.

**Step 4: Select File Type**

The user selects text, audio, or video using a switch statement.

```c
switch (choice) {
    case 1:
        strcpy(filename, "text.txt");
        break;
    case 2:
        strcpy(filename, "audio.mp3");
        break;
    case 3:
        strcpy(filename, "video.mp4");
        break;
}
```

**Why use `strcpy()`?**

`strcpy()` copies a string from one character array to another.

Here, it copies the selected filename into the `filename` variable so that it can be used to open the file.

**Step 5: Open File**

```c
fp = fopen(filename, "rb");
```

Opens the selected file in binary read mode.

- `fp`: File pointer used to access the file.
- `fopen()`: Opens a file.
- `filename`: Name of the file to open.
- `"rb"`: Read binary mode.

**Why use `"rb"`?**

- `r` means read mode.
- `b` means binary mode.

Binary mode is used because the project transfers different file types, including MP3 and MP4 files.

It reads the file as raw bytes without text conversion.

If the file does not exist or cannot be opened, `fopen()` returns `NULL`.

**Step 6: Send File Type**

```c
char type = (char)choice;
send(sock, &type, 1, 0);
```

Sends the selected file type as one byte to the receiver.

The receiver uses this information to decide the output filename.

**Step 7: Read and Send File Data**

```c
while ((n = fread(buffer, 1, SIZE, fp)) > 0) {
    int sent = 0;

    while (sent < n) {
        int bytes = send(sock, buffer + sent,
                         n - sent, 0);
        sent += bytes;
    }
}
```

- `fread()` reads file data in chunks of 1024 bytes.
- The data is stored in the buffer.
- `send()` transmits the data to the receiver.
- The inner loop ensures that all bytes in the current chunk are sent, even if one `send()` call sends only part of it.

**Step 8: Finish Transfer**

```c
shutdown(sock, SHUT_WR);
close(sock);
```

`shutdown()` disables further sending from the sender side.

`SHUT_WR` indicates that no more data will be sent. The receiver can detect the end of the file when `recv()` returns 0.

Finally, `close()` closes the socket.

---

## 5. Receiver (Server) Program

The receiver program waits for a sender connection, receives the selected file type, creates an output file, and saves the received data.

### Important Functions Used

| Function | Purpose |
|---|---|
| `socket()` | Creates a TCP socket. |
| `setsockopt()` | Allows socket options to be configured. |
| `bind()` | Assigns the server IP address and port. |
| `listen()` | Waits for incoming connections. |
| `accept()` | Accepts the sender connection. |
| `recv()` | Receives file data from the sender. |
| `strcpy()` | Copies the output filename into a character array. |
| `fopen()` | Opens or creates the destination file. |
| `fwrite()` | Writes received data into the file. |
| `perror()` | Displays an error message. |
| `fclose()` | Closes the file. |
| `close()` | Closes the sockets. |

### Working of Receiver Code

**Step 1: Create Socket**

```c
server_sock = socket(AF_INET, SOCK_STREAM, 0);
```

Creates a TCP socket for the receiver.

**Step 2: Set Socket Option**

```c
int opt = 1;
setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR,
           &opt, sizeof(opt));
```

Allows the server to reuse its local address and port more easily after restarting.

**Step 3: Configure Address and Bind**

```c
server.sin_family = AF_INET;
server.sin_port = htons(PORT);
server.sin_addr.s_addr = INADDR_ANY;

bind(server_sock, (struct sockaddr *)&server,
     sizeof(server));
```

Configures the server to accept connections on port 8080 through available network interfaces.

`bind()` associates the socket with the specified address and port.

**Step 4: Listen for Sender**

```c
listen(server_sock, 5);
```

Places the server in listening mode.

The value 5 represents the maximum pending connection queue size.

**Step 5: Accept Connection**

```c
client_sock = accept(server_sock,
                     (struct sockaddr *)&client,
                     &client_len);
```

Accepts the incoming sender connection.

It returns a new socket descriptor called `client_sock`, which is used for communication with the sender.

**Step 6: Receive File Type**

```c
n = recv(client_sock, &type, 1, MSG_WAITALL);
```

Receives one byte containing the selected file type.

`MSG_WAITALL` requests that the function wait until the requested amount of data is received, unless an error or connection closure occurs.

**Step 7: Select Output Filename**

```c
switch (type) {
    case 1:
        strcpy(filename, "received.txt");
        break;
    case 2:
        strcpy(filename, "received.mp3");
        break;
    case 3:
        strcpy(filename, "received.mp4");
        break;
}
```

Based on the received file type, the receiver selects the appropriate output filename.

`strcpy()` copies the filename into the filename character array.

**Step 8: Open Destination File**

```c
fp = fopen(filename, "wb");
```

Opens or creates the destination file in binary write mode.

- `w` means write mode.
- `b` means binary mode.

If the file does not exist, it is created. If it already exists, its previous contents are overwritten.

**Step 9: Receive and Write File Data**

```c
while ((n = recv(client_sock, buffer, SIZE, 0)) > 0) {
    fwrite(buffer, 1, n, fp);
}
```

- `recv()` receives data from the sender.
- The received data is stored in the buffer.
- `fwrite()` writes the received bytes into the destination file.
- The loop continues until `recv()` returns 0, indicating that the sender has finished sending data.

**Step 10: Close File and Socket**

```c
fclose(fp);
close(client_sock);
close(server_sock);
```

Closes the destination file and both sockets after receiving the complete file.

---

## 6. Important C Functions – Theory

| Function | Explanation |
|---|---|
| `fopen()` | Opens a file and returns a file pointer. |
| `fread()` | Reads data from a file into a buffer. |
| `fwrite()` | Writes data from a buffer into a file. |
| `fclose()` | Closes an opened file. |
| `strcpy()` | Copies one string into another character array. |
| `perror()` | Displays an error message based on the current system error. |
| `sprintf()` | Formats data and stores it as a string. |
| `send()` | Sends data through a connected socket. |
| `recv()` | Receives data through a connected socket. |
| `shutdown()` | Disables sending, receiving, or both directions of a socket. |
| `close()` | Closes a file descriptor or socket descriptor. |

### Difference Between File Opening Modes

| Mode | Meaning | Purpose |
|---|---|---|
| `"r"` | Read text | Reads a text file. |
| `"w"` | Write text | Creates or overwrites a text file. |
| `"a"` | Append text | Adds data at the end of a file. |
| `"rb"` | Read binary | Reads binary data such as MP3 or MP4. |
| `"wb"` | Write binary | Creates or overwrites a binary file. |

### Why Use `perror()`?

Example:

```c
if (fp == NULL) {
    perror("File opening failed");
}
```

`perror()` prints a user-defined message followed by a description of the last system error.

For example:

```text
File opening failed: No such file or directory
```

It helps identify problems such as missing files, permission issues, or socket errors.

---

## 7. Execution Steps

Keep the sender and receiver programs and the files to be transferred in the appropriate directories.

**Step 1: Compile Receiver**

```bash
gcc receiver.c -o receiver
```

**Step 2: Compile Sender**

```bash
gcc sender.c -o sender
```

**Step 3: Run Receiver**

Open the first terminal:

```bash
./receiver
```

The receiver waits for the sender.

**Step 4: Run Sender**

Open the second terminal:

```bash
./sender
```

Select the file type and transfer the file.

## 8. Sample Output

### Receiver Terminal

```text
Receiver waiting for sender...
Sender connected
File received successfully: received.txt
```

### Sender Terminal

```text
Select file type:
1. Text file
2. Audio file (MP3)
3. Video file (MP4)

Enter choice: 1

text.txt sent successfully
```

## 9. TCP File Transfer Flow

```text
           SENDER                         RECEIVER
              |                               |
              |                            socket()
              |                            bind()
              |                            listen()
              |                               |
           socket()                            |
              |                               |
           connect() ----------------------> accept()
              |                               |
          Select File                          |
              |                               |
           fopen("rb")                         |
              |                               |
          Read using                            |
           fread()                              |
              |                               |
           send() --------------------------> recv()
              |                               |
              |                         Write using
              |                           fwrite()
              |                               |
              |                         Save File
              |                               |
          shutdown() ----------------------> recv() = 0
              |                               |
           close()                         fclose()
              |                          close sockets
```

## 10. Conclusion

This project demonstrates file transfer using TCP socket programming in C. It allows the transfer of text, audio, and video files between a sender and receiver.

It provides practical understanding of TCP communication, file handling, socket programming, binary file operations, and data transmission using `send()` and `recv()`.