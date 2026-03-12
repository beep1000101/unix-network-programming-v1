# TCP Client

A TCP client initiates a connection to a server by calling `connect()`, which
triggers the three-way handshake. Once connected, the client and server exchange
a reliable, ordered byte stream — the kernel handles retransmissions and flow
control transparently. A minimal client only needs `socket()`, `connect()`, and
`send()`/`recv()` to communicate with a server.

## Relevant Book Chapters

- **Chapter 4** — Elementary TCP Sockets (`connect`, `write`, `read`)
- **Chapter 5** — TCP Client/Server Example (complete echo client walkthrough)
- **Chapter 11** — Name and Address Conversions (`getaddrinfo` for portable hostname resolution)

## External Resources

- [Beej's Guide – client-server background](https://beej.us/guide/bgnet/html/#client-server-background)
- [Linux `connect(2)` man page](https://man7.org/linux/man-pages/man2/connect.2.html)

## Experiments

| File | Purpose |
|---|---|
| `client.c` | TCP echo/daytime client experiment |
