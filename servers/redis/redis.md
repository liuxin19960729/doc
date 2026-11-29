# redis

## 安装
```
Ubuntu 26.04


apt-get update
apt-get install -y sudo
sudo apt-get install -y --no-install-recommends \
    ca-certificates \
    wget \
    dpkg-dev \
    gcc \
    g++ \
    libc6-dev \
    libssl-dev \
    libcrypt-dev \
    make \
    git \
    python3 \
    python3-pip \
    python3-venv \
    python3-dev \
    unzip \
    rsync \
    clang \
    lld \
    llvm \
    automake \
    autoconf \
    libtool \
    cargo




在虚拟环境中使用 pip3 安装受支持的 CMake 版本（Ubuntu 强制执行 PEP 668 ），并将其链接以便系统范围访问。

python3 -m venv /opt/cmake-venv
/opt/cmake-venv/bin/pip install cmake==3.31.6
sudo ln -sf /opt/cmake-venv/bin/cmake /usr/local/bin/cmake
cmake --version






http://download.redis.io/releases/redis-8.12.0.tar.gz


设置必要的环境变量
cd /usr/src/redis-<version>
export BUILD_TLS=yes
export BUILD_WITH_MODULES=yes
export INSTALL_RUST_TOOLCHAIN=yes
make -j "$(nproc)" all





# 将redis 安装到默认位置
sudo make install

redis-server: /usr/local/bin/redis-server
Module .so directory: /usr/local/lib/redis/modules/





数据存储位置
/var/lib/redis

日志
/var/log/redis


# 配置文件
/etc/redis/redis.conf

```
## Manage Redis
### Redis administration
#### overcommit_memory
```
Redis 大多数压力测试和生产部署都是在Linux上进行的


/etc/sysctl.conf
vm.overcommit_memory = 1

作用:允许 Linux 更积极地接受内存分配请求，避免 Redis 在执行 fork() 时因为内存申请检查而失败。

BGSAVE：后台生成 RDB 快照。
BGREWRITEAOF：后台重写 AOF 文件。
其他需要创建子进程的后台操作。



malloc(10*1024*1024*1024)
note:
    申请10GB 内存 并不代表系统立即拿出10GB物理内存


cat /proc/sys/vm/overcommit_memory

0:启发式内存超额承诺，内核自行判断是否允许
1:始终允许内存超额承诺
2:严格限制内存超额承诺


redis 为什么需要设置为1


Redis 主进程 (8GB)


fork()
    子进程 8GB

linux 机制 Copy on Write(写时赋值)

fork()
    1.子进程继承父进程虚拟空间地址
    2.父进程暂时共享那个像物理内存页面
    3.父进程修改某个页面时,内核才赋值对应页面


Redis:
   执行BGSAVE(后台生成 RDB 快照) 的时候
   1.父进程处理客户端请求
   2.子进程负责写入RDB 文件

    两个进程尽可能共享物理内存




overcommit_memory
    如果内存 overcommit 策略过于严格，内核可能因为无法承诺所需的内存而拒绝 fork()




临时生效
sudo sysctl vm.overcommit_memory=1
sysctl vm.overcommit_memory



永久生效
sudo vim /etc/sysctl.conf
vm.overcommit_memory = 1
sudo sysctl -p




查看是否生效

redis-cli INFO memory



总结:

1.redis fork() 子进程用于 RDB AOF 的写入
2.vm.overcommit_memory=1 允许内核超额承诺内存 减少 fork() 失败
3.copy on write 机制 父子进程共享物理内存 父进程尽量做请求的接入不写内存 减少复制 尽量共享内存


 

```

#### 关闭 Linux 的透明大页功能
```
Transparent Huge Pages，THP


THP 会导致 redis 出现额外内存开销和延迟抖动
尤其是在使用 fork()、RDB 持久化和 AOF 重写时。



普通页 4kb
Huge Page 2MB
普通架构大页 1GB

THP 就是内核尝试自动将多个普通页合并为大页的机制


fork() 之后 父进程Copy on Write 
普通写只需要复制4kb,而Huge 复制2MB

会造成 内存突然增多 redis 延迟抖动和 RDB和AOF 重写期间性能下降



查看当前状态
cat /sys/kernel/mm/transparent_hugepage/enabled


echo never > /sys/kernel/mm/transparent_hugepage/enabled

never 禁止
always 开启 内核尽可能自动使用
madvise  只有程序通过 madvise() 建议使用时才使用 THP

```

####  Memory
```
确保启用交换分区 交换分区的大小等于系统内存总量


note:
    果 Linux 系统未配置交换分区，而 Redis 实例意外占用过多内存，则 Redis 可能因内存不足而崩溃，或者 Linux 内核的 OOM killer 机制可能会终止 Redis 进程。启用交换分区后，您可以检测到延迟峰值并采取相应措施。



查看当前内存和swap
free -h



查看物理内存
grep MemTotal /proc/meminfo


查看Swap 文件大小
swapon --show 


单位 MB

awk '/MemTotal/ {
    printf "%.0f\n", $2 / 1024
}' /proc/meminfo


创建swap 文件 
sudo fallocate -l 8G /swapfile


sudo fallocate -l 8G /swapfile

格式化为 Swap
sudo mkswap /swapfile



启用
sudo swapon /swapfile

查看swap 挂载
swapon --show


# 删除挂载
swapoff /swapfile

```

##### maxmemory 显示设置
```
确保系统接近内存限制 Redis 会报告错误而不是直接失败


maxmemory 设置应考虑 Redis 除数据之外的其他开销以及碎片开销
因此，如果您认为有 10 GB 的可用内存，则应将其设置为 8 或 9。


redis.conf
maxmemory 



note:
   RDB 或 AOF 写入磁盘时 如果次数还有业务仍然在写数据 则COW(Copy on Write) 则使用数据可能用到平时的2倍



```
#### daemonize
```
note:
    redis 运行在进程管理工具下应该设置 
    
    redis.conf
    
    daemonize no




redis 开机启动配置

sudo systemctl enable redis-server


# 立即启动
sudo systemctl start redis-server

sudo systemctl enable --now redis-server



sudo vim /etc/systemd/system/redis.service



redis [Unit]
Description=Redis Server
After=network.target

[Service]
Type=simple
ExecStart=/usr/local/bin/redis-server /etc/redis/redis.conf
ExecStop=/usr/local/bin/redis-cli shutdown
Restart=always
RestartSec=3
User=redis
Group=redis

[Install]
WantedBy=multi-user.target



```
#### Replication
```
如果使用 replication,即使禁用持久化，Redis也会执行RDB 的保存操作


（这不适用于无盘复制。）如果主服务器上没有磁盘使用，请启用无盘复制。



note:
    如果使用了replication 确保master 已经开启持久化,或
    如果没有持久化则不会崩溃重启,否则重启master 为空 则slave 数据也会被清除


