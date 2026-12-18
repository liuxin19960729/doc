# cpp
```cpp


编译器会先编译每个文件,将每个文件编译成 xxx.o 的文件

声明:承诺编译器别出有一个叫xxx的函数或变量或类的的定义

连接器: 将多个xxx.o 合并成 可执行文件 
        将符号连接到对应实现的位置

```

## 编译
```cpp
每个cpp 文件都是一个编译单元 将每个编译单元编译成xxx.o 文件



1.预处理
    #include  打开头文件 将头文件内容放在对应的位置
    #define
    #if
    #endif
    
2.分析抽象语法树

3.翻译为机器代码


```

## 链接
```cpp
找到每个符号和函数 连接在一起 生成可执行文件


// 该函数只在该*cpp 里面使用
static void func(){}



```
## C++ 变量和基本数据类型
```cpp

int [-2^31,2^31-1]

unsigned int 
    [0,2^32-1]


char(1 byte) short(2byte) int long  long long 
    long 大小具体看编译器


char 通常表示字符

float double

bool  (1byte)
     0 false  非 0 true


// sizeof 查询类型占用空间大小
sizeof(bool) 空间多大


```
## C++ 函数和调用机制
```cpp

返回类型 函数名(参数){
    函数体
}

调用函数 编译器 生成调用 call 指令 压栈 ....跳转 
过渡的函数调用也是非常浪费性能

```
## C++ 头文件和声明组织
```cpp
1.声明


#pragma once 预处理指令
    防止在单个编译单元多次引入该文件




#include<>
    用于搜索方式取搜索 对应的头文件名
#include""
    相对于当前文件的文件


```

## 如何在vs中高效调试
## 条件语句
```
1.条件求值
2.进入对应的分支

if 本生就是在做数值检测
    0 为false 非 0为true




if(ptr)  //判断 ptr 是否是有效值



else if 不是某个语法 

条件分支本质就是 if else

例如

if(x){

}else if(y){


}


其实本质就是

if(x){

}else{
    if(y){

    }
}

```
## c++ for 和 while
```cpp
for(变量声明;条件;迭代器){


}

// 例如

for(int i=0;i<5;i++){
}

// 执行流程

1.int i=0;
2.i<5 判断
3.进入{}
4.i++



// 变形

int i=0;
for(;i<5;){

    i++
}


    //  for 当 if 来用
    bool flag = true;

    for (; flag; flag = false)
    {

        std::cout << "hello wrold" << std::endl;
    }

// 无限循环
for(;;){

}

while(cond){

}


do{

}while(cond)

```
## 控制流语句
```cpp
continue;
    循环:跳转到循环的下一轮迭代
break;
    循环:彻底跳转循环
    switch

return
    


```

## 指针
```

指针:保存内存地址的整数

```
## 彻底搞定指针和引用的区别
```
引用:引用一个必须存在的变量


int a=5;
// 给 a创建一个别名 ref
int& ref=a;
```
## c++ Class
## c++ class 和 struct 的区别
```
class和 struct 基本没有什么区别 只与可见性有关
class 默认是私有的
struct 默认是共有的


```
## C++ static
```
1.类外面
    只对编译它的编译单元可见
extern int a; // 使用外部链接的 a 变量

变量函数不需要全局使用就需要使用static


2.类结构体里面




```