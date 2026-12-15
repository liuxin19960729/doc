# context
```
1.取消信号
    取消父级会级联到所有子级

WithCancel
WithCancelCause


2.超时/截止时间
    WithTimeout
    WithDeadline
    及*Cause 变体

3.请求级数据
    WithValue


```
## 核心接口
```go

type Context interface {
    Deadline() (deadline time.Time, ok bool) 
    Done() <-chan struct{}               
    Err() error                              
    Value(key any) any                      
}


1.都是读方法 可并发调用 读词调用 返回同一结果
2.Done() 的关闭是异步的，cancle() 返回不代表Done() 已经关闭
3.Err() 一旦非nil 即使固定不变
```

## API 全景
```golang
func Background() Context
    根 Conext,无deadline ,用不给取消

func TODO() Context  
    同上 ,用于还没有想好使用那个ctx 占位

func WithValue(parent Context, key, val any) Context
func WithoutCancel(parent Context) Context 
    1.21 保留值
    但不随父取消  无Deadline/Err/Cause，Done()==nil

// 取消 / 超时
func WithCancel(parent Context) (ctx Context, cancel CancelFunc)                     // 1.20-
func WithCancelCause(parent Context) (ctx Context, cancel CancelCauseFunc)           // 1.20+
func WithDeadline(parent Context, d time.Time) (Context, CancelFunc)                 // 绝对时刻
func WithDeadlineCause(parent Context, d time.Time, cause error) (Context, CancelFunc) // 1.21
func WithTimeout(parent Context, timeout time.Duration) (Context, CancelFunc)        // = WithDeadline(now+timeout)
func WithTimeoutCause(parent Context, timeout time.Duration, cause error) (Context, CancelFunc) // 1.21


// 原因与回调
func Cause(c Context) error                              // 1.20：取消原因（未取消=nil；CancelCauseFunc(err)→err；否则=ctx.Err()）
func AfterFunc(ctx Context, f func()) (stop func() bool) // 1.21：ctx 取消后在独立 goroutine 调 f



type CancelFunc func()
type CancelCauseFunc func(cause error)
 
var Canceled = errors.New("context canceled")
var DeadlineExceeded error = deadlineExceededError{}




type CancelFunc func()
     不等待工作停止 ,可被多次调用,第一次调用后什么都不做


func WithDeadline(parent Context, d time.Time) (Context, CancelFunc)  





WithDeadlineCause/WithTimeoutCause
    到点才设置cause,返回的cancelFunc 不设置Cause



type CancelCauseFunc func(cause error)
   第一个取消值定原因 ，如果父先取消 子cause都是父的
   子先取消,子保留自己的cause,父取消是父用父的


func AfterFunc(ctx Context, f func()) (stop func() bool)

    ctx 已经被取消,另一个goroutine 立即执行f 函数
    

    stop() 返回阻止了f, 返回false 已经启动或停止
    note:
        stop() 不用等待f 结束

```