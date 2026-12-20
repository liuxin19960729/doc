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
```cpp
1.类外面
    只对编译它的编译单元可见
extern int a; // 使用外部链接的 a 变量

变量函数不需要全局使用就需要使用static


2.类结构体里面 static 所以实例只有一份


struct Entity
{
public:
    static int x;
    static int y;
    static void show();
};

// 定义静态变量
int Entity::x;
int Entity::y;

// 定义静态函数
void Entity::show(){
    std::cout<<Entity::x<<std::endl;
    std::cout<<Entity::y<<std::endl;
}


int main(int argc, char *argv[])
{

    Entity e1;
    Entity e2;

    e1.x=200;
    e2.y=200;

    Entity::show();

    return 0;
}


```
## C++ 枚举
```cpp

enum E{
    A,B,C
}

E a=A;



// 枚举 + 指定数据类型
enum E :unsigned char{


}

// note: 此时的E 并不是命名空间
```

## 构造函数
```cpp

class Entity
{
public:
    int x, y;

    void Print()
    {
        std::cout << x << " , " << y << std::endl;
    }
};

int main(int argc, char *argv[])
{

    Entity en; // 实例化 给 x,y分配了内存 但是并没有给 xy 初始化值
    en.Print();

    return 0;
}


构造函数 构造一个对象都会被调用
Entity()x(0),y(0){

}



默认构造函数,C++ 里面的默认构造函数不会初始化变量 
    Entity(){

    }



怎样防止一个类被实例化

1.将构造函数 放在私有 权限里面 
class Log{
private:
    Log(){

    }
}

2. 告诉编译器不要构造函数 删除构造函数
 class Log{
public:
    Log()=delete;

}


```

## 析构函数
```cpp
对象销毁 析构函数自动被调用



class Log{
public:
   ~Log(){ 
    // 该函数是析构函数
   }
}



1.栈上创建 离开作用域 自动销毁 调用析构函数

2.堆上创建,delete 销毁对象 调用修函数

```
## C++ 继承
```cpp
class Child:public Parent{


};

// 继承 Parent 

```
## 虚函数
```cpp


class Parent
{
public:
    void show()
    {
        std::cout << "Parent" << std::endl;
    }
};

class Child : public Parent
{
public:
    void show()
    {
        std::cout << "child" << std::endl;
    }
};

int
main(int argc, char *argv[])
{
    Parent * p=new Parent;
    Child * c=new Child;
    Parent * pc=c;
    p->show();// Parent
    c->show();// Child
    pc->show();// parnet
    return 0;
}



// note:
// c++ 默认当前指定那个类 就调用那个类的方法


// 我想 修改为 即使 当前对象指向父类 也调用当前类的方法 
// 可以使用虚函数解决问题
// 虚函数动态分发机制 
// 编译器将重写的虚函数 放在对象的虚表里面


// 如果我们要在父类重写该函数 就需要再父类函数定义该函数式virtual 函数



note:
    如果我们要在父类重写该函数 则

    class Child : public Parent
{
public:
    // c++ 11 
    void show() override
    {
        std::cout << "child" << std::endl;
    }
};


override 是c++11 提供的  可以帮我们检查 重写的函数是否写正确




虚函数的开销
1.额外内存存储虚表
2.每次调用虚函数 查虚表到底映射到那个函数

```

## 接口和纯虚函数
```cpp

c++ 里面的存续函数 就像 java 和 c# ...等语言定抽象函数和接口定义的抽象函数


class Cls{
public:
    virtual void xx() =0;
}

当子类实现了 所有的纯虚函数  该类才能实现 

如果有为实现的纯虚函数 则该类就是抽象类



// 下面 定义一个接口 实现接口 


// 定义一个接口
class Printable
{
public:
    virtual void print() = 0;
};

class Entity : public Printable
{
public:
    void print() override
    {
        std::cout << "Entity" << std::endl;
    }
};

class Player : public Entity
{
public:
    void print() override
    {
        std::cout << "Player" << std::endl;
    }
};

void call_print(Printable &p)
{
    p.print();
}

int main(int argc, char *argv[])
{

    // 要想实例化 p 和 e 必须实现 print 纯虚函数
    Player p;
    Entity e;

    call_print(p);
    call_print(e);

    return 0;
}

```
## c++ 可见性
```
public
protected
private



class 默认 private
struct 默认 public


note:
    cpp 里面有一个友元(friend)
    一个类的友元可以访问一个类的私有

private
    1.当前类里面可以使用    
    2.友元



protected:
    1.当前类里
    2.子类

public
    所有都可以访问


```
## 数组和连续内存底层原理
```cpp
创建数组
    int arr[5]={0}
访问数组元素
    arr[index] 


arr 底层数据类型 int *

//堆上创建数组
int * arr2=new int[5] ;
// 释放内存
delete [] arr2;


// 原生数组
int arr[5]={0}
c++11 数组
std::array

```
## 字符串
```cpp
字符串就是一个字符数组

const char * name ="Hello"
    ['H','e','l','l','o','\0']
读取到\0 就表示字符串结束了


c++
#include<string>

std::string
    char array + opt function 


```
## 字符串字面量和只读内存区
```cpp


 windwos 2 byte  linux/max 4 byte
const wchar_t name=L"name";
const char * name=u8"name"
// utf-16 每个字符占用 16
const char16_t name=u"name"
// utf-16 每个字符占用 32
const char32_t name=U"xxx"



std::cout << sizeof(L"hello") << std::endl;//24
// 2*6=12 每个字符16 字节
std::cout << sizeof(u"hello") << std::endl;//12
std::cout << sizeof(u8"hello") << std::endl;//6
std::cout << sizeof(U"hello") << std::endl;//24


// R 表示 raw
const char * str=R("sss
 ss
 ss")


```

## const 关键字
```cpp
const 承诺 该变量是个常量 

// 不能修改const 指向的内容
const int *  / int const *
// 不能赋值指针
int * const 
// 既不能修改指向内容和 指针
const int * const




类 

class A{
    
    void aa()const{
        // 成员函数里面不能修改类属性
    }
}


// 类const 函数 表示 该函数 不修改任意值




void call(const A &a){
    //里面能调用任意const 函数
}


mutable 变量 
   允许const 函数可以修改该变量

```
## mutable
```cpp
1.
class A{
private:
    int a ;
    mutable int c;
public:
    void call() const{
        // 不能修改 非mutable 成员
        // 可以修改 mutable 修饰的属性
    }
}

mutable 修饰的属性 允许const 类方法修改它

2.
int x=8;
// 按值捕获 
auto f=[=]() mutable {
    x++;
    std::cout<<x<<std::endl;
}

f()





```
## 成员初始化列表
```cpp
1.构造函数体内

2.成员初始化化列表(用于防止多次初始化)

    Con():x(xx)....{


    }

note:
     初始化列表初始顺序 最好和成员顺序保持一致


2.在成员初始化列表 防止类多次创建初始化

```

## 三目运算符
## C++ 怎样创建对象(堆or栈)
```cpp

// 栈上创建对象 
// 生命周期 {}
Entity e;// 栈上分配 构造函数调用


// 堆上分配 构造函数调用
Entity * e=new Entity();
// 释放内存  调用析构
delete e;

```
## new
```cpp
分配内存
new T
new T[]



new 本质就是一个运算符
   调用底层 malloc()+ 构造函数调用



释放内存
delete ptr;
delete [] ptr;    
   底层调用 free + 析构函数调用





placement new

ptr 事先分配好的内存  只做类的构造函数初始化
new(ptr) T()


// 构造
void* mem = ::operator new(sizeof(Student));
Student* p = new (mem) Student();

// 析构：显式调用
p->~Student();

// 释放原始内存（如果 mem 来自 ::operator new）
::operator delete(mem);

```

## c++ 隐式构造和转换
```cpp

class Entity
{
private:
    int age;
    std::string name;

public:
    Entity(int age) : age(age), name("Unknow")
    {
    }

    Entity(const std::string &name) : age(30), name(name)
    {
    }

    void show()
    {
        std::cout << "name: " << name << " age:" << age << std::endl;
    }
};

int main(int argc, char *argv[])
{

    Entity e("lx");
    Entity e1(22);

    e.show();
    e1.show();

    // 隐式转换
    Entity e2 =std::string( "crl");
    Entity e3 = 29;

    e2.show();
    e3.show();

    return 0;
}


//=================

void show(const Entity &e){
    e.show();
}


int main(int argc, char *argv[])
{

    // 22 隐式转换为 &e
    show(22);

    return 0;
}



  show(22); Entity 有  Entity(int age) 构造函数 转换一次得到 Entity对象传入



  show("crl") // 错误 


Entity(const std::string &name) 

"crl" 先转换为 std::string 在转换为 Entity 通过两次转哈才能转换为为Enity对象 所以不能 ,



note:
     隐式转换 为对象 通过 判断构造函数 只能转换一次能够转换为对象就可以



explicit 放在构造函数前 不允许隐式转换

例如:
    explicit Entity(int age) : age(age), name("Unknow")
    {

    }

```
## 运算符和运算符实战
```cpp
运算符本质上是一个符号用来代替函数运算


operator symbol(const T & t){

}



重写 打印



class Entity
{
private:
    int x;
    int y;

public:
    Entity(int x, int y) : x(x), y(y)
    {
    }

    friend std::ostream &operator<<(std::ostream &out, const Entity &e)
    {

        out << "x:" << e.x << " y:" << e.y;

        return out;
    }
};

int main(int argc, char *argv[])
{
    Entity e(100, 200);

    std::cout << e << std::endl;

    return 0;
}


```
## C++ this 关键字
```cpp
C++ 里面只能在成员函数里面使用
this 指向当前实例的指针

T * const this;




类里面的const 函数

例如 

class A{

private:
    mutable int a=100;
    int b=200;
public:
    int getX()const{

        // 此时的this 类型为

        const A * const this;

        return 100;
    }

}



```
## 对象声明周期
```cpp
栈:离开作用域对象被销毁
```
## c++ 智能指针
```cpp
#include<memory>


不能拷贝
std::unique_ptr<Entity> entity(new Entity);

std::unique_ptr<Entity> entity=std::make_unique<Entity>()

note:
    拷贝构造函数 和 拷贝操作符都被删除了



shared_ptr<Entity> ptr(new Entity())
    1.ptr
    2.malloc 引用计数 
shared_ptr<Entity> ptr=std::make_shared<Entity>()

    ptr+malloc 引用计数

std:weak_ptr
   不会增加引用计数
   使用指针的时候检测是否过期
   


```

## 拷贝
```
1.拷贝
int  a=100;
int  b=a;



2.拷贝构造函数
String(const String &s){

}

// 禁用拷贝


String(const Stirng & s) =delete;


// 拷贝构造函数
String s=str;

```

## C++ -> 
```cpp

struct A
{
    float x, y, z;
};

int main(int argc, char *argv[])
{

    A *ptr = nullptr;
    std::cout << &(ptr->y) << std::endl;
    std::cout << &(ptr->z) << std::endl;
    return 0;
}

```
## std::vector
```cpp

#include<vector>

动态数组
原理 
    size==cap  创建一个更加大的数组
    copy 元素 到大数组
    释放 老数组




vector 存入对象 内存连续
vector 指针 内存不是连续的

push_back()


for(const auto & it : vec){

}



// 清空 
clear()


earse(it)
earse(vec.begin()+1)

note:
   传入函数 避免拷贝 
```
## 如何极致优化std::vector
```cpp

1.push_back() 拷贝
2.扩容数组会拷贝


优化 
1.vec.reserve() 直接扩容
2.push_back 减少拷贝


2.
1.vec.reserve()
2.emplace_back() 在 vector 里面构造对象 避免拷贝


```

## 局部作用域和单例模式
```cpp

// 创建一个静态变量,防止外面有人函数外有人访问
// static iint i=0 第一次进入函数 创建 初始化变量

void fun()
{
    static int i = 0;

    std::cout<<i++<<std::endl;
}

int main(int argc, char *argv[])
{

    for (size_t i = 0; i < 10; i++)
    {
        fun();
    }
    

    return 0;
}


// 单例模式书写


class SignleTon
{
public:
    static SignleTon &Inst()
    {
        static SignleTon single;
        return single;
    }

    void Hello()
    {
        std::cout << "hello" << std::endl;
    }

    bool operator==(const SignleTon &other)
    {
        return this == &other;
    }
};

int main(int argc, char *argv[])
{

    SignleTon::Inst().Hello();
    SignleTon::Inst().Hello();
    bool v = SignleTon::Inst() == SignleTon::Inst();
    std::cout <<std::boolalpha<< v << std::endl;
    return 0;
}


```
## 如何在c++ 中使用静态库
```
方案1:
    将依赖的库 放在解决方案里

1.头文件 位置设置
2.库的位置 
```
## auto
```
类型推导
5  int
5L  long
5.5 float

```

## std::array

## 类型转换
```
1.强制转换
    c风格
        int a=5;
        double b=(double) a;
    c++ 风格
        static_cast<int>(xx)



        reinterpret_cast
            把现有的类型解释另一种类型


        // 加 或去掉const
        const_cast 

        dynamic_cast 
            1.转换并且检测
            2.错误 返回 null
```

## 移动语义
```cpp
c++ 11 引入了右值引用


运用场景:
    1.将一个新构造的对象,传入函数 ,而函数 接管该对象的所有权

    
解决问题:
    1.解决了拷贝过重的问题


// 移动构造函数
contructor(T && v){

}

// note: 
    析构函数 有一定要注意

std::move() 转换为右值

移动核心就是接管对象
```

## std::move
```

1.移动构造函数接收的就是临时对象


// 转换为右值临时对象
std::move() 



```