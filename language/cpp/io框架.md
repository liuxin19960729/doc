# io 框架
```

应用层
    std::cin
    std::cout
    std::cerr
    std::ifstream
    std::ofstream


Stream 层
    std::istream
    std::ostream
    std::iostream



缓冲区层
    std::streambuf
    std::filebuf
    std::stringbuf

系统接口层
    read
    write
    open
    close

Linux Kernel 层
    VFS
    PageCache
    文件系统
    设备驱动


```

## 最底层的 read 和 write 系统调用
```

标准的输入输出
    stdin
    stdout
    stderr
    
open 打开的文件 返回的文件描述符


note:
    系统调用不复杂C++ 格式化输出能力




C++ 层需要做的
1.整数转字符串
2.字符串格式化
3.缓冲区管理
4.输出错误状态
5.向底层设备写入数据
```

## C 标准IO:FILE fread rwrite
```c

FILE * 是 C 库定义的I对象


FILE
    fd
    用户状态缓冲区
    当前读写位置
    EOF 状态
    错误状态

````
## C IO 的缓冲机制
```C
_IOFBF	全缓冲
_IOLBF	行缓冲
_IONBF	无缓冲




 int setvbuf(
                   FILE *restrict stream, char buf[restrict size],
                   int mode, size_t size);


mode 缓存模式



setvbuf(fb,nullptr,_IOFBF,4096)

缓冲区满了 调用fflush fclose


例:
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{   
    setvbuf(stdout, NULL, _IOLBF, 0);
    // setvbuf(stdout, NULL, _IOFBF, 0);
    printf("Hello World\n");
    _exit(1);
    return 0;
}


小实验 设置 stsout  _IOFBF 
打印hello wrold 
_exit(1) 终端不会输入hello World


_IOLBF 设置 会输入hello World
```

## C++ IOStream 的核心架构
```cpp
ios_base 
    	IO 格式控制、状态标志、locale 等
    
basic_ios
    管理流的状态、关联的缓冲区


basic_istream	输入操作
basic_ostream	输出操作
basic_iostream	同时支持输入和输出
basic_streambuf	管理字符缓冲区和底层数据传输

note：
     记住这句话
     Stream 负责IO操作和格式化,Streambuf 负责字符缓冲区和数据传输
    



继承关系

ios_base 
basic_ios
basic_istream
basic_ostream
basic_iostream





c++ 标准库预先提供的全局流对象
std::cout 是 std::ostream 类对象
std::in 是 std::istream 类对象



std::ostream
    格式化输出
    类型转换
    向缓冲区写入数据
    错误状态管理

std::istream
    从缓冲区读取数据
    类型转换
    格式化出入
    错误状态管理
```
## 最重要的部分：streambuf
```cpp
std::basic_streambuf
字符类型是char 对应


例如:


std::count<<"hello"
如果每次输出一个字符

write(stdout,"h",1)
write(stdout,"e",1)
write(stdout,"l",1)
...
...



这样调用效率太低会调用太多次系统调用


c++ 使用

ostream ->stream_buf-> buf+ 底层设备

"hello" 写入 buf, 在将数据传入到底层设备




      char_type*
      pbase() const { return _M_out_beg; }

    输出缓冲区起始位置


      char_type*
      pptr() const { return _M_out_cur; }


    当前写入位置


      char_type*
      epptr() const { return _M_out_end; }


    输出缓冲区结束位置


```

## C++ 文件 IO：ifstream、ofstream
```



std::ifstream	文件输入
std::ofstream	文件输出
std::fstream	文件输入和输出



底层缓冲区类型是std::filebuf
std::filebuf 继承  streambuf





内存缓存区
std::stringbuf


```

## 为什么可以重载 >
```cpp
std::cout << 100;



1.当亲自己类实现 operator <<


std::ostream& operator<<(std::ostream& os,
                         const Person& person)
{
    os << "name: " << person.name;
    os << ", age: " << person.age;

    return os;
}



note:
     operator<< 实现函数 返回 std::ostream&
     主要是为了 
     std::count<<person<<1<<std::endl;


```

## 八、几个容易混淆的 IO 概念
```
std::endl;

1.写入换行
2.flush



cin 为什么有时候会刷新 cout？

默认情况下 cin 与cout 存在关联
输入操作之前输入流会刷新管理的输处流,确保信息能够显示出来


# 解除这总关联
std::cin.tie(nullptr);





sync_with_stdio(false)
它用于关闭 C++ 标准流与对应 C 标准 IO 流之间的同步。
通常可以减少同步开销，但关闭同步后，不应该再假设 printf 和 cout 混合输出时保持原来的顺序。







```


## code

## class ios_base
[code](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/bits/ios_base.h)
```cpp
IO 格式控制、状态标志、locale 等

```

## basic_ios
[code](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/bits/basic_ios.h)
```cpp
管理流的状态、关联的缓冲区
template<typename _CharT, typename _Traits>
    class basic_ios : public ios_base


```

## basic_ostream
[code](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/bits/ostream.h)
```cpp
 class basic_ostream : virtual public basic_ios<_CharT, _Traits>


```