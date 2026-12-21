# rocketmq
```

传统
点对点通信
rpc:
client-------------->server



mq
client(producer)------[mq]----------->server(consumer)


mq
优势:

1.应用解耦
    producer 发送消息到 mq ,producer 不用关心那个来消费该信息
    即使consumer 挂掉也不影响producer ,producer 只关心是否将消息是否发送到mq




订单系统

client click order 


producer(订单系统)
    1. order 表插入一条消息
    2. message ----->mq


mq----->comsumer
    1.库存系统
    2.支付系统
    3.物流系统
    ......


2.异步提速
3.消峰填谷
    producer TPS 10W/S message 放入到 mq

    consumer 
        1.物流系统 最快只能承接 1w/s 


    如果不用mq tps 只能 1w/s
    如果用mq ,物流系统只需要按照自己的执行顺序执行就可以了,不会拖慢整理TPS



劣势:
1.系统可用性降低
    MQ如何保证高可用
2.系统复杂度提高
    1.如何保证消息重复消费
    2.如何保证消息丢失
    3.如何保证消息的顺序
3.一致性问题
    引入MQ ,导致系统与系统之间接收发送消息时异步的
     

     例如 
        A 消费执行成功 B,C ,D 系统消费 执行失败 怎么保证事务一致性

```
## MQ 产品介绍
```
1.ActiveMQ
   成熟到 处理速度慢(ms) 主从架构  万级数据吞吐量


2.RabbitMQ
 erlang 语言  万级数据吞吐量 处理速度 us,主从架构


3.rocketMQ
  java 语言 十万级数据吞吐量，处理速度ms 分布式架构 功能强大 扩展性强

4.kafkaMQ
  scala 语言实现 十万级数据吞吐量,处理速度 ms,分布式架构,功能比较少 应用于大数据领域


```
## rocktmq 工作原理
```

producer  ------------------>broker:
          <--------------------- 返回接收结果



broker<----------拉取消息------------------> consumer
    <--------------返回消息-------------------------
    <------------------------------------------ consumer listner (监听器 和 推送模式)




nameserver cluster 命名服务器集群
    存储 meta 数据 
    Poker IPS







producer ---------------->nameserver 
    发送消息 获取 broker 信息

producer 通过 broker IP 端口 发送 broker 端口




comsumer------------------->nameserver
    发送消息 获取 broker 信息
consumer --------->连接到brokcer




producer + comsumer + borker 注册到 nameserv:

producer + consumer + broker 发送心跳到 nameserv:


nameserv 通过心跳 检测 是否健康




Message
主题 Topic
标题 Tag


```
## rocketmq 安装
```
1.先启动nameserver
2.启动broker



```