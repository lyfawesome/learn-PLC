# 通信协议入门：C++ TCP/UDP 到工业通信

这个仓库按“先会用，再理解，再贴近工业现场”的顺序学习通信协议。

你当前的基础假设：

- 已经会 C++ 基本语法
- 还不熟悉工业控制、PLC、仪表、现场总线
- 使用 Windows 开发环境

## 第一阶段目标

先掌握 TCP 和 UDP 的实际用法：

- TCP：连接、监听、收发、关闭
- UDP：数据报、端口、无连接收发
- IP 地址与端口
- 客户端 / 服务端
- Windows Winsock 初始化与清理

当前包含两个最小实验：

```text
01_tcp_echo/
  tcp_server.cpp
  tcp_client.cpp

02_udp_echo/
  udp_server.cpp
  udp_client.cpp

03_tcp_frame_protocol/
  device_server.cpp
  hmi_client.cpp
```

## 编译

如果你的系统还不能识别 `g++` 或 `cl`，先看：

```text
SETUP_WINDOWS.md
```

如果你使用 MinGW：

```bat
scripts\build_mingw.bat
```

如果你使用 Visual Studio Developer Command Prompt：

```bat
scripts\build_msvc.bat
```

如果这两条命令都不能运行，通常说明你还没有安装 C++ 编译器。可以先安装 Visual Studio Community，勾选“使用 C++ 的桌面开发”。

## 运行 TCP 实验

打开第一个终端：

```bat
build\tcp_server.exe
```

打开第二个终端：

```bat
build\tcp_client.exe
```

在客户端输入任意文本，服务端会收到，随后原样发回。

观察重点：

- 服务端必须先 `listen`，客户端才能 `connect`
- TCP 有连接，服务端能知道“客户端连接上来了”
- `recv` 读到的是字节流，不是天然的一条条消息
- 这个 echo 示例很简单，后面我们会专门处理“粘包/拆包”

## 运行 UDP 实验

打开第一个终端：

```bat
build\udp_server.exe
```

打开第二个终端：

```bat
build\udp_client.exe
```

观察重点：

- UDP 没有 `listen` / `accept` / `connect`
- 客户端每次 `sendto` 都要指定目标地址
- 服务端每次 `recvfrom` 都能拿到发送方地址
- UDP 一次发送对应一个数据报，但可能丢失、乱序或重复

## TCP 和 UDP 的第一层区别

| 对比项 | TCP | UDP |
| --- | --- | --- |
| 是否连接 | 有连接 | 无连接 |
| 可靠性 | 保证按序送达，失败会暴露出来 | 不保证到达，不保证顺序 |
| 数据形态 | 字节流 | 数据报 |
| 常见用途 | 命令、配置、文件、可靠状态读取 | 广播发现、周期性状态、低延迟数据 |
| 工业场景例子 | Modbus TCP、OPC UA | 设备发现、部分实时采样、自定义广播 |

## 下一步

第三个实验 `03_tcp_frame_protocol` 已经开始模拟工业通信：

把 TCP echo 改成一个非常像工业设备的自定义协议：

```text
[帧头 2字节][长度 2字节][命令 1字节][数据 N字节][校验 1字节]
```

命令例子：

- `0x01` 读取温度
- `0x02` 设置电机速度
- `0x03` 查询报警状态

这一步会让你真正理解：TCP/UDP 只是运送字节，工业通信协议负责规定字节的含义。

运行模拟设备：

```bat
build\device_server.exe
```

运行上位机客户端：

```bat
build\hmi_client.exe
```

这里故意让服务端每次只用很小的缓冲区接收数据。这样做是为了提醒你：TCP 是字节流，应用层必须靠帧格式把完整消息重新拼出来。

## 后续路线

后续可以继续增加：

- `04_tcp_timeout_reconnect`：超时、断线、自动重连
- `05_modbus_tcp_minimal`：手写一个最小 Modbus TCP 请求
- `06_udp_device_discovery`：UDP 广播发现设备
- `07_serial_modbus_rtu`：串口和 Modbus RTU
