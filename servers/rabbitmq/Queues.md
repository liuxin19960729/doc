# Queues
## Quorum Queues
```
RabbitMQ 仲裁队列是一种现代队列类型，它基于 Raft 共识算法实现了持久化、可复制的队列。 当需要可复制、高度自动化的系统时，应将其视为默认选择。 可用队列。




仲裁队列 被设计保证数据的安全 可靠 ,领导者的快速选举


poison message handling
  消息永远不会被完全消费和确认,从而无法被rabbitmq 标记为删除
  导致消费反复排队消费(消费者出现故障)


仲裁队里会跟踪消息从新投递的次数 x-delivery-count


RabbitMQ 4.3 消息限制基于 delivery-count ,意味着如果允许无限次消息重试发送通过 nack 获取 AMQP1.0 modify 并设置 delivery_failed=false 来取消传递限制


at least once dead-lettering


delayed retry


consumer timeouts

```