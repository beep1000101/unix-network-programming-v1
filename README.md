# unix-network-programming-v1

A personal learning sandbox inspired by:

**"UNIX Network Programming, Volume 1: The Sockets Networking API"**
by W. Richard Stevens, Bill Fenner, Andrew M. Rudoff
([Goodreads](https://www.goodreads.com/book/show/239240.UNIX_Network_Programming_Volume_1))

## Goal

This repository is a structured playground for experimenting with fundamental
networking and socket concepts. The focus is on building practical intuition
about how TCP/IP networks work — not on reproducing the book chapter by chapter.

All code in this repository consists of personal implementations of ideas from
the book, written in C.

## Focus Areas

- How sockets are created, bound, and connected
- TCP client/server communication patterns
- UDP datagram exchange
- I/O multiplexing with `select` and `poll`

## Directory Structure

| Directory | Topic |
|---|---|
| [`00_networking_intro/`](00_networking_intro/) | Conceptual background (no code) |
| [`01_sockets_basics/`](01_sockets_basics/) | Socket API fundamentals |
| [`02_tcp_client/`](02_tcp_client/) | TCP client patterns |
| [`03_tcp_server/`](03_tcp_server/) | TCP server patterns |
| [`04_udp/`](04_udp/) | UDP datagram communication |
| [`05_io_multiplexing/`](05_io_multiplexing/) | I/O multiplexing with select/poll |

## Notes

- Each directory contains a short README summarising the concept and pointing
  to relevant book chapters and external resources.
- Placeholder `.c` files mark where experiments will be written.
- Build artifacts (`.o`, `.out`, executables) are excluded via `.gitignore`.
