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