## 第2章线程管理
## 2.1线程管理的基础
```
每个程序至少有一个线程(main 线程)
std::thread t(main,argc,argv)
```
### 2.1.1 启动线程
```cpp
线程在std::thread 对象创建的时候启动

线程启动
#include<thread>
class Worker {
public:
	void operator()(int a, int b) {
		std::cout << "class Worker" << std::endl;
		std::cout << "a: " << a << " b: " << b << std::endl;
	}
};


void do_worker(int a,int b) {
	std::cout << "do_worker" << std::endl;
	std::cout << "a: " << a << " b: " << b << std::endl;

}

int main(int argc, char* argv) {
    std::thread t(do_worker,1,2);
    t.join();
    Worker w;
    std::thread t2(w, 3, 4);
    t2.join();
    std::cout << "main finished" << std::endl;
}


note:
   把函数对象传入线程构造函数是,需要避免最令人头痛的语法解析Most Vexing Parse
    
   例如: 
   std::thread t2(Worker());    
      cpp 编译认为声明一个函数
      std::thread 为返回值
      t2 为函数名
     void  Worker() 无参数返回void 的函数


怎样解决
 1.std::thread t2((Worker())); 
 2.std::thread t2{ Worker() };
 3.std::thread t2([](int a,int b) {Worker()(a,b); },3,4);


启动了线程,你需要知道是否等待线程结束,还是让其自主运行(分离式)
如果在std::thread 对象在销毁之前还没有做出决定程序就会终止(note: std::thread 析构函数 里面调用了std::terninate())
,即使有异常存在,你也需要确保线程能够就知道那个却加入(joined)或分离(detached)






void oops(){
    std::thread my_thread(myfunc);
    my_thread.detach();
}


detach(); 即使 oops() 函数执行完了 线程也不停止
```
### 2.1.2 等待线程完成
### 2.1.3 特殊情况下的等待
```cpp

std::thread t(func)

线程 在 func 调用执行过程中残生异常,在join() 调用之前抛出,意味着这次调用会被跳过


// 1.默认 确保在离开函数之前 执行完毕 
上
std::thread t(func)

try{

}catch( ...){
    t.join();
    throw 
}

t.join()


//2 使用RAII 方式 在析构函数中使用join


class thread_guard
{
public:
	explicit thread_guard(std::thread& t_):t(t_) {}
	~thread_guard() {
		if (t.joinable())
			t.join();
	}

	// 删除初中操作
	thread_guard(const thread_guard &t) = delete;
	thread_guard& operator=(const thread_guard& t) = delete;

private:
	std::thread&t;
};





```