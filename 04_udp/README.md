# UDP

UDP is a connectionless, unreliable datagram protocol — each message is sent
independently with no guarantee of delivery or ordering. Applications use
`sendto()` and `recvfrom()` instead of `send()`/`recv()`, supplying or
receiving the peer address with every call. Because there is no connection
setup, UDP has lower latency than TCP and is suitable for protocols where
occasional loss is acceptable (DNS, DHCP, streaming media).

## Relevant Book Chapters

- **Chapter 2** — The Transport Layer: TCP, UDP, and SCTP (UDP characteristics)
- **Chapter 8** — Elementary UDP Sockets (`sendto`, `recvfrom`, connected UDP sockets)

## External Resources

- [Beej's Guide – Datagram Sockets](https://beej.us/guide/bgnet/html/#datagram-sockets)
- [Linux `udp(7)` man page](https://man7.org/linux/man-pages/man7/udp.7.html)
- [Linux `sendto(2)` man page](https://man7.org/linux/man-pages/man2/sendto.2.html)

## Experiments

| File | Purpose |
|---|---|
| `client.c` | UDP client that sends a datagram and reads the reply |
| `server.c` | UDP echo server |
