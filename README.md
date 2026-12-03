# LinuxCarDemo - C++高并发通信中间件

基于 C++17 与 Linux epoll 构建的底层通信中间件，支持发布/订阅模型、TCP 防粘包、心跳保活与线程池异步处理。

## 目录说明
- `PubUpgraded`：核心 epoll 服务端代码
- `EngineEcu`：底层传感器硬件仿真代码
- `threadPool`：自研 C++11 线程池
