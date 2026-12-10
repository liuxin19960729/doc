# raft
```js
例如 3台redis 机器



Leader A  Follower B   Follower C

Leader 负责协调写入
Follower 负责保存日志副本



Raft要解决的问题:
1.谁有写入权限
2.如何让多个节点按照相同顺序记录操作
3.什么情况下可以认为数据已经提交
4.Leader 宕机后，谁接管？
5.旧 Leader 恢复后，如何避免数据冲突？





Raft 的三个核心角色
角色	职责
Follower	接收 Leader 的心跳和日志复制请求
Candidate	发起选举，争取成为 Leader
Leader	接收客户端写请求，管理日志复制



状态转换

Follower -> Candidate
    选举超时,没有收到Leader 心跳


Candidate->Leader
    收到大多数节点的投票



Candidate->Follower
    发现新任期的Leader



1.Term 任期
    Term 递增 每个节点保存当前的Term



// rpc 调用 当前term 大于节点保存的任期 
// 当前 状态设置为FOLLOWER
if (request.term > currentTerm) {
    currentTerm = request.term;
    state = FOLLOWER;
}

发现旧任期避免旧任期节点继续控制集群
控制被人的时候 发送Term ,如果别人Term比自己大 自己操控不了
并且自己退化为FOLLOWER







Follower：从节点
   1.Leader 心跳接送
   2.接收 Leader 的日志复制请求
   3.在选举超时后发起选举

’
3.在选举超时后发起选举
    Foller 一段时间没有接收到心跳就认为Leader 挂了
     
    Foller Term++
    state=Candidate
    votefor=self 
    
    接着向其他节点请求投票





Leader：主节点
    接收客户端请求。
    将请求追加到本地日志。
    复制日志到 Follower。
    判断日志是否达到提交条件。
    通知其他节点提交日志。





Raft 使用多数派机制
    1 需要 1
    3     3//2+1
    5      5//2+1




选举具体过程
NodeA NodeB NodeC

NodeA 
    向 NodeB
    向 NodeB发送心跳



NodeA 宕机



NodeB 
    心跳超时
    Term++
    state=Candidate
    votefor=self 给自己投一票

    NodeB发起投票



NodeB 向NodeC请求投票
NodeC 同意 NodeB 票数 2 超过一半 成为Leader


关键机制:
1.
    不同节点的 Election Timeout 不完全相同。
    Node A: 350ms
    Node B: 500ms
    Node C: 420ms
  

    随机化的超时时间解决 同时发起选举互相分票情况



2.一个Term 一个节点最多投一票
    避免统一任期给多个Candidateto投票

 
 


Log Replication(日志复制)
 1.
 Raft 最核心部分

 例如
SET name "redis"
SET age 18
SET city "Beijing"



Leader 不会讲数据写入到内存而是将先写入到日志



例如日志结构
struct LogEntry {
    int term; // 任期
    int index; // 操作索引
    Command command;// 执行的命令
};



2.Lader 复制日志
  
  RPC 将日志发送给Follower

Follower 接收接收到日志

1.检测Term
2.检测日志是否匹配
3.追加到本地日志
4.返回成功响应

3多数节点复制成功

假设3个节点
A,B 节点复制成功 返回 C 没有返回成功
由于成功数 大于节点办半数 则Leader 可以提交日志



4.Commit：日志提交
  note:日志复制成功，不等于日志已经提交


 
 Raft 中有几个不同的阶段：

Append	追加日志
Replicate	复制到其他节点
Commit	日志被确认提交
Apply	应用日志，执行实际状态变更





客户端操作

    1.客户端写请求
    2.Append 追加日志
    3.Replicate 复制日志到Follower
    4.接收到半数复制成功Commit 日志操作
    5.Apply 引用日志 执行实际状态变更
    6.返回客户端成功


note:Raft 一个细节
    Leader 不能简单的认为只要多数结算用户某条旧任期的日志就可以提交

    Leader 通过复制成功超过半数直接推荐Commit 是必须满足当前Term

    旧任期日志通常通过提交当前任期的日志间接提交


保证Leader 的数据就是当前最新的
这是为了保证 Leader Completeness（领导者完整性）s






Raft 的两个核心 RPC
Raft 主要定义了三个 RPC：
1.请求投票，进行 Leader 选举
2.日志复制，同时承担心跳功能
3.InstallSnapshot	安装快照，压缩日志


1.
struct RequestVoteArgs {
    int term;// 任期
    int candidateId;// 当期着Id
    int lastLogIndex; //候选者最后一条索引
    int lastLogTerm;//候选者最后一条日志的任期
};


// 下面这两参数用于日志落后的节点不允许轻易成为Leader
int lastLogIndex; //候选者最后一条索引
int lastLogTerm;//候选者最后一条日志的任期



// 判断传入过来的日志是否比当前节点日志新
bool upToDate =
    args.lastLogTerm > lastLogTerm ||
    (args.lastLogTerm == lastLogTerm &&
     args.lastLogIndex >= lastLogIndex);




2.
  struct AppendEntriesArgs {
    int term;
    int leaderId;

    int prevLogIndex;
    int prevLogTerm;

    vector<LogEntry> entries;

    int leaderCommit;
};  




// 这两个参数用于日志是否匹配
int prevLogIndex;
int prevLogTerm;


Follower 获取 prevLogIndex，prevLogTerm 和本地当前数据对比看是否匹配


// 改逻辑用于日志冲突错误修复
如果不匹配 拒绝复制
Leader 继续调整复制位置 找到双方匹配的日志位置 在继续复制


3.
如果一个节点长时间离线，Leader 可能已经积累了大量日志。


例如:

Leader:
Index 1 ~ 100000

Follower:
Index 1 ~ 100


有序Follower 长时间未在线 导致数据丢失过多
强制复制开销太大

Raft 引入了snapshot 快照
Follower 可以先接收快照，再同步后面的增量日志




Raft 如何保证数据安全
1.一个 Term 最多有一个 Leader
2.Leader 不会覆盖或删除自己的日志
3.相同 Index 和 Term 的日志，其前面的日志也相同
4.已提交日志一定会出现在后续 Leader 的日志中
5.不同节点不会在同一个日志 Index 应用不同命令



Raft 节点必须持久化关键状态
struct PersistentState {
    int currentTerm;
    int votedFor;
    vector<LogEntry> log;
};




如果未持久化 上面这些关键数据宕机,然后又重启
则会出现 重复投票的情况 这样就会打破在一个任期内只有投一票的约束




```