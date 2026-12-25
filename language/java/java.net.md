# java.net
## Addresses
```
InetAddress:
    Inet4Address
    Inet6Address

```

### 关于IPV6
```
如果IPV6不用或已被显示的禁用,则Inet6Address 不再是大多数网络操作有效参数

在不支持IPV6或禁用的情况下传入Inet6Address对象会抛出异常
```

## Sockets
```java
Socket TCP 客户端

ServerSocket TCP 服务器

DatagramSocket UDP 
MulticastSocket  DatagramSocket 子类,处理多播组的DatagramSocket

TCP 接收和发送通过 InputStream 和 OutputStram完成
Socket.getInputStream() 和 Socket.getOutputStream() 方法

```

## Interfaces
### Hight Level API
```
java.net 包中的许多类提供了更高层次的抽象,并允许轻松访问网络资源

URI 是 RFC 2396 中规定的通用资源标识符类
URL 是统一资源定位符的类，它既是 URI 的一个较早的概念，也是访问资源的一种方式。


URLConnection 由 URL 创建，是用于访问该 URL 指向的资源的通信链路。这个抽象类会将大部分工作委托给底层协议处理程序，例如 http 或 https



HttpURLConnection是URLConnection 的子类，并提供了以下方面的附加功能:HTTP协议
    note:此API 已经被 https://docs.oracle.com/en/java/javase/26/docs/api/java.net.http/java/net/http/package-summary.html 取代



例如:
URI uri = new URI("http://www.example.com/");
URL url = uri.toURL();
InputStream in = url.openStream();
```
## Protocol Handlers
```java

URI uri = new URI("myproto://myhost.mydomain/resource/ ");

如果myproto 协议没有对应的处理就会抛出异常

默认情况下,协议的处理程序从默认的位置动态加载,但是也可以将其他协议的处理程序部署为services,
服务提供程序类型 URLStreamHandlerProvider 位于运行时，如 URL 构造函数中所述。



```