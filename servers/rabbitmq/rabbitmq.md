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
### 1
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
### 2
```

```