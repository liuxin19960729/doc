# raft2
```

1.
机房1 
Term 2  
A,B,C 


机房2
Term 1
D,E


E 为Leader


此时机房1和机房2之间网络出现问题
A,B,C 之间正常通信 D,E之间正常通信  跨机房之间不能通信



A,B,E A 由于 Leader 没有发送心跳 A 最先超时 A 从Follower 变为 Candidate 发起选举 先给自己投票 在向 B,C,D,E 发送 投票请求 



B,C 投了赞成票,D,E 网络超时


A 3/5 赞成票 大于一半 选举通过 成为 Leader


此时 


机房 1
A Leader  
Term2
B,C Follower


机房 2
D,E Leader
Term 1




2.
此时有一个客户端 要读取D 里面的值 流程

1.客户端 请求打到D 
2.D 的角色是Follower
    有两种实现 方式
    1.D内部转发到E(Leader)
    2.返回告诉客户端访问E(Leader)


3.E 收到读的请求要返回一致性结果 去要先确认自己是否是Leader
    1.发送心跳询问
        始终发挥2个指定是Leader 不够
    

4.始终是等到2个不够 半数所以 等待时间超时 重试 或 返回客户端timeout





3.如果此时机房1 和 机房2 网络恢复

Term 高的单方main清洗旧的Leader 核心分为3个步骤 发现->退位->日志对账



机房 1
A Leader  
Term m+1
B,C Follower


机房 2
D,E Leader
Term m



Leader 退位 



A Leader 向 B,C ,D,E 发送心跳
E Leader 向 A,B,C,D 发送心跳



D 收到 A 心跳 term m+1 >m 的心跳 认为A 是leader 重置选举计时器



E 收到 A 心跳 term m+1>m 机器退位 Term 改为 m+1, 清空Leader 状态 改为follower



A,B,C 收到E 心跳 term m,恢复 拒绝信息 ，我的term m+1
   此时 E 收到 同样也会退位



日志对账
    1.A prevLogIndex, prevLogTerm 试探 ;E 的日志对不上 -> 返回冲突信息(从哪个index冲突,冲突的日志的term)

    2.A 回退到E 满足条件的匹配点

    3.找到匹配打点之后 让E 写入

    4.E,D 最终 达到日志最新状态




4.
原始机器节点5台,也就是说只要有3台机器之间网络通信正常,能正常提供服务就能保证该集群可用



Raft论文规定
  节点在回复任何RPC之前必须先把持久状态刷到磁盘

   持久状态有3样
   
   1.currentTerm
     回复任何rpc 之前
   2.votedFor
     回复RequestVote 前

   3.日志条目
    AppendEntires 成功前



两个方向都要先刷盘和回复

1.投票者votedFor + currentTerm 刷盘 回复

2.更随着
    



5.
  

  1.client ->follower sex x,100
  2.follower proxy leader 处理 set x,100
  3.leader append log uncommieted ,本地 fsync ,然后append Entries 发送给所有 follower
  4.folloer 就接受到条目 append 到日志 uncommited fysnc ack 

  5.leader 收到ack 超过 半数 apply set x,100 到状态机 恢复follower,
  6.f把收到的乡音会转给client

  7.下一个appendEntires/心跳,leader 发的是leader commitd 索引，提交的推进 ,由于 第4步将数据append 到日志 ，索引只用更新 leader commit index 这样早先存入uncommited 的数据就被apply folloer 本地

  


  note:
    client 收到返回 只有leader apply set x,100,
    follower 是异步apply 的

    不要担心 ，强一致性和leader 对齐才返回，但是如果从某个
    folloer 读 x 则暂时读取旧值,需要proxy 读取leader 的值



  
```
