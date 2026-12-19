# cmake
## cmake 入门
```
CMakeLists.txt:列表文件或CML

并非所有软件项目的灭为目录都需要CML文件,但是强烈建议项目根目录包含一个,用来作为Cmake在配置期间进行初始设置的入口点


CML 文件顶部始终包含



# 为开发者提供兼容性保证 如果使用的cmake 高于 3.23 应该 兼容3.23版本
cmake_minimum_required(VERSION 3.23)
project(MyProjectName)





project()
     检查环境,检查编译器和其他构建工具,检测 主机和目标机器字节序等属性





add_executable()
add_library()
target_sources() 
target_link_libraries()





add_executable():
创建一个目标


工件类型:可执行文件,库,头文件集合....
sources files 源文件
include directories 包含目录
可执行文件或库的输出名称
依赖关系
编译器和连接器标志


cmake的机制可以理解为操作目标和属性


1.
add_executable(name) 指定了目标名称为name

2.
target_sources() 
    为其目标关联属性


target_sources(name PRIVATE xx.cpp)
    接收目标名   和 一个或多个文件集合作为参数



note:
    cmake 路径肥牛为绝对路劲和相对路劲  
    CMAKE_CURRENT_SOURCE_DIR  相对于当前CML的位置

    例如:
        target_sources(cmake_test_01 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)



scope keyword 作用域关键字
    PRIVATE:该cmake 属性只属于 cmake_test_01 不能继承
        其他程序和可执行文件不需要此文件






cmake -B build
-B:cmake 相对路劲build 文件夹作为构建产物位置


cmkae --build build 
  告诉cmake build 目录构建项目


```

## 构建Libray
```
add_library(name)
    构建目标 库名


target_sources(name
    PRIVATE
    
    PUBLIC
)


PRIVATE 源文件
PUBLIC 头文件

FILE_SET <name>
    文件集作为整理进行描述

TYPE <type>
    描述文件类型 HEADERS 头文件类型  (note:也支持其他类型 c++20 模块)

BASE_DIRS
    文件的基本位置  编译器会通过 -I 来获取


FILES
    文件列表


```

## 连接库和可执行文件
```
target_link_libraries(目标名称 
    PRIVATE
        库名
)



PRIVATE:
     仅对目标可用

     只对我服务

INTERFACE
    仅对连接到所属子目标可用 
    对他人服务
PUBLIC
    对所有人服务



```

## 添加子目录
```
add_subdirectory()




```

## cmake 语言
```
set(var "xxx")
message("hell ${var}")

cmake -P 脚本模式
   note:
它告诉 CMake 此文件不应包含任何内容。 project() 命令。我们不构建任何软件，而只是将 CMake 用作命令解释器



set(var "qq;gg")
// 将 xx append 到 var
list(APPEND var "xx")

foreach(xx IN LIST VAR)
    message(${xx})
endforeach



macro()

function()
```