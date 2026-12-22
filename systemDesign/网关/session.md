# session
```
uid:用户省份id
sid:socket id 连接id


登录前
map[uid]==null



登录 返回 uid 

if(map(uid)){
    send kick uid
    process.nextTick(()=>{
        sockt=sockMap[id]
        sockt?.clsose()
    })
}else{
    map[uid]=sid
}







```

## skynet 管理 agents
```
agentMgr 服务
    localPlayerMap={}

    key:payerid 玩家id
    value Object
        node:玩家 gateway和 agent 所在 节点
        agent:agent 服务id
        stutus: 状态
        gate 该玩家对应的gateway 服务id




login 服务服务向agentMgr 服务请求登录


1.登录仲裁:判断玩家是否可以登录
2.顶替已在线玩家
    先把在线玩家踢下线
3.记录在线信息:创建新的mgplayer 对象记录
4.nodemgr 创建agent 服务 





reqlogin(source,playerid,node,gate){
    local mplayer=localPlayerMap[playerid]
    // 正在执行登出流程
    if(player?.status===STATUS.LOGOUT){

        return false;
    }

    // 正在执行登录流程
    if(player?.status==STATUS.LOGIN){

        retrun false;
    }

    //在线顶替
    if(player){
        player.status=LOGOUT
        kick old player
        agent service exit
        //向客户端发送 playerid 下线
        agte send playerid kick
        agate kick

    }

    player=newPlayer()
    palyer.status=STATUS.LOGIN

    player[playerid]=player;

    加载数据 初始化用户 

    player.status=Game;


    // 上线

    
}



```