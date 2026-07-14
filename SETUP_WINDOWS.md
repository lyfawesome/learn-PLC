# Windows C++ 编译器与 VS Code 配置

这个项目可以用两套工具链编译：

- MinGW/MSYS2：命令是 `g++`
- MSVC：命令是 `cl`

你现在的情况是：直接打开 PowerShell 输入 `g++` 能看到 `fatal error: no input files`，这其实说明 `g++` 已经可用了。VS Code 仍然不行，通常是 VS Code 进程还没有拿到新的 PATH，或者 VS Code 的 C++ 扩展没有配置编译器路径。

## 先做这三步

1. 关闭所有 VS Code 窗口。
2. 重新从开始菜单打开 VS Code，或者在能识别 `g++` 的 PowerShell 里进入项目目录后运行：

```powershell
cd C:\Users\LENOVO\Documents\通信协议入门
code .
```

3. 在 VS Code 里打开新终端，执行：

```powershell
g++ --version
```

如果能看到版本号，VS Code 终端环境就正常了。

## 如果 VS Code 终端还是找不到 g++

先临时给当前 VS Code 终端加上 MinGW 路径：

```powershell
.\scripts\use_mingw_in_current_powershell.ps1
```

然后再试：

```powershell
g++ --version
```

如果你的 MSYS2 安装位置不是 `C:\msys64`，请修改：

```text
scripts\use_mingw_in_current_powershell.ps1
scripts\build_mingw.bat
.vscode\settings.json
```

把里面的 `C:\msys64\ucrt64\bin` 改成你的实际路径。

## 在 VS Code 里编译

我已经添加了：

```text
.vscode\tasks.json
.vscode\settings.json
```

所以你可以直接在 VS Code 里按：

```text
Ctrl + Shift + B
```

默认会运行：

```bat
scripts\build_mingw.bat
```

编译成功后会生成：

```text
build\tcp_server.exe
build\tcp_client.exe
build\udp_server.exe
build\udp_client.exe
build\device_server.exe
build\hmi_client.exe
```

## 运行第一个 TCP 实验

在 VS Code 里打开两个终端。

第一个终端运行服务端：

```powershell
.\build\tcp_server.exe
```

第二个终端运行客户端：

```powershell
.\build\tcp_client.exe
```

然后在客户端输入任意文本，服务端会收到并原样返回。

## 区分三种“不行”

### 1. VS Code 终端输入 g++ 不行

这是 PATH 问题。关闭所有 VS Code 后重新打开，或者执行：

```powershell
.\scripts\use_mingw_in_current_powershell.ps1
```

### 2. VS Code 按 Ctrl+Shift+B 不行

这是任务配置或构建脚本问题。当前项目已经提供 `.vscode\tasks.json`，并且 `scripts\build_mingw.bat` 会优先找 PATH 里的 `g++`，找不到就尝试：

```text
C:\msys64\ucrt64\bin\g++.exe
```

### 3. 代码里 include 变红，但能编译

这是 C/C++ 扩展的 IntelliSense 配置问题，不一定代表编译失败。当前 `.vscode\settings.json` 已经设置：

```json
"C_Cpp.default.compilerPath": "C:\\msys64\\ucrt64\\bin\\g++.exe"
```

如果你的 `g++.exe` 不在这个位置，把它改成实际路径。

## 验证 g++ 的真实路径

在能识别 `g++` 的 PowerShell 里运行：

```powershell
Get-Command g++
```

记下 `Source` 后面的路径，例如：

```text
C:\msys64\ucrt64\bin\g++.exe
```

然后确保 `.vscode\settings.json` 里的 `compilerPath` 与它一致。
