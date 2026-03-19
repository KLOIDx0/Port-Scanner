# TCP Port Scanner

A TCP port scanner built from scratch in C++ using raw POSIX socket API. No external libraries — every socket syscall written and understood manually.

Built as part of an IoT Security learning roadmap.

---

## What It Does

- Scans a range of ports on a target IP address
- Detects three port states: OPEN, FILTERED, CLOSED
- Uses errno to distinguish between connection refused and timeout
- Shows live progress while scanning

---

## How It Works

The scanner uses the standard POSIX socket API:

1. Creates a TCP socket with `socket()`
2. Sets a 1 second timeout with `setsockopt()`
3. Fills in target address with `sockaddr_in`
4. Attempts TCP three way handshake with `connect()`
5. Reads errno to determine port state
6. Closes socket with `close()`

Port states are determined by the return value of `connect()` and errno:
```
result == 0          → OPEN     (handshake succeeded)
errno == ECONNREFUSED → CLOSED   (target sent RST)
errno == ETIMEDOUT   → FILTERED (firewall dropped packet)
```

---

## Build
```bash
g++ -o scanner scanner.cpp
```

---

## Usage
```bash
./scanner
```

Then enter:
- Target IP address
- Start port
- End port

Example:
```
Enter the target IP Address: 192.168.1.1
```

---

## Example Output
```
======== SCANNING TARGET : <192.168.1.1> ========
[OPEN]     Port 80
[OPEN]     Port 443
[FILTERED] Port 8080
======== SCAN COMPLETE ========
```

---

## What I Learned Building This

- How the POSIX socket API works at syscall level
- What a file descriptor actually is
- Why htons() is necessary — network vs host byte order
- How errno works and why it must be saved immediately after connect()
- The difference between ECONNREFUSED and ETIMEDOUT
- How TCP three way handshake maps to connect() return values

---

## Concepts Covered

| Concept | Description |
|---------|-------------|
| socket() | Creates a TCP file descriptor |
| connect() | Attempts TCP three way handshake |
| setsockopt() | Configures socket timeout |
| sockaddr_in | Address structure holding IP and port |
| htons() | Converts port to network byte order |
| inet_addr() | Converts IP string to binary |
| errno | Kernel error code explaining why connect() failed |
| close() | Releases file descriptor back to kernel |

---

## Author

**alpha-farhan**
IoT Security Roadmap — Week 1, Day 3
