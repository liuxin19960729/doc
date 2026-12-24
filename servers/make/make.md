# make
```
make 原理:
Makefile
    target:依赖文件
GUN Make 按照修改时间计算那些节点过期，只重新执过期的命令

```

## Makefile 给出的机制
```
make:
    执行make 默认构建第一个非特殊目标

make -j  可并行编译互相不依赖的分支





hello: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

target(目标):
    hello 生成的文件
prerequisites（依赖）:
    main.cpp 创建该目标依赖的文件







CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic

.PHONY: all clean
all: hello

hello: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f hello


//---------------------------

make // 执行的默认是目标Makefile非提数规则的第一条


.PHONY:
    用来声明目标不对应者真实文件,每次都要执行该目标
    例如
    .PHONY:all clean


```

## 增量判定规则
```
1..PHONY 目标 和 非 .PHONY 目标 不存在 
2. prerequisite  任意依赖修改




note:
    每条recipe 行为默认是一个新的shell 执行
    上一条执行的cd build 操作 不会影响到下一行

    解决方法 
    1.写在同一行 并用 && 连接
    2.cmake -C


```

## cmake 变量赋值
```
1.变量尚未定义时赋值
?=

2.+= 
 追加内容
 CPPFLAGS+=-Iinclude


3.
:= 定义是立即展开


4.
=递归展开，使用变量时才展开


```
## 自动变量
```
$@ 当前目标
$< 第一个普通依赖
$^ 全部普通依赖


%.c
% 视频模式

$(BUILD_DIR)/%.C



// 互换引用
SRCS := main.cpp math_utils.cpp
OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
    main.cpp -->$(BUILD_DIR)/main.o
    math_utils.cpp--->$(BUILD_DIR)/math_utils.o




```