# Assembly
```
AT&T
1.
mov src ,dst

2.
%寄存器
3.
$立即数
4.
内存操作
    disp(base,index,scale)



5.间接简介跳转/调用在前面加*
        call/jump

```

## main 函数 精读
```

0000000000001149 <main>:
    1149:	f3 0f 1e fa          	endbr64
    114d:	55                   	push   %rbp
    114e:	48 89 e5             	mov    %rsp,%rbp
    1151:	48 8d 05 ac 0e 00 00 	lea    0xeac(%rip),%rax        # 2004 <_IO_stdin_used+0x4>
    1158:	48 89 c7             	mov    %rax,%rdi
    115b:	e8 f0 fe ff ff       	call   1050 <puts@plt>
    1160:	b8 00 00 00 00       	mov    $0x0,%eax
    1165:	5d                   	pop    %rbp
    1166:	c3                   	ret




lea    0xeac(%rip),%rax  

    disp(base,index,scale)


disp (偏移)
    0xeac

base(基地址)
    %rip

index/scale 没有 省略不写


%rax 存储的是地址值
%rax=0xeac+%rip
    %rip =0x1158
    =0x1158+0xeac=0x2004


objdump -s -j .rodata test1
   查看 .rodata 段的数据


call   1050 <puts@plt>
note:
    1050 没有 $
    $1050 表示的是数字 ,没有$表示的是地址




call 1050
   栈 压入  1160 地址  rsp-=8 ;[rsp]=0x1160
    跳转到 1050 地址
 %rdi 值 是存入第一个参数的值
    

mov    $0x0,%eax
    %rax 自动清零 所以只需要设置 %eax 为0 表示返回0





问题

1.
0xeac(%rip),%rax  为什么使用的是下一条指令地址?

结论
    rip 在当前指令里面取值 rip 不是指当前指令地址而是指下一条指令地址


    CPU 执行一条指令流程
    1.取指令
    2.rip += 指令长度 (rip 指向下一条指令)
    3.译码  里面rip 此时的值已经变为 下一条指令的地址



```

### Sys V x86 ABI
```

SysV ABI 约定

x86-64        rdi   rsi   rdx   r10   r8    r9    -
x32           rdi   rsi   rdx   r10   r8    r9    -

第7个参数开始 从左往右压栈


rax 是返回值 

```