#include "unp.h"


static void dump_bytes(const char *label, const void *data, size_t len)
{
    const unsigned char *bytes = data;
    size_t index;

    printf("[debug] %s (%zu bytes):", label, len);
    for (index = 0; index < len; index++)
        printf(" %02x", bytes[index]);
    printf("\n");
}


int main(int argc, char **argv){
    int sockfd, n, pton_ret;
    char recvline[MAXLINE + 1];
    char ipbuf[INET_ADDRSTRLEN];
    struct sockaddr_in servaddr;

    printf("[debug] argc=%d (program expects 2: program name + IPv4)\n", argc);

    if (argc != 2)
        err_quit("usage: <program_name>.out <ip address>");

    printf("[debug] argv[1] (input IPv4 text) = %s\n", argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        err_sys("socket error");
    printf("[debug] socket() -> fd=%d, family=AF_INET, type=SOCK_STREAM (TCP)\n", sockfd);

    dump_bytes("servaddr before bzero", &servaddr, sizeof(servaddr));

    bzero(&servaddr, sizeof(servaddr));
    dump_bytes("servaddr after bzero", &servaddr, sizeof(servaddr));
    printf("[debug] bzero(servaddr): zeroed %zu bytes\n", sizeof(servaddr));

    servaddr.sin_family = AF_INET;
    printf("[debug] servaddr.sin_family set to AF_INET (%d)\n", servaddr.sin_family);

    servaddr.sin_port = htons(13013);
    printf("[debug] servaddr.sin_port set with htons(13013) -> network order value=%u, host order=%u\n",
           (unsigned)servaddr.sin_port, (unsigned)ntohs(servaddr.sin_port));

    pton_ret = inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    if (pton_ret <= 0)
        err_quit("inet_pton error for %s", argv[1]);
    if (inet_ntop(AF_INET, &servaddr.sin_addr, ipbuf, sizeof(ipbuf)) == NULL)
        err_sys("inet_ntop error");
    printf("[debug] inet_pton converted text IP to binary; inet_ntop confirms address=%s\n", ipbuf);

    if (connect(sockfd, (SA *) &servaddr, sizeof(servaddr)) < 0)
        err_sys("connect error");
    printf("[debug] connect() success -> %s:%u\n", ipbuf, (unsigned)ntohs(servaddr.sin_port));

    while((n = read(sockfd, recvline, MAXLINE)) > 0){
        printf("[debug] read() returned %d bytes\n", n);
        recvline[n] = 0;
        if (fputs(recvline, stdout) == EOF)
            err_sys("fputs error");
    }
    if (n<0)
        err_sys("read error");

    exit(0);
}