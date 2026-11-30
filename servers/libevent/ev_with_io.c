#include <event2/event.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFF_SIZE 1024

void socket_read_cb(evutil_socket_t fd, short events, void *arg);
void socket_write_cb(evutil_socket_t fd, short events, void *arg);
void socket_accept_cb(evutil_socket_t fd, short events, void *arg);

// socket 创建并监听
int socket_listen(unsigned short port)
{
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0)
    {
        perror("socket listen\n");
        return -1;
    }
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listenfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in)) < 0)
    {
        perror("bind error\n");
        evutil_closesocket(listenfd);
        return -2;
    }

    if (listen(listenfd, 1024) < 0)
    {
        evutil_closesocket(listenfd);
        perror("listen error\n");
        return -2;
    }

    evutil_make_socket_nonblocking(listenfd);
    return listenfd;
}

int main(int argc, char *argv[])
{

    unsigned short port = 9999;

    if (argc > 1)
    {
        port = atoi(argv[0]);
    }
    int listenfd = socket_listen(port);

    if (listenfd < 0)
    {
        return listenfd;
    }

    printf("listen port:%d\n", port);

    struct event_base *base = event_base_new();

    // 注册读事件 用于接收连接
    struct event *ev_listen = event_new(base, listenfd, EV_READ | EV_PERSIST, socket_accept_cb, base);

    // 添加事件到epoll 
    event_add(ev_listen, NULL);

    // 时间循环死循环检测事件
    event_base_dispatch(base);

    event_del(ev_listen);
    // free event base 
    event_base_free(base);
    return 0;
}

// 新的连接到达
void socket_accept_cb(evutil_socket_t fd, short events, void *arg)
{
    struct sockaddr_in caddr;
    socklen_t len = sizeof(struct sockaddr_in);
    int clientfd = accept(fd, (struct sockaddr *)&caddr, &len);
    evutil_make_socket_nonblocking(clientfd);
    unsigned cport = ntohs(caddr.sin_port);
    char *cip = inet_ntoa(caddr.sin_addr);
    printf("%s:%d connect server\n", cip, cport);
    struct event_base *base = (struct event_base *)arg;
    // 创建 event 独享
    struct event *ev = event_new(NULL, -1, 0, NULL, NULL);
    // epoll_ctrl 添加读事件
    event_assign(ev, base, clientfd, EV_READ | EV_PERSIST, socket_read_cb, (void *)ev);
    event_add(ev, NULL);
}

// 客户端发送数据回调
void socket_read_cb(evutil_socket_t fd, short events, void *arg)
{
    struct event *ev = (struct event *)arg;
    char buf[BUFF_SIZE] = {0};
    int len = recv(fd, buf, BUFF_SIZE - 1, 0);

    if (len <= 0) // 关闭或者错误
    {
        printf("close\n");
        close(fd);
        event_free(ev);
        return;
    }

    buf[len + 1] = '\0';
    printf("recv:%s\n", buf);
    send(fd, buf, len + 1, 0);
}