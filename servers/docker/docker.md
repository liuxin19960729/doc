# docker
## 卸载旧版本
```
1.

sudo apt remove $(dpkg --get-selections docker.io docker-compose docker-compose-v2 docker-doc docker-buildx podman-docker containerd runc | cut -f1)

note:
   存储在/var/lib/docker 中的镜像,容器和卷和网络 会在卸载Docker时被自动删除



2.
卸载 Docker Engine、CLI、containerd 和 Docker Compose 软件包：
sudo apt purge docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin docker-ce-rootless-extras




主机上的镜像、容器、卷或自定义配置文件不会自动删除。要删除所有镜像、容器和卷
sudo rm -rf /var/lib/docker
sudo rm -rf /var/lib/containerd



sudo rm /etc/apt/sources.list.d/docker.sources
sudo rm /etc/apt/keyrings/docker.asc


```
##  Installation
```
# Add Docker's official GPG key:
sudo apt update
sudo apt install ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
    install 复制文件并设置权限
    -d  创建目录 如果文件已经存在不保存 直接成功


sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc

# Add the repository to Apt sources:
sudo tee /etc/apt/sources.list.d/docker.sources <<EOF
Types: deb
URIs: https://download.docker.com/linux/ubuntu
Suites: $(. /etc/os-release && echo "${UBUNTU_CODENAME:-$VERSION_CODENAME}")
Components: stable
Architectures: $(dpkg --print-architecture)
Signed-By: /etc/apt/keyrings/docker.asc
EOF

sudo apt update




# 最新版本安装
sudo apt install docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin


# 安装执行版本
# 列举可安装版本
apt list --all-versions docker-ce

VERSION_STRING=5:29.10.1-1~ubuntu.24.04~noble
sudo apt install docker-ce=$VERSION_STRING docker-ce-cli=$VERSION_STRING containerd.io docker-buildx-plugin docker-compose-plugin



# 查看docker 状态 检测是否运行
sudo systemctl status docker

# 手动启动Docker 
sudo systemctl start docker



# 运行hello-world 验证docker 是否安装成功
sudo docker run hello-world

```

### ubuntu ufw 防火墙问题
```

note:
    Docker 和 ufw 使用防火墙规则导致他们不兼容

    原因:
    当您使用 Docker 发布容器端口时,进出该容器的端口会在ufw设置之前被从定向(也就是说端口从定向发生在ufw设置之前)



解决方法
    使用iptables 来设置防火墙规则


    note:不要同时混用 iptables 和 ufw，否则规则会冲突

```
## 非Root 用户身份挂历Docker
```
Docker 守护进程bind Unix Sockt,默认情况下是root 用户拥有Unix socket



Docker 守护进程启动的时候 会创建一个可供docker 组成员访问的unix 套接字


非root用户执行docker 命令

1.将哦那个户添加到docker 组
    创建docker 组
    sudo groupadd docker
    将你用户名添加到docker 组
    sudo usermod -aG docker $USER
    激活组的更改
    newgrp docker

2.按需访问 docker 用户组 通过进入受密码保护的、启用了 Docker 的 shell。
    
    创建docker 组
    sudo groupadd --force docker

    如果您的用户是 docker 用户组的成员，请移除其成员身份
    sudo gpasswd --delete "$USER" docker

    
    id -nG   或者 groups 
    确保当前用户不在docker 组


    为 docker 组设置专用密码
    sudo gpasswd docker 



    启动一个docker 组的 shell
    newgrp docker 




# 禁用密码禁止使用共享密码 要求使用已配置的组成员身份
sudo gpasswd --restrict docker




note:
gpasswd 管理本地 /etc/group 和 /etc/gshadow 文件。使用 LDAP、NIS 或其他身份服务的系统需要该服务的组管理机制。

```

## systemd 配置启动时Docker 自动启动
```

#开启
sudo systemctl enable docker.service
sudo systemctl enable containerd.service



# 停止
sudo systemctl disable docker.service
sudo systemctl disable containerd.service


```
## 配置默认日志驱动程序
[docker_log](./docker_log.md)
```
Docker 默认的日志驱动程序 json-file 

json-file 日志文件睡着文件扩大 会导致 服务器磁盘资源耗尽


1.开启log rotation



2.使用备用的日志驱动程序

3.使用日志驱动程序将日志发送到远程日志聚合器。

```
## Docker 入门
```
容器将应用程序和所一例的一切到解决执行环境不一样出现的问题
```
### 什么是容器
```
容器是计算机上一个独立的进程,它在自己隔离的环境运行
1.用于自己文件系统
   自身OS 系统文件
   自身环境相关文件

2.它对系统有自己的理解
    它看到的是自己的进程、自己的网络接口和自己的主机名
3.我们可以对容器设置限制(CPU 内存 等资源限制)
```
### 容器和虚拟机
```
容器只是进程,同一台机器的所有容器都共享机器内核


notn:
    Mac 和 Windows 运行Docker Desktop  实际上运行一个Linux 虚拟机
    因为Linux 容器 共享主机内核

```

### 什么是Image
```
镜像就是一个容器包含的所有文件
    OS 系统文件 
    语言运行时环境
    应用程序依赖项 和代码
    ...



镜像是不可变的
镜像的层级
    OS层
    应用程序环境层(NodeJs Python Java ...)
    应用程序依赖库 (node_modules  jar )
    ....




note:
    容器的可写层属于容器 如果容器删除了 则写书的数据也删除
    要想将数据保存 则需要将数据存储在容器外部,将数据保留在卷饼挂载在容器




Dockerfile:
    用于构建自己的镜像
 
```
### 镜像的来源
```
镜像仓库:
    任何有访问权限的用户都能拉取镜像


Docker Hub ( docker.io ) 是 Docker 的公共镜像仓库，也是默认的镜像仓库



仓库名称 第一部分是命名空间


docker.io/library/node:22-slim

docker.io  library 叫做命名空间



# 下载拉取镜像
docker pull xxxx




note:
    公共仓库任何人都能来取
    私有仓库止呕你授权的用户才能拉取

```

### Images you can trust
```
library 空间


```
## 运行你的第一个容器
```

docker run 
-d 在后台启动一个容器
--name 命名
-p 
-e 环境变量





docker ps 
-a 查看所有容器


docker logs


docker exec
     在运行中的容器运行命名




# 查看有哪些镜像
docker image ls 

```

### 启动容器
```

docker run -d --name todo todo-app
-d 后提运行

--name 为容器指定名字

todo-app 镜像名称

docker ps
列出所有运行的容器


docker logs todo
日志答应查看
```
### 端口发布
```

docker rm -f todo
停止并删除容器

docker run -d --name todo -p 3000:3000 todo-app

-p  HOST_PORT:CONTAINER_POR

docker ps


```

### 每个容器都有自己的数据
### 查看运行中的容器内部
```

docker exec name/Id  shell commond



交互模式 连接到容器
docker exec -it name/ID bash


```
### 使用环境变量配置应用程序
```
docker rm -f todo-2
删除容器


docker run -d --name todo-2 -p 8080:3000 -e SQLITE_DB_LOCATION=/tmp/todos/todo.db todo-app

-e KEY=VALUE 执行环境变量


--env-file 执行环境变量文件


```
### 停止、启动和移除
```
docker stop name/id
     可写层和配置保留
docker ps 
    显示所有正在运行的容器
docker ps -a 
     显示所有容器包含停止

docker start name/id
    运行

```

### Clean up
```
docker rm name/Id
    删除容器

docker rm -f name/Id  ...
    -f 异步完成停止和删除操作

```

## Keep data with volumes and bind mounts
```

-v volume 名字:容器内出现的位置
   
   此时 volume 名字在 系统中不存在创建一个新的
   如果存在 使用旧的挂载上去




docker volume ls 
    查看所有 volume 名字
docker volume inspect volume_name
    查看volume 信息
docker volumne rm  volume_name
    删除 volume 名字



Mountpoint 是volume 所在的位置


--mount type=volume,src=volume_name,dst=/app/db


```
### 通过绑定挂载共享目录
```
docker run -d -p 3000:3000 --name todo -v "$(pwd)/data:/etc/todos" todo-app


-v "$(pwd)/data:/etc/todos"
在当前目录下创建一个 data 目录，并将其挂载到 /etc/todos


note:
    挂载前先自己创建目录因为-v会自动创建目录这样就会创建一个所有者为root 的目录 导致删除目录非常玛法 --mout 会拒绝启动容器

```

### 将挂载点设置为只读
```
容器可以修改或删除绑定挂载目录中的任何内容，因为该目录属于您。如果容器只需要读取文件（例如配置文件），请在挂载点末尾添加 :ro 将其设置为只读




-v "$(pwd)/data:/etc/todos:ro"



```

### Choose between a volume and a bind mount
```

```
### Clean up
```
docker rm -f name/id

docker volume rm  volume_name

rm -rf data

docker volume ls 

```

## Run a multi-container app with Compose
[link](https://docs.docker.com/compose/how-tos/file-watch/)
### Decide what goes in which container
```
通常的做法是每个容器运行一个进程
例如
Mysql 容器 + 应用程序 容器

```

### Connect them by hand
```
用户自定义网络 （即您自己创建的网络）会为其上的每个容器在其容器名称下创建一个 DNS 条目

docker network create todo-net


默认情况下Docker 容器网络隔离的 可以创建自定义网络 可以将多个容器接入同一个网络让它们互相通信





# 指定网络 
docker run --network todo-net


应用程序访问 使用 --name 指定的容器名就可以了


```

### Write it down in compose.yaml
```yaml

mkdir todo-compose
cd todo-compose
touch compose.yaml


services:
  app:
    image: todo-app
    ports:
      - 3000:3000
    environment:
      MYSQL_HOST: mysql
      MYSQL_USER: root
      MYSQL_PASSWORD: secret
      MYSQL_DB: todos
    depends_on:
      mysql:
        condition: service_healthy

  mysql:
    image: mysql:9.3
    environment:
      MYSQL_ROOT_PASSWORD: secret
      MYSQL_DATABASE: todos
    volumes:
      - todo-mysql-data:/var/lib/mysql
    healthcheck:
      test: ["CMD", "mysqladmin", "ping", "-h", "localhost"]
      interval: 5s
      timeout: 5s
      retries: 5

volumes:
  todo-mysql-data:




services:
    服务名
    app 和 mysql
    取代了 命令输入 --name

image:
    要运行的镜像


ports:
    -p
environment:
    -e

volumes:
    -v

depends_on:
    mysql:
        condition: service_healthy

告诉 Compose 在 mysql 健康之前不要启动




healthcheck:
    定义mysql 的健康状态
   
Docker 运行 每 5 秒向容器内部发送一次 mysqladmin ping ，如果服务响应，则表示服务运行正常。如果没有健康检查，Compose 只能等待容器启动，而容器启动发生在 MySQL 接受连接之前。




note:
    文中没有 --network 配置
    Compose 会为每个项目创建一个网络配置文件，并将每个服务放在其中，因此服务名称无需额外配置即可解析。



```
### 使用一条命令启动应用程序
```
docker compose up -d

创建网络
创建卷
创建 mysql+ app 服务


docker compose ps
docker compose logs app




docker compose down 会移除项目容器 和网络


移除容器和网络和 volume 
docker compose down --volumes

```

### Compose 为您做了什么
```
1.自动创建了网络(docker network create)

2.网络上可解析的服务名称

3.depends_on  依赖健康检查


4.docker compose down
    or docker compose down --volumes
自动清理 网络 容器 和 volume(可选)




docker compose up --watch

--watch 标志 启用“编写监视”功能，将您对源文件的编辑复制到运行中的代码块中。 容器功能可以让应用在你操作时自动重新加载。完成此操作不需要它。


```

## Write your first Dockerfile
```
Dockerfile:docekr 读取该文件会生成一个镜像


你的应用程序、它的依赖项以及它所需的运行时环境都被打包在一起。任何安装了 Docker 的人都可以运行这个镜像，并获得与你构建的完全相同的结果

```

## What a Dockerfile is
```
1.所用语言环境的基础镜像选择
2.将其复制到应用程序中并安装依赖
3.描述其运行方式



from
    选择要构建的基础镜像

WORKDIR
    设置镜像内部后续指令运行的目录。如果该目录不存在，则创建它


COPY
    将项目中的文件复制到镜像中

RUN
    在构建过程中运行命令，例如安装软件包。其结果保存在镜像中

EXPOSE
    记录应用程序监听的端口。这是文档，不会公布端口号

CMD
    设置容器从镜像启动时运行的默认命令




RUN 构建执行 输出写入镜像
CMD 容器启动时执行


```
### Write the Dockerfile
```
FROM node:22

官方 nodejs 22 镜像


WORKDIR /usr/local/app
    工作目录


COPY backend ./


   复制 backend 目录到 工作目录

    note:
        backend 项目路径
        ./ 镜像工作路径


RUN npm ci
    构建过程中执行 npm ci 


npm npm ci 会按照 package-lock.json 中指定的版本进行安装，因此每次构建都会获得相同的软件包。



EXPOSE 3000
CMD ["node", "src/index.js"]


告诉程序绑定端口 3000
CMD容器在启动程序时运行应用

```
### Build the image
```
docker build -t todo-app .
docker image ls todo-app


1.如果没有拉取过node:22 会先拉取node:22
2.npm ci 下载程序依赖



-t todo-app
    添加一个 todo-app:latest 标签


. 构建上下文

```
### The build context and .dockerignore
```
Docker 不会直接去读你的文件,在构建过程中运行builder 组件

docker build 会将目录副本发送给它，. 表示当前目录
COPY 只能访问上下文内文件



防止敏感文件信息copy 到镜像中



.dockerignore 文档包含了 node_modules内容
    node_modules

node_modules 目录阻止进入


note:
.dockerignore 中列出的文件或文件夹，在构建时不会出现在“构建上下文”中，因此 Dockerfile 里的 COPY 或 ADD 指令无法操作它们



```

### CMD and ENTRYPOINT
```

docker run --rm todo-app node --version

--rm 
    在容器退出后立即删除

docker image inspect --format '{{json .Config.Entrypoint}} {{json .Config.Cmd}}' todo-app



ENTRYPOINT docker-entrypoint.sh

docker-entrypoint.sh 会进行一些简单的设置，然后运行它接收到的任何内容



CMD 
   容器运行执行命令





#在镜像中设置环境变量
ENV:
    NODE_ENV=production




USER
    参数决定后续指令和容器运行所用的用户
    默认root 运行


```
### Clean up
```
docker rm -f  name 

移除容器
-f 先停止容器



```
## How image layers and the build cache work
### Look at the layers
```
镜像是分层的
Dockerfile 中每条修改文件的指令都会生成一个层级，并且一旦创建，该层级便不会再发生变化



 会列出镜像的所有层，最新层排在最前面。-- --format 此处的选项仅保留两列：创建每一层的指令和 该层的大小。

docker image history --format 'table {{.CreatedBy}}\t{{.Size}}' image_name








FROM node:22
    实际上是在NodeJs 镜像层上创建了我的镜像




RUN npm ci

    node_modules 202 MB 下载


COPY backend ./
   只复制 323 KB


EXPOSE CMD 没有执行任何浪费时间操作

```

### Layers are shared between images
```
镜像层是只读的

下面的层都是可写层


```
### Watch the cache at work
```
由于层级结构始终不变，Docker 可以将每次构建步骤的结果保存在其构建缓存中，并在下次构建时重复使用。无需任何更改即可再次构建



一旦某个步骤重新运行，其后的每个步骤也会重新运行


例如  优化

COPY backend/package.json backend/package-lock.json ./
RUN npm ci
COPY backend/src ./src


如果每次代码改变依赖不改变  就可以使用缓存 就非常快


```

### What to remember
```
构建缓存会按照 Dockerfile 的顺序，从上到下逐步执行
请按照变化最小到最大顺序编写




1.基础镜像
2.依赖文件
3.依赖下载
4.源码

...





```