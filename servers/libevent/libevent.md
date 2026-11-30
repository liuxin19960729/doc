# libevent
[install](https://github.com/libevent/libevent)
```


./configure
make
make verify   # (optional)
sudo make install


库 libevent.a libevent.so ....
/usr/local/lib


头文件
/usr/local/includes


```

## Introduction
```

Libevnet 是开发可扩展网络服务器的事件通知库
文件描述符发生对应的事件或超时执行回调
Libevent 还支持信号和普通超时触发回调


Libevent 为了替代事件驱动网络服务的事件循环 ,应用程序只需要调用 event_base_dispatch()和 动态的添加删除事件,不需要去修改事件循环



Libevent 支持 /dev/poll、kqueue(2)、select(2)、poll(2)、epoll(4) 和 evports


Libevent 也可用于多线程程序


Libevent 可在 Linux、*BSD、Mac OS X、Solaris 和 Windows 上编译。
```


## Standard usage
```c
#include< event2/event.h> 



-levent 传递给编译器

note:
  如果你只需要连接对应主循环和和基于buffer IO的代码而不连接任何协议代码
 -levent_core  

```

## Library setup
```
 1.在多线程程序中使用Libevent 需要初始化线程支持
 evthread_use_pthreads() 或 evthread_use_windows_threads() 



 您也可以在此处将 Libevent 的内存管理函数替换为 event_set_mem_functions，并使用 event_enable_debug_mode() 启用调试模式。
```

## Creating an event base
```c
1.创建一个event_base对象
event_base_new()
event_base_new_with_config()

```
## Event notification 
```c
对于每个希望被监控的文件描述符
event_new() 创建一个事件结构(也可以声明 事件结构 event_assign() 初始化结构成员)



event_add() 将结构添加到受监控的列表


```

## Dispatching events
```
调用  event_base_dispatch() 循环并发事件
也可以调用 用 event_base_loop() 来更加精细的控制

```

## I/O Buffers
```c
使用缓冲IO,就不在直接处理IO


bufferevent_socket_new() 初始化
bufferevent可以与  bufferevent_enable() 和 bufferevent_disable() 重复使用无需直接写入套接字

而是 调用  bufferevent_read() 和 bufferevent_write()



启动读取功能后,缓冲区事件会尝试从文件描述符读取数据并调用读取回调函数
当输出缓冲区低于写入低水位线,将执行写入回调函数

```

## Timers
```
Libevent 还可以用来创建定时器，在设定的时间结束后触发回调函数

`evtimer_new()` 宏返回一个事件结构体，可用作定时器

evtimer_add() 激活定时器
evtimer_del() 停止定时器

note: 
     evtimer_new
     evtimer_add
     evtimer_del
     这些红是对event_new() event_add() event_del() 的简单的封装

```

## Asynchronous DNS resolution
```c
Libevent 提供了一个异步 DNS 解析器，应该用它来代替标准的 DNS 解析器函数。更多详情请参阅 < event2/dns.h > 函数
```

## Event-driven HTTP servers
```
Libevent 提供了一个非常简单的事件驱动型 HTTP 服务器，可以嵌入到您的程序中并用于处理 HTTP 请求。


要使用此功能，您需要在程序中包含 < event2/http.h > 标头。有关更多信息，请参阅该标头
```

## A framework for RPC servers and clients
```c
Libevent 提供了一个用于创建 RPC 服务器和客户端的框架。它负责所有数据结构的序列化和反序列化


```
