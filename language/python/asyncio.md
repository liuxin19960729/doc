# asyncio
```py

# 创建事件循环 执行该事件循序

import asyncio
event_poop = asyncio.new_event_loop()
event_poop.run_forever()




async def coroutine_func():
    print("hello")


# note:并不会打印hello 而是会创建一个协程对象
coroutine_func()



这里说的协程对象是 class types.CoroutineType的实例(原始协程)

note:
  协程也可以作为collections.abc.Coroutine 实例存在

  

协程代表函数体或逻辑协程必须显示启动
coroutine_func() 只是创建了协程并没有启动它



def generator_func():
    yield 1
    yield 2



ge=generator_func() 
并不会运行 函数 而是创建一个生成器对象
   
   next(ge)  执行到 下一个yield 停止



```
## 任务
```py



asyncio 会为你自动将任务与事件循环进行关联
taks= asyncio.create_task(coroutine)



import asyncio


async def fun_co(n: int):
    await asyncio.sleep(1)
    print(f"qq call n:{n}")


async def man():
    await  asyncio.create_task(fun_co(100))

if __name__ =="__main__":


    # 管理事件循环 
    asyncio.run(main())

    # 知道所有协程执行完了才会执行finish 语句
    print("finish")




note:
    任务本省不会被添加到事件循环中,只有任务的的回调函数才会被添加到事件循环中


```

## await
```
await task;

await coroutine

```

## 等待任务
```py

等待任务会将控制权从当前任务或协程交还给事件循环

async def plant_a_tree():
    dig_the_hole_task = asyncio.create_task(dig_the_hole())
    await dig_the_hole_task

    # 与植树相关的其他指令。
    ...



事件循环讲讲控制权交给 plant_a_tree
1.plant_a_tree创建一个任务 dig_the_hole_task
2.await dig_the_hole_task
    将一个恢复 执行的回调放入函数恢复列表
3.将控制权交给事件循环
4.事件循环将控制权给 dig_the_hole_task 该任务会继续做它需要的工作
5.工作任务接收 交控制权交给事件循环
6.恢复plant_a_tree 任务 继续执行

```
## 核心运作机制
```py



async def hello():
    print("hello")
    return 100

# 不会执行hello 函数 创建一个 coroutine 对象
result=hello() 




async def main():
    result=await hello()
    print(f"result:{result}")



# 等待hello 执行完 发挥 结果
result=await hello()





import asyncio

async def task():
    print("1")

    await asyncio.sleep(2)

    print("2")

asyncio.run(task())


 asyncio.sleep(2) 
得到一个可以等待的对象

await asyncio.sleep(2)  等待这个可以等待的对象


await asyncio.sleep(2)  等待 协程 挂起 事件循环继续处理其他任务
2s 后 恢复当前协程  执行  print("2")



事件循环永远都在哪去就绪队列里面的task
await 挂起 放入等待队列 继续获取就绪队列task执行
当io 完成 就会从等待队列里面移除 放入就绪队列 等待 事件循环 调度执行




Task 协程任务


创建一个协程对象
coro = task()

将协程对象交给事件循环对象调度
task= asyncio.create_task(coro)

note:
    task= asyncio.create_task(coro) 
    只是创建任务 并不会失去执行权
    该task 会在何时的时机被调度执行
    


Coroutine 和 Task 区别

Coroutine 对象 并不会执行和被事件循环调度
Task 注册到事件循环 在合适的时机被调度




asyncio.sleep()
   异步等待
   挂起当前协程，调度其他协程



time.sleep() 阻塞整个线程 无法响应其他协程


Awaitable 协议
    1.原生协程对象
    2.生成器对象
    3.__wait__ 的对象



```