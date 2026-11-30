
/* For sockaddr_in */
#include <netinet/in.h>
/* For socket functions *
#include <sys/socket.h>
/* For gethostbyname */
#include <netdb.h>

#include <unistd.h>
#include <string.h>
#include <stdio.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    const char query[] =
        "GET / HTTP/1.1\r\n"
        "Host:www.baidu.com\r\n"
        "\r\n";

    const char hostname[] = "www.baidu.com";
    struct sockaddr_in sin;
    struct hostent *h;
    h = gethostbyname(hostname);

    //  remaining 剩余多少自己没有发送
    size_t remaining = strlen(query);

    char buf[BUF_SIZE] = {0};

    int cfd;

    if (h == NULL)
    {
        fprintf(stderr, "Couldn't lookup %s: %s", hostname, hstrerror(h_errno));
        return 1;
    }

    if (h->h_addrtype != AF_INET)
    {
        fprintf(stderr, "No ipv6 support, sorry.");
        return 1;
    }

    if ((cfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket");
        return 1;
    }

    // Connect to the remote host
    sin.sin_family = AF_INET;
    sin.sin_port = htons(80);
    sin.sin_addr = *(struct in_addr *)h->h_addr;

    if (connect(cfd, (struct sockaddr *)&sin, sizeof(sin)) < 0)
    {
        perror("connect");
        close(cfd);

        return 1;
    }

    // 发送http 报文
    size_t n_written = 0;
    const char *cp = query;
    while (remaining > 0)
    {
        n_written = send(cfd, cp, remaining, 0);

        if (n_written <= 0)
        {
            return -1;
        }

        cp += n_written;
        remaining -= n_written;
    }

    // 接收响应

    for (;;)
    {
        size_t result = recv(cfd, buf, sizeof(buf), 0);
        if (result == 0) // 客户端关闭
        {
            break;
        }
        else if (result < 0)
        {
            perror("recv");
            close(cfd);
            return 1;
        }
        else
        {
            fwrite(buf, 1, result, stdout);
        }
    }


    close(cfd);

    return 0;
}