# nginx2
## 基础知识
### 关键文件目录和命令
```
/etc/nginx nginx 默认配置根


/etc/nginx/nginx.conf 

/etc/nginx/conf.d/
    默认的HTTP 服务器配置

/var/log/nginx
    nginx 默认的日志位置
   
     如果启用了debug 模块 则 ngix 错误日志文件包含错误事件和调试信息

```

### nginx 命令
```

nginx -v 版本信息
nginx -V nginx 版本和构建(build) 参数

-t 差点害死nginx p配置
-T 


-s  signal
   -s  向master 进程发送信号 quit stop reload reopen

   quit 当前请求处理完成后停止
   reload 重新加载配置
   reopen 重新打开日志文件

```

### 使用 include 简化配置



## 高性能负载均衡
```

负载均衡的协议

HTTP
TCP
UPD



````