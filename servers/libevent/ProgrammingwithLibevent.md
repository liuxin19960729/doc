# Programming with Libevent
## About this document
## A tiny introduction to synchronous non-blocking IO
```
阻塞IO
TCP 
conect()  返回
   1.OS 发送SYN 等待SYN+ACK 
   2.OS 发送SYN 等待足够时间或重试次数到达 放弃
``` 
### 一个简单的阻塞HTTP 客户端
[code](./block_http_client.c)

```
阻塞

gethostbyname  成功解析or 失败返回去

connect 成功连接 获取失败才会返回


recv 接收到数据 或信号 才会返回

send() 输出数据写入到内核缓冲区或信号才会返回



note: 
  如果你并发处理多个连接 由于你的调用是阻塞的所以如果另一连接数据来了 你也会阻塞 到这个操作做完才能去处理另一个侍寝



解决方式
 1. one connect on thread
  2.one connect on process


不足
1.进程创建开销非常大
2.线程虽然开销小于进程,但是如果创建线程足够多,则OS 对线程的调度和切换开销会非常大




3.将fd 设置为非阻塞
fcntl(fd, F_SETFL, O_NONBLOCK)


如果将fd设置为 O_NONBLOCK 每次fd recv or read or
connect 则 如果不能操作 则会立即返回 并且 errno 设置为 EAGAIN or EWOULDBLOCK



反例：忙轮询所有套接字


fcntl(fd, F_SETFL, O_NONBLOCK)

for(){

    for(let i=0;i<len(fds);i++){
       
       int fd=fds[i]

       int ret=recv(fd, buf, sizeof(buf), 0)

      if(ret==0){// 关闭
        close(fd)

      }else if(ret<0){
        if(errno==EAGAIN || errno==EWOULDBLOCK){
          // 由于设置了 非阻塞 所以 如果没有数据可读 会立即返回 
          continue
        }else{
            handle_error(fd, errno)
        }
      }else{
        handle_input(fd, buf, ret)
      }



    }



}


上面轮询的方式 非常低效 消耗CPU周期 每次都进行系统调用




4.我们告诉内核某些套接字fd 如果可以写 可以读 则告诉我们具体那个可以刻读
  

  select()



select()缺点:
    。因为生成和读取 select() 位数组所需的时间与为 select() 提供的最大文件描述符 (fd) 成正比，所以当套接字数量很高时，select() 调用的扩展性会非常差。





不通的OS 解决select() 缺点
   epoll kqueue evports ..




目前灭有任何一个种高效接口是通用标准,如果你想编写一个可移植的高性能异步应用程序,需要一个抽象层来封装这些接口



Libevent 2 的“bufferevents”接口解决了这两个问题：它使程序编写更加简单，并提供了一个 Libevent 可以在 Windows 和 iOS 上高效实现的接口。 在 Unix 系统上。



```

## 设置Libevent 库
[link](https://libevent.org/libevent-book/Ref1_libsetup.html)
```c
全局设置



1.Libevent 的日志记录行为



static FILE *logfile = NULL;
static void write_to_file_cb(int severity, const char *msg)
{
    const char *s;
    if (!logfile)
        return;
    switch (severity) {
        case _EVENT_LOG_DEBUG: s = "debug"; break;
        case _EVENT_LOG_MSG:   s = "msg";   break;
        case _EVENT_LOG_WARN:  s = "warn";  break;
        case _EVENT_LOG_ERR:   s = "error"; break;
        default:               s = "?";     break; /* never reached */
    }
    fprintf(logfile, "[%s] %s\n", s, msg);
}



// 
event_set_log_callback(write_to_file_cb)

// 恢复Libevent 默认行为
event_set_log_callback(NULL)

```

## 内存管理
```c

默认情况下，Libevent 使用 C 库的内存管理函数从堆中分配内存



```

## Locks and threading 
```
Libevent 结构体通常可以通过三种方式与多线程配合使用

1.有些结构本质上是单线程的：同时从多个线程使用它们是不安全的

2.有些结构体是可选锁定的：您可以告诉 Libevent 每个对象是否需要同时从多个线程使用它
3.有些结构始终处于锁定状态：如果 Libevent 运行支持锁，则始终可以安全地从多个线程同时使用它们。




```
## libevent 的使用层次
### 1.自己处理IO
[ev_with_io](./ev_with_io.c)
```

    在回调中处理IO

     1.listent socket 创建
     2.bind port 和 listen
     3. listen socket 设置非阻塞

    3.event_base_new() event_base 创建
    4.event_new() 创建读事件关联 listenfd 设置回调 accept()
```
###  2.io 处理交给libevent
[link](https://libevent.org/libevent-book/Ref8_listener.html)
```c
  直接操作缓冲区 开展业务逻辑
    分割数据包
        1.特殊字符分割
        2.以固定长度进行分割
    分发数据





struct evconnlistener *evconnlistener_new(struct event_base *base,
    evconnlistener_cb cb, void *ptr, unsigned flags, int backlog,
    evutil_socket_t fd);



evconnlistener_new 已经将 port 绑定到端口 


struct evconnlistener *evconnlistener_new_bind(struct event_base *base,
    evconnlistener_cb cb, void *ptr, unsigned flags, int backlog,
    const struct sockaddr *sa, int socklen);





void evconnlistener_free(struct evconnlistener *lev);



TCP 新连接到达 触发 evconnlistener_cb 执行
evconnlistener_cb:

ptr 传递给 evconnlistener_cb


flags: 参数控制监听器的行为

    LEV_OPT_LEAVE_SOCKETS_BLOCKING
         默认情况下 新链接器接受新来的socketfd 会设置为非阻塞
         如果您不希望出现此行为，请设置此标志
         

    LEV_OPT_CLOSE_ON_FREE
        如果启用此选项，则在释放连接监听器时，连接监听器会关闭其底层套接字

    LEV_OPT_CLOSE_ON_EXEC
        如果启用此选项，连接监听器会在底层监听器套接字上设置 close-on-exec 标志。有关 fcntl 和 FD_CLOEXEC 的更多信息，请参阅平台文档。

    LEV_OPT_REUSEABLE
        在某些平台上，默认情况下，一旦监听套接字关闭，其他套接字就无法绑定到同一端口，需要等待一段时间。启用此选项后，Libevent 会将该套接字标记为可重用，这样，即使套接字关闭，也可以打开另一个套接字来监听同一端口。
    LEV_OPT_THREADSAFE
        为监听器分配锁，以便可以从多个线程安全地使用它。Libevent 2.0.8-rc 新增功能
    LEV_OPT_DISABLED
        初始化监听器时，将其设置为禁用状态，而非启用状态。您可以使用 evconnlistener_enable() 手动启用它。Libevent 2.1.1-alpha 版本新增功能。

    LEV_OPT_DEFERRED_ACCEPT    


backlog (listen(fd, backlog))
    note:Libevent 会假定您已在提供的套接字上调用过 `listen()` 函数



evconnlistener_free
    将要释放的连接器传递给 evconnlistener_free


```
## evconnlistener_cb
```c
typedef void (*evconnlistener_cb)(struct evconnlistener *listener,
    evutil_socket_t sock, struct sockaddr *addr, int len, void *ptr);
    


listener 接收链接的链接监听器
sock 新套接字


```

## Enabling and disabling an evconnlistener
```c
int evconnlistener_disable(struct evconnlistener *lev);
int evconnlistener_enable(struct evconnlistener *lev);


这些功能会暂时禁用或重新启用对新连接的监听。

```

## Adjusting an evconnlistener’s callback
```c
void evconnlistener_set_cb(struct evconnlistener *lev,
    evconnlistener_cb cb, void *arg);


此函数用于调整现有 evconnlistener 的回调函数及其参数。它是在 2.0.9-rc 版本中引入的


```

## Inspecting an evconnlistener
```c
evutil_socket_t evconnlistener_get_fd(struct evconnlistener *lev);
struct event_base *evconnlistener_get_base(struct evconnlistener *lev);


这些函数分别返回监听器关联的套接字和 event_base。
 函数首次出现在 Libevent 2.0.3-alpha 版本中

```
## Detecting errors
```c
typedef void (*evconnlistener_errorcb)(struct evconnlistener *lis, void *ptr);
void evconnlistener_set_error_cb(struct evconnlistener *lev,
    evconnlistener_errorcb errorcb);


如果使用 evconnlistener_set_error_cb() 为监听器设置错误回调函数，则每次监听器发生错误时都会调用该回调函数。它将接收监听器作为第一个参数，并将传递给 evconnlistener_new() 的 ptr 参数作为第二个参数。

此功能是在 Libevent 2.0.8-rc 中引入的。


```

## 封装层次
```c
事件:
    网络 信号 超时

reactor 对象
    event_base
        event_base_new
        event_base_free

事件对象
    1. event (io 事件自己处理)
            event_new
            event_add
            event_del

    2. bufferevent  (io 事件交给 libevents 处理)
        evconnlistener
            

        您可以启用或禁用缓冲区事件的 EV_READ、EV_WRITE 或 EV_READ|EV_WRITE 事件。如果未启用读取或写入功能，缓冲区事件将不会尝试读取或写入数据。

        bufferevent_enable
        bufferevent_disable


事件循环
    event_base_dispatch
    event_base_loop


事件处理
    
```


## 事件循环的工作原理
```c
struct event_base

    struct eventop
    evbase  不通平台的io多路复用对象
    changeList; 下一次事件循环监听
    activequeues;io 多路复用已经检测到的事件列表
    nactivequeues; activequeues 的数量
    
    
    ht_notify_fn; 
        one event per threads
        
        多线程情况下通过 ht_notify_fn 交互通知



```