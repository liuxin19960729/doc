# libuv
## 定时器
```c


static  void timer_cb(uv_timer_t* handle){
    printf("timer_cb\n");

    uv_time_close(timer)
    uv_close((uv_handle_t*)timer, NULL);
}

int main(){
    
    uv_loop_t loop;
    uv_loop_init(&loop); 


    uv_timer_t timer;
    uv_timer_init(&loop, &timer);


    // 等待 200 ms,开始触发 1000 ms 触发一次
    uv_timer_start(&timer, timer_cb, 200, 1000);



    un_run(&loop,UV_RUN_DEFAULT); // 阻塞直到没有活跃的句柄



    uv_loop_close(&loop)

}
```