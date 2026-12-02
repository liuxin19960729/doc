# rabbitmq
## Install
[link](https://hub.docker.com/_/rabbitmq/)
```
Image Variants

1. rabbit:<version>

默认镜像 


2.rabbitmq:<version>-alpine
此镜像基于流行的 Alpine Linux 项目,Alpine Linux 比大多数发行版基础镜像小得多（约 5MB），因此通常可以生成更小的镜像。

使用musl lib 替换了glibc 



docker run -d --hostname <hostname> --name <name> rabbitmq:4.3.8


    -hostname /-h  指定主机名 避免随机获取主机名
    -name /-n 指定容器名





工作目录
/var/lib/rabbitmq


database dir
/var/lib/rabbitmq/mnesia/rabbit@my-rabbit


此镜像默认将整个 /var/lib/rabbitmq 目录创建为一个卷。




设置默认用户名和密码
如果想更改guest/guest 默认用户名密码 
RABBITMQ_DEFAULT_USER 
RABBITMQ_DEFAULT_PASS 

环境变量 设置


docker run -d  --hostname rabbitmq-test-1 --name rabbitmq-test-1 -p5672:5672 -p 15672:15672 rabbitmq:4.3.8 -e RABBITMQ_DEFAULT_USER=user --e RABBITMQ_DEFAULT_PASS=password





http://host-ip:15672

user/password 访问rabbitmq 管理页面






Setting default vhost


RABBITMQ_DEFAULT_VHOS 环境变量设置

例如

docker -e RABBITMQ_DEFAULT_VHOST=my_vhost




Memory Limits

rabbitmq 容器需要显示查看和管理内存的使用情况,因此需要知道ggroup-imposed 心智

--memory

rabbitmq.conf
    vm_memory_high_watermark

如果您通过 vm_memory_high_watermark.relative 设置了相对限制，那么 RabbitMQ 将根据主机的总内存而不是容器运行时设置的限制来计算其限制


Erlang Cookie
    https://www.rabbitmq.com/docs/clustering#erlang-cookie


默认位置
/var/lib/rabbitmq/.erlang.cookie




Management Plugin
Enabling Plugins
Health/Liveness/Readiness Checking




# 拉取 rabbitma:4.3.8 加上 管理插件的镜像
docker pull rabbitmq:4.3.8-management

docker run --detach --hostname rabbitmq-host-1  --name rabbitmq-1 \
    --publish 15672:15672 \
    --publish 5672:5672 \
    -v rabbitmq-volume-1:/var/lib/rabbitmq
    rabbitmq:4.3.8-management


```

## AMQP 1.0 
### 1 QuorumQueue
![1](./imgs/1.png)
```
RabbitMQ 是一个消息代理 接收并转发消息


术语：
生产者:发送消息的程序

Rabbitmq 本质就是一个大型消息缓冲区(受磁盘和内存限制)


消费者:接收消息的程序




_, err = conn.Management().DeclareQueue(ctx, &rmq.QuorumQueueSpecification{Name: "hello"})

note:
     声明队列是幂等的 只有不不能队列才会去创建它, QuorumQueue 是持有的 并在rabbitmq节点中复制



// 创建生成者
publisher, err := conn.NewPublisher(ctx, &rmq.QueueAddress{Queue: "hello"}, nil)



// 发布数据
res, err := publisher.Publish(ctx, rmq.NewMessage([]byte(body)))


//  表示 rabbitmq  已经接到队列
case *rmq.StateAccepted: 

switch res.Outcome.(type) {
	case *rmq.StateAccepted:
	default:
		log.Panicf("Unexpected publish outcome: %v", res.Outcome)
	}




Receiving


_, err = conn.Management().DeclareQueue(ctx, &rmq.QuorumQueueSpecification{Name: "hello"})



consumer, err := conn.NewConsumer(ctx, "hello", nil)



delivery, err := consumer.Receive(ctx)


msg := delivery.Message()


//Accept （或 Discard / Requeue ）来结算每条消息
err = delivery.Accept(ctx)



docker exec -it rabbitmq-1 bash 
// 查看队列
sudo rabbitmqctl list_queues



```
### 2 work queues
![2](./imgs/2.png)
```go
work queue:任务分配给多个工作进程


work queue(task queue):
    将任务发送给消息队列,后台运行的工作进程会从队里中取出任务并执行,
    任务将在它们之间共享





consumer, err := conn.NewConsumer(ctx, "task_queue", &rmq.ConsumerOptions{InitialCredits: 1})


ConsumerOptions{InitialCredits: 1} 限制正在传输的消息

默认情况下多个消费者 是轮询的消费消息


Message acknowledgment 

在AMQP 1.0 中 消费者必须对每条消息 进行处理 Accept 、 Discard 或 Requeue



有了消息 确认机制 就能保证 即使消费者执行一半,服务器终止 ,服务器会将该消息发送给另一个消费者确保消息不丢失


客户端退出 消息会被从新发送


 检测队列
sudo rabbitmqctl list_queues name messages_ready messages_unacknowledged



Fair(公平)dispatch



note: 如果未做限制 则rabbit 会体现发送多条消息到消费者


rmq.ConsumerOptions{InitialCredits: 1}

限制消费者 正在处理的数量 未 1 禁止预发消息
只有 发送消息 消费接收 并且 做完任务 发送Ack 继续执行下一条消息



Note about queue size  关于队列大小的说明

    如果每个消费者都很忙,生成消息堆积 则因该添加消费者加快消费的速度




package main

import (
	"bytes"
	"context"
	"errors"
	"log"
	"time"

	rmq "github.com/rabbitmq/rabbitmq-amqp-go-client/pkg/rabbitmqamqp"
)

const brokerURI = "amqp://guest:guest@localhost:5672/"

func main() {
	ctx := context.Background()
	env := rmq.NewEnvironment(brokerURI, nil)
	conn, err := env.NewConnection(ctx)
	if err != nil {
		log.Panicf("Failed to connect to RabbitMQ: %v", err)
	}
	defer func() {
		_ = env.CloseConnections(context.Background())
	}()

	_, err = conn.Management().DeclareQueue(ctx, &rmq.QuorumQueueSpecification{Name: "task_queue"})
	if err != nil {
		log.Panicf("Failed to declare a queue: %v", err)
	}

    // ConsumerOptions{InitialCredits: 1} 
    // 不允许预发消息 只能存在当前正在执行的一条消息
	consumer, err := conn.NewConsumer(ctx, "task_queue", &rmq.ConsumerOptions{InitialCredits: 1})
	if err != nil {
		log.Panicf("Failed to create consumer: %v", err)
	}
	defer func() { _ = consumer.Close(context.Background()) }()

	log.Printf(" [*] Waiting for messages. To exit press CTRL+C")
	for {
		delivery, err := consumer.Receive(ctx)
		if err != nil {
			if errors.Is(err, context.Canceled) {
				return
			}
			log.Panicf("Failed to receive a message: %v", err)
		}
		msg := delivery.Message()
		var payload []byte
		if len(msg.Data) > 0 {
			payload = msg.Data[0]
		}
		log.Printf("Received a message: %s", payload)
		dotCount := bytes.Count(payload, []byte("."))
		t := time.Duration(dotCount)
		time.Sleep(t * time.Second)
		log.Printf("Done")
		err = delivery.Accept(ctx) // 发送Ack 到rabbitmq 
		if err != nil {
			log.Panicf("Failed to accept message: %v", err)
		}
	}
}


```
### 3.Publish/Subscribe
![3](./imgs/3.png)
```go



正在运行的消费者 都会收到消息副本
例:
生产值 发送 日志消息
消费者 1 接受消息 打印到终端
消费者 2 接收消息 将日志写到磁盘



RabbitMQ 消息模型的核心思想,生产者永远不直接向队列发送任何消息,甚至有时候生产者都不确定消息是否被传递到队列中



Exchanges(交换机)
生产者只能向交换机发送消息 
Exchanges 接收生产者消息 ,将消息推送到对应的队列

交换类型
direct, topic, headers and fanout



fanout：


// 交换机声明创建
_, err = conn.Management().DeclareExchange(ctx, &rmq.FanOutExchangeSpecification{Name: "logs"})

fanout 将接收到的消息广播到它知道的所有队列



Bindings
创建交换机和一个队列,交换机和队列绑定



// 队列声明创建
qInfo, err := conn.Management().DeclareQueue(ctx, &rmq.AutoGeneratedQueueSpecification{
    IsExclusive:  true,
    IsAutoDelete: true,
})




_, err = conn.Management().Bind(ctx, &rmq.ExchangeToQueueBindingSpecification{
    SourceExchange:   "logs",
    DestinationQueue: qInfo.Name(),
    BindingKey:       "",
})

exclusive queue  只有声明该队列的消费者才能访问的队列,并在消费者断开连接的时候删除





整合

emit.go
// 交换创建
_, err = conn.Management().DeclareExchange(ctx, &rmq.FanOutExchangeSpecification{Name: "logs"})

// 创建消费者
	publisher, err := conn.NewPublisher(ctx, &rmq.ExchangeAddress{Exchange: "logs", Key: ""}, nil)


// 发送消息
	res, err := publisher.Publish(ctx, rmq.NewMessage([]byte(body)))


// 判断是否发送到了rabbitmq
switch res.Outcome.(type) {
	case *rmq.StateAccepted:
	default:
		log.Panicf("Unexpected publish outcome: %v", res.Outcome)
	}
	log.Printf(" [x] Sent %s", body)


receive_logs.go

	_, err = conn.Management().DeclareExchange(ctx, &rmq.FanOutExchangeSpecification{Name: "logs"})


qInfo, err := conn.Management().DeclareQueue(ctx, &rmq.AutoGeneratedQueueSpecification{
		IsExclusive:  true,
		IsAutoDelete: true,
	})
// 
exclusive 独占队列创建 连接端口退出 队列自动删除 


// 交换机和队列绑定
_, err = conn.Management().Bind(ctx, &rmq.ExchangeToQueueBindingSpecification{
		SourceExchange:   "logs",
		DestinationQueue: qInfo.Name(),
		BindingKey:       "",
	})



// 消费者创建
	consumer, err := conn.NewConsumer(ctx, qInfo.Name(), nil)

```
### 4.Routing
![4](./imgs/4.png)
```go

上面消费者接收全部消息
下面消费订阅指定消息

需求:
日志发送
消费者1 所有日志打印到终端
消费者2 只接收错误日志打印到磁盘



exchange 类型:direct
  消息会被路由到绑定键域消息路由键完全匹配的队列


direct 交换机绑定两个队列
    一个队列绑定orange key
    一个队列绑定 black 和 green key


一条消息发送direct 交换机
    orange 路由到 队里1
    black 路由到队列2

    其他的不匹配丢弃



Multiple bindings  多重绑定





emit.go

	_, err = conn.Management().DeclareExchange(ctx, &rmq.DirectExchangeSpecification{Name: "logs_direct"}


// 发送者创建 指定交换机和 路由key 

	publisher, err := conn.NewPublisher(ctx, &rmq.ExchangeAddress{
		Exchange: "logs_direct",
		Key:      severityFrom(os.Args),
	}, nil)


	res, err := publisher.Publish(ctx, rmq.NewMessage([]byte(body)))

	switch res.Outcome.(type) {
	case *rmq.StateAccepted:
	case *rmq.StateRejected:
		log.Fatalf("Message was rejected: %v", res.Outcome)
	case *rmq.StateReleased:
		log.Fatalf("Message was released: %v", res.Outcome)
	case *rmq.StateModified:
		log.Fatalf("Message was modified: %v", res.Outcome)
	default:
		log.Fatalf("Unexpected publish outcome: %v", res.Outcome)
	}
	log.Printf(" [x] Sent %s", body)





receive.go

	_, err = conn.Management().DeclareExchange(ctx, &rmq.DirectExchangeSpecification{Name: "logs_direct"}

	qInfo, err := conn.Management().DeclareQueue(ctx, &rmq.AutoGeneratedQueueSpecification{
		IsExclusive:  true,
		IsAutoDelete: true,
	})


    // 交换机板顶多个执行key 的 exculusive 独占队列s
	for _, s := range os.Args[1:] {
		log.Printf("Binding queue %s to exchange %s with routing key %s", qInfo.Name(), "logs_direct", s)
		_, err = conn.Management().Bind(ctx, &rmq.ExchangeToQueueBindingSpecification{
			SourceExchange:   "logs_direct",
			DestinationQueue: qInfo.Name(),
			BindingKey:       s,
		})
		if err != nil {
			log.Panicf("Failed to bind a queue: %v", err)
		}
	}



```
### 5.Topics
![5](./imgs/5.png)
```go

bind key

1.* 绑定任何路由key
2.#
3.如果 bing key 不是用 *和 # 和 direct 交换完全相同


	_, err = conn.Management().DeclareExchange(ctx, &rmq.TopicExchangeSpecification{Name: "logs_topic"}

    	publisher, err := conn.NewPublisher(ctx, &rmq.ExchangeAddress{
		Exchange: "logs_topic",
		Key:      severityFrom(os.Args),
	}, nil)





Subscribing 

kern.*

*.critical



Topic exchange binding rules
规则:
# 可以代替 零个或多个单词
* 可以代替一个单词

"kern.critical" 路由键之间由 .分隔




```
### 6.RPC
![6](./imgs/6.png)
```go

使用 RabbitMQ 实现请求/响应模式

我们的 RPC 系统将由客户端和可扩展的 RPC 服务器组成。我们不会使用 JSON，而是会对函数编号进行编码，并使用该编号来决定在 RPC 服务器上调用哪个函数



// rpc server
// 声明一个 QuorumQueue 队列
_, err = conn.Management().DeclareQueue(ctx, &rmq.QuorumQueueSpecification{Name: "rpc_queue"})


_, err = conn.Management().PurgeQueue(ctx, "rpc_queue")


// 调用响应
	responder, err := conn.NewResponder(ctx, rmq.ResponderOptions{
		RequestQueue: "rpc_queue",
		Handler: func(_ context.Context, request *amqp.Message) (*amqp.Message, error) {
			var payload []byte
			if len(request.Data) > 0 {
				payload = request.Data[0]
			}
			n, err := strconv.Atoi(string(payload))
			if err != nil {
				return nil, err
			}
			log.Printf(" [.] fib(%d)", n)
			response := fib(n)
			return amqp.NewMessage([]byte(strconv.Itoa(response))), nil
		},
	})’





// rpc client

requester, err := conn.NewRequester(ctx, &rmq.RequesterOptions{
		RequestQueueName: "rpc_queue",
	})


replyCh, err := requester.Publish(ctx, requester.Message([]byte(strconv.Itoa(n))))


	if err != nil {
		return 0, err
	}
    // 监听返回
	reply := <-replyCh


```