# System Architecture Design

## 1. 文档信息

- 项目：Quadruped Gateway
- 版本：V0.1
- 状态：初始设计
- 开发语言：C++17
- 开发平台：Ubuntu 22.04.5 ARM64

## 2. 项目定位

开发独立的四足机器人通信与控制网关原型，实现运动指令管理、二进制协议编解码、UDP通信、状态反馈和安全监控。

本项目不重新实现 SLAM、Nav2、底层步态控制或 QNX 运动控制算法。

## 3. 系统模块

| 模块 | 职责 | 优先级 |
|---|---|---|
| Protocol | 二进制协议编解码 | P0 |
| UDP Transport | UDP报文收发及Socket资源管理 | P0 |
| Simulator | 模拟运动主机及状态反馈 | P0 |
| Command Manager | 指令管理、有效期及仲裁 | P0 |
| Safety Manager | 安全状态机及超时检测 | P0 |
| State Manager | 状态快照管理 | P0 |
| Gateway Core | 模块调度及生命周期管理 | P0 |
| ROS2 Adapter | ROS2消息与内部数据转换 | P1 |
| Logger | 运行日志及错误记录 | P1 |
| Config | 参数及运行配置管理 | P1 |
| Monitor | 通信与运行状态统计 | P1 |

## 4. 模块依赖原则

Protocol 不依赖 Socket、ROS2 或业务控制模块。

UDP Transport 负责字节传输，不负责解释业务指令。

Command Manager 与 Safety Manager 使用内部数据模型，不直接操作 Socket。

Gateway Core 负责协调各模块。

ROS2 Adapter 依赖 Gateway Core，核心模块不反向依赖 ROS2。

Simulator 独立运行，测试预期数据不完全依赖 Gateway 的协议实现。

## 5. 指令数据流

CLI / ROS2 Adapter
→ Command Manager
→ Safety Manager
→ Protocol Encoder
→ UDP Transport
→ Simulator / Motion Host

## 6. 状态数据流

Simulator / Motion Host
→ UDP Transport
→ Protocol Decoder
→ State Manager
→ Safety Manager / ROS2 Adapter / Monitor

## 7. 并发模型

### 控制线程

- 周期检查指令有效性
- 执行指令仲裁
- 检查安全状态
- 调度速度指令发送
- 调度心跳发送

### 接收线程

- 使用有限等待时间的 Socket 接收机制
- 校验并解析报文
- 更新有效状态快照
- 记录状态接收时间

### 线程同步

- mutex：保护共享指令和状态快照
- atomic：管理运行标志及适用的独立计数器
- steady_clock：测量超时和调度周期

当前不引入线程池。

## 8. 指令优先级

从高到低：

1. Safety Override
2. Manual Test（仅模拟模式）
3. ROS2 Navigation
4. Default Idle

过期指令不得参与正常控制。

故障恢复后不得自动执行故障前遗留的运动指令。

## 9. 安全状态机

- INIT：系统初始化
- IDLE：等待有效指令
- ACTIVE：执行有效指令
- FAULT：检测到异常
- SHUTDOWN：系统退出

具体状态转换条件在 Safety Manager 开发阶段细化。

## 10. 超时机制

- Command Watchdog：检测指令过期
- State Watchdog：检测有效状态反馈中断
- Heartbeat Sender：周期发送心跳

三者职责独立，不将心跳发送成功视为机器人在线或安全停止的证明。

## 11. 资源管理

使用 RAII 管理 Socket 及其他系统资源。

退出时先通知线程停止，等待有限接收周期结束，再 join 线程并释放资源。

避免无限阻塞的 recvfrom 导致退出失败。

## 12. 运行模式

### Simulation

默认模式，使用本地模拟器和回环网络。

### Offline

独立执行协议测试及离线数据解析。

### Real Robot

默认禁用。

必须确认设备协议、控制权限、通信配置、其他控制源及现场安全条件后，才允许独立开展实机验证。

## 13. 技术选型

| 技术 | 用途 |
|---|---|
| C++17 | 核心模块 |
| CMake | 工程构建 |
| POSIX Socket | UDP通信 |
| std::thread | 并发处理 |
| std::mutex / atomic | 线程同步 |
| std::chrono | 时间管理 |
| GoogleTest | 单元测试 |
| GDB | 调试 |
| Sanitizers | 内存及并发问题检测 |
| ROS2 Humble | 后续系统集成 |
| Git / GitHub | 版本管理及协作模拟 |

## 14. 阶段验收

### Week 1

完成协议模块、UDP传输、模拟器和最小通信闭环。

### Week 2

完善指令仲裁、安全状态机、超时处理及并发可靠性。

### Week 3

完成 ROS2 接入、日志、配置和运行监控。

### Week 4

完成异常注入、压力测试、部署及工程验证。

## 15. 已知限制

- 未获得 QNX 内部实现。
- 未完成真实通信报文抓包验证。
- 原厂系统存在多个潜在控制指令来源。
- 真实固件兼容性尚未确认。
- 模拟环境测试通过不代表实机安全性已经验证。