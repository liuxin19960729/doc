# docker log
## JSON File logging driver
[link](https://docs.docker.com/engine/logging/drivers/json-file/#options)
```json
默认情况下，Docker 会捕获所有容器的标准输出（以及标准错误

例如

{
  "log": "Log line is here\n",
  "stream": "stdout",
  "time": "2019-01-01T11:11:11.111111111Z"
}


JSON File  基于文件存储,这些文件仅供 Docker 守护进程访问。使用外部工具与这些文件交互可能会干扰 Docker 的日志系统并导致意外行为，因此应避免这样做。
```

### 使用
```json
要将 json-file 设置为默认日志驱动


daemon.json

{
  "log-driver": "json-file",
  "log-opts": {
    "max-size": "10m",
    "max-file": "3"
  }
}


现有容器不会自动应用新的日志配置  重启docker 服务才能更改创建的容器生效



使用下面方法为特定溶析设置日志记录驱动程序
docker run \
      --log-driver json-file --log-opt max-size=10m \
      alpine echo hello world

```

### Options
```json

--log-opt max-size=10m

日志文最大大小
单位: k,m,g
默认值 -1 不限制



--log-opt max-file=3

日志文件最大数量 

max-file 默认 1 

note:
     max-size 和 max-file 同时设置才有效



--log-opt labels=production_status,geo

启动 Docker 守护进程时生效。以逗号分隔的日志相关标签列表，此守护进程接受这些标签。用于高级日志标签选项。 .




--log-opt env=os,customer

启动 Docker 守护进程时生效



.....





docker run -it --log-opt max-size=10m --log-opt max-file=3 alpine ash

每个日志文件不超过10m 该容器最多3个日志文件

```