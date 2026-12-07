# cache
```
1.外部缓存
    redis/memecache

    缓存未命中
    client--->cache--->db --->cache --->client

    缓存命中
    client--->cahce---->client

    
    全局缓存 独立服务 可以共享所有服务

2.Application Cache
    进程内缓存 
     
     不在经过昂贵的网络跳转


3.CDN

  优化网络延迟


  client---->CDN--->server---->client
  client---->CDN--->client



4.客户端缓存
    

```

## 缓存架构
```
1.cache-aside

    缓存未命中
    client--->cache--->db --->cache --->client

    缓存命中
    client--->cahce---->client



2.write-through

    client-->cache 先将数据写入缓存
            cahce->db 缓冲同步写入到数据库
            client-->client 返回

   缓存和数据都写入才返回才表示这次写入完成



    读取必须是最新数据,容忍写入速度稍微慢一点


3.write-behind/write back
  
  client->cache
      <--------
        cache->db 异步写入到数据库

   
   解决了write through 写入慢的问题
   出现了新问题:
        1.如果写入数据到磁盘时系统崩溃 可能导致数据丢失




4.read-through(本质上是CDN工作方式)

  读取缓冲 缓存未命中 缓存读取数据库 写入缓存 返回

```
## 缓存淘汰策略
```
1.Least Recently Used (LRU)
    最近最少使用 基于时间
2.Least Frequently Used (LFU)
    最近最少使用频率 基于使用频率
3.First In First Out (FIFO)

4.Time-To-Live (TTL)
    每个缓存有一个过期时间 时间到了 移除缓存


```
## Common Issues/ Deep Dives
```
1.缓存雪崩
    原因:TTL 过期 一大堆缓存过去 很多用户同时 访问 此时 都需要去访问数据 造成缓存雪崩


解决方案:
1.请求和并获单非模式
    如果多个相同key 缓存失效 则只允许一个请求 去请求数据 和写入缓存,其他请求等待 到缓存写入完成 获取到数据 返回

2.缓存预热
   在过期之前去刷新一个过期时间 让过期时间充满
   例如 过期 60s,在 55 s的时候主动刷新






2.缓存一致性问题


  该问题 并没有一个完美的解决方案, 需要根据业务场景来进行处理


策略:
1.写入时失效(如果真的对一致要求很高)
    要写入数据库时 删除 cahce 
    下一次 要使用该缓存需要读取最新的数据


2.设置较短的TTL




3.接受最终一致性
   接受短暂的延迟






你的系统在什么情况下引入缓存？
1.工作负载以读取为主,压垮了数据库
2.数据cpu 过高
3.延迟要求(某个API 需要非常快的响应)



```