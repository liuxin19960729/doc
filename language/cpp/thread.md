## join
```
pthread_join(pthread_t t,void * result)

join()
1.等待目标线程退出
2.获取目标线程结果
3.完成线程资源清除
5.std::thread 对象不在管理线程的状态


```

## detach
```
将线程和std::thread对象分离,让线程在后台独立运行


t.detach();
t.joinable();//false


1.t对象不管理线程
2.线程由运行时和OS 管理
3.线程结束后,系统会回收其他相关的资源
4.不能调用join



detach() 声明周期问题
适合场景:独立的后台任务





```

```cpp

std::thread 和 线程 管理 则 退出 作用域 则会 执行 terminal()
   note:(该逻辑在std::thread 写在析构函数里面)



```