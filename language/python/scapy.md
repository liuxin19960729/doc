# scapy
## 可选依赖
```
plot() 绘图
    uv pip install matplotlib



pip install pyx
    pdfdump
    psdump


Graphviz 和 ImageMagick
    需要使用平台特定的软件包管理单独安装



nv pip install vpython
  
  trace3D()



WEP 解密 unwep()
    nv pip install cryptography



nmap_fp() 需要 Nmap (v4.23之前版本 改版本支持第一代指纹识别)


voip_play() 需要  SoX
```

## 配置scapy 终端
```
~/.config/scapy/prestart.py
```

## IP 数据包构建
```


a=IP(ttl=10)
# ip 数据包源地址 和 目标地址
a.src
a.dst


# 删除 ttl 字段
del(a.ttl) 

a.ttl # ttl 64 默认64


```

## Stacking layers
```
/ 操作符 作为 两层之间组合曹组符
使用时 下层的一个或多个默认字段可以更具上层的值来重载


IP()/TCP()


Ether()/IP()/TCP()


RAW(IP())
# _ 表示最新的结果
IP(_) 




# http 数据包构建
a=Ether()/IP(dst="www.slashdot.org")/TCP()/"GET /index.html HTTP/1.0 \r\n"

# 查看数据包数据
hexdump(a) 

# 数据包转换为二进制数据 复制给b
b=raw(a)


c=Ether(b)

# 删除冗余数据(删除与默认字段相同的数据)
c.hide_defaults()

```

## 生成数据包集
```
a=IP(dst="xx")

[p for p in a]



b=IP(ttl=[1,2,(5,9)])

[p for p in b]  生成 ttl 1 2 5 6 7 8 9 IP数据包


c=TCP(dport=[80,443])

[p for p in c]
    # 每个 ip 数据包 配 dst port 80 443 两个端口

```

### Command
```
summary()
    显示每个数据包的摘要列表
nsummary()
    显示每个数据包的摘要列表,包含编号


hexdump()
    所有数据返回 16进制形式

hexraw() 返回所有数据包原始层 16 进制形式

padding()
     返回带有非零填充的数据包的十六进制转储


.....


```


## 发送数据包
```
send()
    会在网络层第三层发送数据包
    自动帮我们处理路由和网络层(第二层)的通信
    

sendp()
    网络层(第二层工作)
    需要选择正确的接口和链路层协议


note:
    如果将 `return_packets=True` 作为参数传递，`send()` 和 `sendp()` 函数还会返回已发送数据包的列表。




传输层
send(IP(dst="")/ICMP())

网络层
sendp(Ether()/IP(dst=""，ttl=(1,4),iface="网卡名"))


# rdpcap 读取 pcap 文件
sendp(rdpcap("xxxx)) #tcp replay


#  return_packets=True 返回发送的数据
send(IP(dst='127.0.0.1'), return_packets=True)

```

## 第三层广播:作用域标识符
```
note:此功能仅在 Scapy 2.6.0 及更高版本中可用。



如果使用IPV4广播或link-local ipv6 地址 你会注意到scapy 会采用路由表的第一条数据


为了指定在查找路由表时要使用的接口，Scapy 支持作用域标识符（类似于 RFC6874，但同时适用于 IPv6 和 IPv4）。




conf.ifaces
   查看接口信息



# 注入字节
RawVal(b"sssss")


```

## 发送和接收数据包
```

三层

sr()
  发送数据包 和接收响应

sr1()
    只返回一个响应一发送数据包



二层(以太网 802.3....)
srp()
    note:如果超时没有收到响应 将会 返回none
    



例如:
p = sr1(IP(dst="www.slashdot.org")/ICMP()/"XXXXXXXXXXX")

p.show()




参数:
inter
    发送包中间爱你的时间间隔

retry
    3:尝试发送未响应3次
    -3:连续发送3次


timeout:
    发送完最后一个数据包等待的时间


```

## 同步扫描
```

```