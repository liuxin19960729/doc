# ld.so
```
1.execve(2)
2.内核识别ELF
3.读.interp(PT_INTERP 段里的字符串路径)
4.内核映射ld.so并移交控制权
5.ld.so 装载依赖/重定位/跑初始化
6.跳转到程序入口(_start)


两个名字
ld.so 处理a.out(历史格式)
ld-linux.so*处理ELF(/lib/ld-linux.so.1) 对应libc5,/lib/ld-linux.so.2对应的是 glibc2

二者行文相同 共用 ldd(1) ldconfig(8) /etc/ld.so.conf


两种运行方式

1.间接:水表跑一个动态链接程序,ld.so 自动被内核带起(此时不能给它传命令行选项)

2.直接:/lib64/ld-linux-x86-64.so.2 [OPTIONS] [PROGRAM [ARGS]]（x86-64 上的实际路径；/lib/ld-linux.so.* 是 man page 的通用写法



只有 -static 链接的二进制不需要它



依赖解析：五级搜索顺序（DESCRIPTION 核心


1.DT_RPATH
    仅当 DT_RUNPATH 不存在时生效（已废弃）

2.LD_LIBRARY_PATH	secure 模式下被忽略

3.DT_RUNPATH
    只管直接 DT_NEEDED，不传递给子依赖——这是与 RPATH 的本质区别‘

4./etc/ld.so.cache
    ldconfig 编译时候清单
    -z nodefaultlib 链接时跳过默认路径条目；hwcap 目录中的对象优先

5./lib/   /usr/lib

    部分 64 位架构是 /lib64 → /usr/lib64；-z nodefaultlib 时整步跳过

RPATH 是老式的全局基础, RUNPATH 是新式"只认直接依赖,链接期 -Wl,-rpath,... 生成哪种取决于 dtags（现代发行版默认 new dtags → DT_RUNPATH）。



动态字符串token






     

```