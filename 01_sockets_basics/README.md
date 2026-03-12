# Sockets Basics

A socket is an endpoint for communication between two processes, identified by
an IP address and a port number. The kernel provides the socket API through a
small set of system calls: `socket()`, `bind()`, `connect()`, `listen()`,
`accept()`, `send()`/`recv()`, and `close()`. Understanding these calls and
the address structures (`sockaddr_in`, `sockaddr_in6`) they use is the
foundation for all network programming.

## Relevant Book Chapters

- **Chapter 2** – The Transport Layer: TCP, UDP, and SCTP
- **Chapter 3** – Sockets Introduction (address structures, byte-order functions)
- **Chapter 4** – Elementary TCP Sockets (`socket`, `bind`, `connect`, `listen`, `accept`)

## External Resources

- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) — accessible intro to the socket API
- [Linux `socket(7)` man page](https://man7.org/linux/man-pages/man7/socket.7.html)
- [Linux `ip(7)` man page](https://man7.org/linux/man-pages/man7/ip.7.html)

## Experiments

| File | Purpose |
|---|---|
| `socket_basics.c` | Scratch file for exploring socket creation and address structures |
