# 学习项目交接说明

这份文件用于把当前学习进度交给另一个 Codex 对话。新对话开始时，请先阅读本文件和根目录 `README.md`，然后在现有项目上继续，不要删除或重置已有内容。

## 学习者情况

- 学习者有 C++ 基础，但网络通信、工业控制、PLC 等领域知识从零开始。
- 学习者偏好先从 **C++ 语言语法** 理解代码，再学习网络概念；解释时要拆开缩写和英文单词，不要默认其知道术语。
- 目前目标是学习 TCP、UDP 及其在工业控制可视化软件中的使用方式。
- 交流语言为中文。教学要循序渐进，多用当前项目中的代码举例。

## 已完成的学习内容

学习者已经接触并提问过下列概念：

- `socket` 的字面含义和它作为“通信插口”的含义。
- IPv4 地址、端口、`127.0.0.1`，以及 `192.168.x.x` 常见于局域网。
- TCP 与 UDP 的区别：TCP 是可靠、按顺序的**字节流**；UDP 是可能丢失或乱序的**数据报**。
- TCP 的常见调用顺序：`socket`、`bind`、`listen`、`accept`、`connect`、`send`、`recv`。
- UDP 的核心调用：`sendto` 和 `recvfrom`，不需要 `listen` / `accept`。
- `send` 和 `recv` 实际收发的是字节；TCP 一次 `recv` 不等于恰好收到一条完整业务消息。
- `std::array<char, 1024> buffer{}`：`char` 只是存放原始字节的常见载体，`{}` 会将数组元素初始化为 `0`；它不是网络接收缓冲区的唯一类型。
- Windows 的 Winsock 初始化：`WSAStartup`、`WSADATA`、`MAKEWORD(2, 2)`、`WSACleanup`。
- `WinsockGuard` 是项目自定义的“资源守卫类”，并非 Windows 自带类：构造函数初始化 Winsock，析构函数清理；删除拷贝构造和复制赋值是为了避免重复清理同一份全局资源。

## 已完成的项目内容

项目路径：`C:\Users\LENOVO\Documents\通信协议入门`

| 目录 | 内容 | 运行程序 |
| --- | --- | --- |
| `01_tcp_echo` | 最小 TCP 回显：客户端发文字，服务端原样返回 | `tcp_server.exe`、`tcp_client.exe` |
| `02_udp_echo` | 最小 UDP 回显：用数据报收发文字 | `udp_server.exe`、`udp_client.exe` |
| `03_tcp_frame_protocol` | 自定义 TCP 帧协议，演示 TCP 字节流需要由应用层切分为消息 | `device_server.exe`、`hmi_client.exe` |
| `04_virtual_load_system` | 虚拟 16 通道载荷控制器，以 TCP 每 20 ms 推送一行状态数据；可视化客户端打印 10 行 | `virtual_controller.exe`、`virtual_visualization_client.exe` |
| `src/common/winsock_guard.h` | Windows Winsock 初始化与清理的 RAII 封装 | 被各示例包含 |
| `src/common/frame_protocol.h` | 第 03 节使用的帧编码/解析帮助函数 | 被第 03 节包含 |

## 已验证的结果

- `scripts\build_mingw.bat` 已编译成功，输出在 `build\` 目录。
- 已实际运行 `04_virtual_load_system`：服务端在 TCP 端口 `9200` 发布 16 个力和 16 个位移通道，客户端成功接收 10 行数据。
- `build\` 已在 `.gitignore` 中忽略，不会把 `.exe` 提交到仓库。

## 开发环境与配置

- Windows，PowerShell，MinGW-w64 / MSYS2 编译器。
- 可用编译器：`C:\msys64\ucrt64\bin\g++.exe`。
- VS Code 已安装 Microsoft C/C++ 扩展：`ms-vscode.cpptools`。
- VS Code **全局用户设置**已经加入：

```json
{
  "terminal.integrated.inheritEnv": true,
  "terminal.integrated.env.windows": {
    "Path": "C:/msys64/ucrt64/bin;${env:Path}"
  },
  "C_Cpp.default.cppStandard": "c++17",
  "C_Cpp.default.compilerPath": "C:/msys64/ucrt64/bin/g++.exe"
}
```

- 工作区不再使用 `.vscode/settings.json`，避免覆盖上述全局设置。
- `scripts\build_mingw.bat` 已按学习者要求移除“寻找 g++”的逻辑，目前直接使用 `g++`；不要恢复成硬编码绝对路径的搜索逻辑，除非学习者明确要求。

## Git 状态

- GitHub 仓库：[lyfawesome/learn-PLC](https://github.com/lyfawesome/learn-PLC)
- 当前分支：`master`
- 远程：`origin -> https://github.com/lyfawesome/learn-PLC.git`
- 已推送的初始提交：`9e97037 Add C++ PLC communication learning project`
- 本文件创建前工作区是干净的；如果继续修改或增加实验，应执行 `git add`、`git commit`、`git push`。

## 工业可视化场景的已得结论

学习者提供过一份载荷加载控制系统招标文件。已从中识别出 Beckhoff C6650、TwinCAT、EtherCAT、多通道驱动和高频控制等背景。

对于**可视化软件**，已建议：

- 不让可视化软件直接接入 EtherCAT 实时控制网络。
- 正式系统优先由可视化软件作为 OPC UA 客户端，通过订阅读取 TwinCAT 暴露的变量。
- 仅做 Windows/Beckhoff 原型时，可考虑 ADS 通知。
- 可视化刷新通常为 20 到 60 Hz，不应把控制周期（文件中约 200 微秒）原样搬到画面刷新；二者用途不同。
- 第 04 节的虚拟控制器正是这个思路的简化练习：控制端生成状态，显示端通过 TCP 接收低频快照。

## 推荐的下一步教学

建议先不跳到真实 PLC 或 OPC UA 库，继续完成一个能直观看见 TCP/UDP 差异的小实验：

1. 新增 `05_tcp_udp_comparison`，让两个协议都发送带序号的连续数据。
2. TCP 服务端故意以很小缓冲区读取，观察一次 `recv` 可能得到半条、整条或多条业务消息，从而强化“字节流、需要分帧”。
3. UDP 服务端故意模拟随机丢包或延迟，客户端根据序号报告缺失和乱序。仅在 `127.0.0.1` 上运行时，真实网络本身通常不会明显丢包，因此需要模拟机制。
4. 再回头逐行讲解第 03 节 `frame_protocol.h` 和 `device_server.cpp`，把“字节”组织成“协议消息”。
5. 完成后才进入 Modbus TCP 与 OPC UA：先理解数据模型，再使用成熟库，不要手写完整 OPC UA 协议。

## 可直接发给新对话的提示词

```text
请阅读 C:\Users\LENOVO\Documents\通信协议入门\HANDOFF.md 和该项目的 README.md，继续作为我的 C++ 通信协议老师。
我有 C++ 基础，但网络与工业控制从零开始，偏好从代码语法开始逐行讲。请先检查当前 Git 状态，然后按 HANDOFF.md 的“推荐的下一步教学”实现并讲解下一个实验；不要删除已有示例。
```
