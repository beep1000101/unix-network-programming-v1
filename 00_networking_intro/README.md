# Networking Intro

Conceptual background to read before starting the socket experiments.
No code lives here — just ideas.

---

## 1. The Layered Networking Model

Networks are designed in layers. Each layer has a single responsibility and
talks only to the layers directly above and below it. The classic four-layer
view used in TCP/IP looks like this:

```
+---------------------------+
|    Application Layer      |  HTTP, FTP, DNS, your program
+---------------------------+
|    Transport Layer        |  TCP, UDP  (ports, reliability)
+---------------------------+
|    Network / IP Layer     |  IP  (addressing, routing)
+---------------------------+
|    Link / Data-Link Layer |  Ethernet, Wi-Fi  (frames, MAC addresses)
+---------------------------+
```

Data travels **down** the stack on the sender and **up** the stack on the
receiver. Each layer wraps the payload from the layer above with its own
header (encapsulation), and strips that header on the way back up
(de-encapsulation).

### Relevant book chapter
- **Chapter 2** — The Transport Layer: TCP, UDP, and SCTP

---

## 2. Where Sockets Fit in the Stack

Sockets are the interface between your **application** code and the
**transport layer** inside the OS kernel. They are not a network layer
themselves — they are a programming abstraction that lets user-space
programs send and receive data without knowing the details of the layers
below.

```
  User space
  ┌────────────────────────────┐
  │   Your application (C)     │
  │   uses the socket API      │
  └────────────┬───────────────┘
               │  system calls (socket, bind, connect, send, recv …)
  ─────────────┼──────────────────────────────── kernel boundary
               │
  ┌────────────▼───────────────┐
  │   TCP / UDP (kernel)       │
  ├────────────────────────────┤
  │   IP (kernel)              │
  ├────────────────────────────┤
  │   Network driver           │
  └────────────────────────────┘
  Kernel space
```

The kernel owns the protocol machinery. Your program only needs to open a
socket, send bytes into it, and read bytes out of it.

### Relevant book chapter
- **Chapter 1** — Introduction (the OSI model and the TCP/IP stack)

---

## 3. The Client–Server Model

Almost all networked applications follow the client–server pattern:

- The **server** starts first, binds to a well-known address, and waits.
- The **client** initiates contact by connecting to the server's address.
- Once the connection is established, either side can send data.
- The server usually serves many clients; each client usually talks to one
  server at a time.

```
  Client                        Server
  ──────                        ──────
  socket()                      socket()
  connect() ──── SYN ────────►  bind()
             ◄─── SYN-ACK ────  listen()
             ──── ACK ────────► accept()  ← blocks until client arrives
                                    │
  send()  ───── data ─────────►  recv()
  recv()  ◄──── data ──────────  send()
  close() ──── FIN ────────────► close()
```

### Relevant book chapter
- **Chapter 4** — Elementary TCP Sockets

---

## 4. The Basic Socket Lifecycle

Every TCP server and client follows the same sequence of system calls.
The table below shows the call order for both sides:

```
  Server side                   Client side
  ───────────                   ───────────
  socket()       ←─ create ─→   socket()
  bind()            (server only binds to a port)
  listen()          (server only queues incoming connections)
  accept()       ←─ connect()── (client initiates)
  recv()/send()  ←─ data ─────► send()/recv()
  close()                        close()
```

Key calls:
- `socket()` — allocates a socket descriptor in the kernel.
- `bind()` — attaches a local address (IP + port) to the socket.
- `listen()` — marks the socket as passive; sets the connection backlog.
- `accept()` — blocks until a client connects; returns a *new* socket for
  that specific client.
- `connect()` — (client) triggers the TCP three-way handshake.
- `send()` / `recv()` — write and read data through the connection.
- `close()` — initiates the four-way FIN teardown.

### Relevant book chapter
- **Chapter 4** — Elementary TCP Sockets

---

## 5. TCP vs UDP

| Property | TCP | UDP |
|---|---|---|
| Connection | Yes (three-way handshake) | No (connectionless) |
| Reliability | Guaranteed delivery, retransmission | Best-effort, no retransmission |
| Ordering | Bytes arrive in order | Datagrams may arrive out of order |
| Data unit | Byte stream (no message boundaries) | Discrete datagrams |
| Overhead | Higher (headers, state, ACKs) | Lower |
| Typical use | HTTP, SSH, FTP | DNS, DHCP, VoIP, games |

**TCP** is the right default when you need all data to arrive correctly and
in order. **UDP** is the right choice when low latency matters more than
guaranteed delivery, or when the application implements its own
reliability (e.g. QUIC).

Sending data with UDP uses `sendto()` and `recvfrom()` because there is no
persistent connection — you must supply the destination address with every
send.

### Relevant book chapters
- **Chapter 2** — The Transport Layer: TCP, UDP, and SCTP
- **Chapter 8** — Elementary UDP Sockets

---

## 6. The Role of the OS Kernel in Networking

The kernel is responsible for everything below the socket API:

- **Protocol processing** — building TCP/IP headers, computing checksums,
  managing sequence numbers and acknowledgements.
- **Send and receive buffers** — when you call `send()`, data goes into a
  kernel buffer first; the kernel decides when to actually transmit it.
  `recv()` copies data from the kernel's receive buffer into your buffer.
- **Retransmission timers** — for TCP, the kernel retransmits unacknowledged
  segments automatically.
- **Connection state machine** — the kernel tracks the TCP state
  (LISTEN, SYN_SENT, ESTABLISHED, TIME_WAIT, …) for every open socket.
- **Routing and interface selection** — the kernel consults the routing table
  to decide which network interface to use and what the next-hop address is.

```
  Your program calls send(fd, buf, len, 0)
        │
        ▼
  Kernel copies buf → socket send buffer
        │
        ▼
  TCP layer: segment, sequence numbers, checksum
        │
        ▼
  IP layer: add IP header, routing decision
        │
        ▼
  Driver: DMA to NIC → wire
```

You never touch any of this directly. Understanding it helps you reason about
performance, errors, and blocking behaviour.

### Relevant book chapters
- **Chapter 2** — The Transport Layer: TCP, UDP, and SCTP
- **Chapter 3** — Sockets Introduction

---

## External Resources

- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) — the
  most accessible free introduction to socket programming in C
- [RFC 793 — Transmission Control Protocol](https://www.rfc-editor.org/rfc/rfc793) — the original TCP specification
- [RFC 768 — User Datagram Protocol](https://www.rfc-editor.org/rfc/rfc768) — the original UDP specification
- [Linux `ip(7)` man page](https://man7.org/linux/man-pages/man7/ip.7.html)
- [Linux `tcp(7)` man page](https://man7.org/linux/man-pages/man7/tcp.7.html)
- [Linux `udp(7)` man page](https://man7.org/linux/man-pages/man7/udp.7.html)
