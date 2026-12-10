# raft3
## 代码地图
```golang

go.etcd.io/raft/v3/

raft.go
    状态机
        tick()  状态 转换 消息 分发 选举 心跳 日志复制

node.go
    Tick/Propose/Step/Ready/Advance
    串成单线程事件循环

/tracker/

    Progress 跟踪、RecentActive、选票统计（支持 joint consensus）
read_only.go
    ReadIndex（ReadOnlySafe/LeaseBased

etcd/

server/etcdserver/raft.go

    raftNode 
        etck ticker WAL 存储 transport 接入 raftNode

server/etcdserver/bootstrap.go
        etcd 对 raft 库的参数设定

server/etcdserver/api/rafthttp/
    节点http 传输  流复用 链路心跳

server/etcdserver/server.go
    启动时快进选举 tick（adjustTicks）


```
## 驱动模型
```golang
etcd  raftNode:
    tim.Ticker(100ms)
    Node.Tick()
    tickc(缓冲128)
    node.run()
    rn.Tick()
    r.tick()




TickMS 100ms  heartbeat interval 100ms
ElectionMs 
    ElectionTicks  int(1000/100) =10ms


HeartbeatTick 
    每 100ms 发送一次心跳


CheckQuorum
    开启Leader 法定人数自检


PreVote
    开启预投票



etcd 心跳 100ms 一次,超时基准 1.0 -1.9 s 随机



```

## follower 超时选举流程
```go

raft.go


func (r *raft) reset(term uint64){

    r.resetRandomizedElectionTimeout()

}


[10,20) 个tick 随机
func (r *raft) resetRandomizedElectionTimeout() {
	r.randomizedElectionTimeout = r.electionTimeout + globalRand.Intn(r.electionTimeout)
}



func (r *raft) tickElection() {
	r.electionElapsed++

    // 定时器超时
	if r.promotable() && r.pastElectionTimeout() {
		r.electionElapsed = 0
		r.Step(&pb.Message{From: new(r.id), Type: pb.MsgHup.Enum()})
	}
}





```