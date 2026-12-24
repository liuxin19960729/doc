# cmake2
```
cmake=配置+生成层
读取CMakeLists.txt 为当前平台和工具链生成远程构建系统


解决核心问题:target(目标)+使用要求 为核心的声明,替代为每个平台,每个IDE,每种编译器分别为何Makefile/工程文件


cmake 不亲自编译源码,最终有make ninja,MSBuild,xcode 完成构建


```
## CMake机制
```
单一源码描述,多平台生成
```
## 源码数与构建
```
cmake -S . -B build  
读CMakeLists.txt 写出构建文件到build

cmake --build build 构建 调用生成器对应原生工程

```

## 目标月使用要求抽象核心
```
add_executable
add_library

target_include_directories/target_compile_features/
target_compile_options/target_link_libraries



作用域传播规则

PRIVATE 只对当前目标生成有效
PUBLIC 对当前目标和依赖的消费有效
INTERFACE 编译自生目标不依赖,但是依赖该目标的消费者有效


add_library(math_utils STATIC src/math_utils.cpp)
target_include_directories(math_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
    PUBLIC  {CMAKE_CURRENT_SOURCE_DIR}/include

将头文件传递给构建目标
target_compile_features(math_utils PUBLIC cxx_std_17)

PUBLIC include 和  PUBLIC  cxx_std_17

 相当于 g++ -I{CMAKE_CURRENT_SOURCE_DIR}/include -std=c++17 -o app



target_compile_options(math_utils PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>)

    PRIVATE 
    不会传播 只会对构建 math_utils library 起作用
```

## 核心命令
```

# 声明cmake 的最低版本
cmake_minimum_required(VERSION 3.25)

# 项目名 项目 版本 项目明确指定CXX语言
project(calc_demo VERSION 0.3.0 LANGUAGES CXX)

#静态库目标 cal 
add_library(calc STATIC src/calc.cpp)


# 构建命令添加 -I 并且 可以传递给依赖该 calc 库
target_include_directories(calc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)


# 构建目标 libcalc.a 使用 --std=c++17 并且 传递给依赖该库的构建目标
target_compile_features(calc PUBLIC cxx_std_17)


# cal 构建 关闭c++ 扩展
set_target_properties(calc PROPERTIES CXX_EXTENSIONS OFF)


# 定义构建可执行目标
add_executable(demo src/main.cpp)

# 连接库 calc
target_link_libraries(demo PRIVATE calc)



# 引入
include()
```