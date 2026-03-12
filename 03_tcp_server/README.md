# TCP Server

A TCP server passively waits for connections by calling `bind()`, `listen()`,
and then `accept()` in a loop. Each accepted connection returns a new socket
descriptor for that specific client, while the original listening socket remains
open for further connections. A single-process iterative server handles one
client at a time; concurrent servers use `fork()` or threads to serve multiple
clients simultaneously.

## Relevant Book Chapters

- **Chapter 4** — Elementary TCP Sockets (`bind`, `listen`, `accept`)
- **Chapter 5** — TCP Client/Server Example (iterative echo server)
- **Chapter 6** — I/O Multiplexing (single-process concurrent server with `select`)

## External Resources

- [Beej's Guide – `getaddrinfo` / server setup](https://beej.us/guide/bgnet/html/#getaddrinfoprepare-to-launch)
- [Linux `listen(2)` man page](https://man7.org/linux/man-pages/man2/listen.2.html)
- [Linux `accept(2)` man page](https://man7.org/linux/man-pages/man2/accept.2.html)

## Experiments

| File | Purpose |
|---|---|
| `server.c` | Iterative TCP echo server experiment |
