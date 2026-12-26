# java.util.concurrent
[java.util.concurrent.locks](./java.util.concurrent.locks.md)
[java.util.concurrent.atomic](./java.util.concurrent.atomic.md)

## Executors
```
Executor 是一个简单标准化接口,用于定义自定义的类线程系统,包括线程池,异步I/O和轻量级任务框架

ExecutorService 提供了更多一个完整的异步任务框架,ExecutorService 管理任务的排队和调度,并允许控制关机


ScheduledExecutorService 子接口和相关接口增加了对延迟和周期性任务的执行


Future 返回结果的一个函数,提供取消,并允许确定是否执行完成



ThreadPoolExecutor 和  ScheduledThreadPoolExecutor 提供可调灵活的线程池


Executors 类型和配置提供了工厂方法

```
## Queues
```java
ConcurrentLinkedQueue:高效,可扩展,线程安全的非阻塞的FIFO队列
ConcurrentLinkedDeque



java.util.concurrent 
  interface  BlockingQueue 定义了put和take 的阻塞版本

实现类
LinkedBlockingQueue 
ArrayBlockingQueue
SynchronousQueue 
PriorityBlockingQueue
DelayQueue

note:
不同的类涵盖了生产者-消费者、消息传递、并行任务和相关并发设计中最常见的使用场景


interface TransferQueue
实现类
LinkedTransferQueue 
引入同步transfer方法 其生产者可以阻塞等待其消费者

```
## Timing
```java
TimeUnit 提供了多粒度(包括纳秒级)基于超时操作
Long.MAX_VALUE 设置超时 永远等待

```
## Synchronizers
```java
Semaphore
CountDownLatch
CyclicBarrier 
Phaser
Exchanger

```


## Interface BlockingQueue
```java
interface BlockingQueue
方法有四种形式
1.抛出异常
2.返回特殊值 返回null 或 false
3.无限期的阻塞当前线程 直到成功为止
4.阻塞给定最最大时间限制




插入数据
add(e) throws exception
offer(e) 返回特殊值
put block
offer(e,time,unit)



删除数据
remove(); throws exception
poll(); 
take();
poll(time,unit)


查看
element() throws exception
peek() 返回特殊值






```