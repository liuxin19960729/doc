# cdn
```
DNS-based GSLB
GSLB Global Server Load Balance


用户IP 所有地域
运营商
CDN 结算健康状态
节点负载 
网络质量

推荐适合的CDN节点




用户请求

cdn.example.com/game.bundle


Cache Hit
  直接返回



Cache Miss
    会访问源站
    CDN 保存内容
    返回给用户





CDN 缓存规则

例如

https://cdn.example.com/game.bundle?version=1
// 作为key 缓存
https:|cdn.example.com|game.bundle|version=2


```

## 原理
### 域名
```

com 顶级域名(TLD)
example 主域名(二级域名)

blog.example.com
  子域名


1.到域名注册商购买域名
  example.com



下面是域名购买商
- Cloudflare
- 阿里云
- 腾讯云
- GoDaddy




2.自行构建子域名
  (依附于主域名,无需单独注册)

```
### 域名怎么和CDN服务器关联
```
核心在于DNS


购买CDN 服务 ,CDN 服务商分配CNAME 地址

例如

你的域名：
cdn.example.com

CDN 服务商分配的域名：
abc123.cdn-provider.com




你需要再自己的的DNS 管理平台配置
cdn.example.com CNAME abc123.cdn-provider.com

告诉DNS 系统 当有人使用cdn.example.com 查询的时候通过abc123.cdn-provider.com 继续解析




用户访问

1.https://cdn.example.com/hero.png

2.DNS 查询  cdn.example.com

3.DNS 系统 通过 
  cdn.example.com CNAME abc123.cdn-provider.com
  继续解析 abc123.cdn-provider.com

4.
CDN DNS 调度 返回合适的边缘节点IP

5.
CDN 边缘服务器
缓存命中或回源


note:
  Cname 并不是直接把cdn.example 绑定到某台CDN服务器固定IP
  而是CDN 不误上自己的DND 调度系统决定返回那个边缘ip


```
### CDN 服务商为什么知道这个域名属于你
```
将自己的的DNS 管理平台配置
cdn.example.com CNAME abc123.cdn-provider.com


CDN 服务商还会配置
  域名与CDN 服务器的映射
  源栈地址
  缓存规则
  ....





```

### DNS 原理
```
DNS 并不是每台计算维护各自的一份记录，而是一个全球分布式,层级化的域名解析系统


我们配置的DNS 记录，会通过DNS 权威机构对外提供,全球不同的DNS 递归服务器，都可以沿着DNS层级找到它


区分DNS 服务器
1.DNS 递归解析器
  帮用户查找域名，例如 运营商DNS,Google DNS

2.DNS 权威服务器 保存某个域名的真实DNS 记录


例如

手机 1.1.1.1
电脑 8.8.8.8
其他设备 运营商DNS

即使依然这些DNS服务器不同,但还是可以找到你域名对应DNS 服务器




你的 DNS 配置实际上保存在哪里

example.com

DNS 服务商 配置
cdn.example.com CNAME abc123.cdn-provider.com



ns1.dns-provider.com
ns2.dns-provider.com
权威机构域名
权威机构保存 了配置


不同 DNS 服务器是如何找到你的记录的？

1.8.8.8.8
2.Root DNS 根服务器
  根服务器 只找到.com在哪里 ...等
3.返回.com DNS 服务器信息


4..com 服务查找 example.com 的信息 返回 example.com 的权威服务器信息


5.查询权威DNS 
 ns1.dns-provider.com
 查询 cdn.example.com

cdn.example.com CNAME abc123.cdn-provider.com



6.继续解析
  abc123.cdn-provider.com

  最终获得CDN 调度系统返回的IP地址





```