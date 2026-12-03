# debugger
## gdb 启动
```c
gdb ./test


原理



gdb 
    pid_t pid=fork();

    if(pid==0){
        // 子进程

        ptrace(PTRACE_TRACEME)
        execve("./test")
        // 加载目标程序
        // 触发 exec 相关的调试停止
    }else{
        GDB 收到子进程停止事件
        开始控制程序
    }

```

###  ptrace
```c
#include <sys/ptrace.h>

long ptrace(enum __ptrace_request request,
            pid_t pid,
            void *addr,
            void *data);

            


enum __ptrace_request request,

PTRACE_TRACEME	当前进程允许父进程跟踪自己
PTRACE_ATTACH	附加到一个已经运行的进程


PTRACE_CONT	继续执行
PTRACE_SINGLESTEP	单步执行一条机器指令


PTRACE_GETREGS	读取寄存器（架构相关）
TRACE_SETREGS	修改寄存器

PTRACE_PEEKDATA	读取目标进程内存
PTRACE_POKEDATA	修改目标进程内存



// 读取子进程寄存器信息
struct user_regs_struct regs;
ptrace(PTRACE_GETREGS, pid, NULL, &regs);



```

### GDB 断点怎么实现的
```c



软件通过修改目标程序的机器指令实现


int3 指令 CC

例如;

地址       指令
0x401000   55
0x401001   48
0x401002   89
0x401003   e5



设置断点
地址       指令
0x401000   CC
0x401001   48
0x401002   89
0x401003   e5

当CPU 执行到指令时CC的时候会触发断点异常,OS 通知调试目标进程发生停止事件


GDB 收到停CC 事件
1.恢复原指令
2.调试指令执行位置
3.让程序继续执行

```

### GDB 为什么能显示变量名称
```
DWARF 调试信息


gcc -g  -0O
-g 生成调试信息 


查看调试信息
readelf --debug-dump=info ./test


objdump -d -S ./test


查看ELF 节
readelf -S ./test



DWARF记录和变量,类型函数 和源码行号 与机器地址之间的关系 

```