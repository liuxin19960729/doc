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