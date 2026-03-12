# I/O Multiplexing

I/O multiplexing lets a single process monitor multiple file descriptors
simultaneously, blocking until one or more become ready for reading or writing.
`select()` uses `fd_set` bitmasks and is universally portable; `poll()` uses an
array of `pollfd` structures and avoids the fixed `FD_SETSIZE` limit.
Both are essential for writing single-threaded servers that handle many clients
concurrently without the overhead of `fork()` or threads.

## Relevant Book Chapters

- **Chapter 6** — I/O Multiplexing: The `select` and `poll` Functions
- **Chapter 6** — Five I/O models (blocking, non-blocking, multiplexed, signal-driven, async)

## External Resources

- [Linux `select(2)` man page](https://man7.org/linux/man-pages/man2/select.2.html)
- [Linux `poll(2)` man page](https://man7.org/linux/man-pages/man2/poll.2.html)
- [Beej's Guide – `select()`](https://beej.us/guide/bgnet/html/#selectman)

## Experiments

| File | Purpose |
|---|---|
| `select_server.c` | TCP server using `select` to multiplex multiple clients |
| `poll_server.c` | TCP server using `poll` to multiplex multiple clients |
