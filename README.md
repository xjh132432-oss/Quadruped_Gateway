# Quadruped Gateway

四足机器人通信与控制网关

基于 C++17 和 Linux 开发的四足机器人通信与控制网关，旨在实现上层控制系统与底层运动主机之间的指令传输、状态反馈、安全管理及通信监控。

项目采用模块化架构，通过显式协议编解码、UDP 网络通信、指令仲裁、状态管理及安全机制，构建可独立测试、维护和扩展的机器人通信系统。

目前处于核心通信模块开发阶段，优先通过独立模拟器完成通信闭环验证，后续逐步接入 ROS 2，并在满足授权及安全条件后开展实机联调。

## 一、项目目标

- 实现独立、可复用的二进制协议编解码模块。
- 实现基于 Linux Socket 的 UDP 双向通信。
- 构建独立运动主机模拟器，降低开发过程对实体机器人的依赖。
- 实现多来源控制指令管理与优先级仲裁。
- 实现指令超时、状态超时及异常输入处理机制。
- 支持运行日志、通信状态监控及故障诊断。
- 提供 ROS 2 接口，支持上层机器人控制系统集成。
- 建立自动化测试体系及规范化工程构建流程。

## 二、系统架构

```text
       CLI / ROS 2 Adapter
                |
                v
         Command Manager
                |
                v
          Safety Manager <------- State Manager
                |                       ^
                v                       |
         Protocol Encoder       Protocol Decoder
                |                       ^
                v                       |
          UDP Transport ---------- UDP Receive
                |                       ^
                v                       |
          Simulator / Motion Host
```

Gateway Core 负责协调各模块的运行、控制周期、状态更新及资源生命周期。

协议模块与网络传输模块保持独立，核心通信逻辑不直接依赖 ROS 2，以降低模块耦合并提高可测试性。

以上为目标架构，具体实现状态见开发进度。

## 三、核心模块

| 模块 | 职责 | 开发状态 |
|---|---|---|
| Protocol Encoder | 指令编码与二进制序列化 | 已实现，测试通过 |
| Protocol Decoder | 报文解析与合法性校验 | 待开发 |
| UDP Transport | UDP 数据收发与 Socket 管理 | 待开发 |
| Simulator | 运动主机通信模拟 | 待开发 |
| Command Manager | 指令管理与优先级仲裁 | 待开发 |
| Safety Manager | 超时检测与异常保护 | 待开发 |
| State Manager | 机器人状态维护 | 待开发 |
| Gateway Core | 核心调度与模块协调 | 待开发 |
| ROS 2 Adapter | ROS 2 系统接口 | 待开发 |
| Logger | 运行日志与异常记录 | 待开发 |
| Configuration | 运行参数与网络配置 | 待开发 |
| Monitor | 通信状态与运行监控 | 待开发 |

## 四、技术栈

### 当前已使用

| 技术 | 用途 |
|---|---|
| C++17 | 核心业务逻辑与模块开发 |
| Linux | 开发及目标运行环境 |
| STL | 数据结构与标准算法 |
| CMake | 工程构建与依赖管理 |
| GoogleTest | 自动化单元测试 |
| CTest | 测试注册与统一执行 |
| Git / GitHub | 版本控制与开发协作 |

### 后续计划引入

| 技术 | 用途 |
|---|---|
| POSIX Socket | UDP 网络通信 |
| std::thread | 并发通信与控制调度 |
| std::mutex / std::atomic | 线程同步与共享状态管理 |
| std::chrono | 控制周期与超时检测 |
| GDB | 运行时调试 |
| Sanitizers | 内存错误、未定义行为及数据竞争检测 |
| ROS 2 Humble | 上层机器人系统集成 |

## 五、工程目录

```text
Quadruped_Gateway/
├── include/
│   └── gateway/
│       └── protocol.hpp
├── src/
│   └── protocol.cpp
├── tests/
│   └── test_protocol.cpp
├── examples/
│   ├── binary_basics.cpp
│   ├── memory_layout.cpp
│   ├── float_encoding.cpp
│   └── encoder_demo.cpp
├── simulator/
├── docs/
├── CMakeLists.txt
├── .gitignore
└── README.md
```

| 目录 | 用途 |
|---|---|
| include/ | 模块对外接口及公共头文件 |
| src/ | 核心业务模块实现 |
| tests/ | 自动化测试 |
| examples/ | 接口示例与独立技术验证程序 |
| simulator/ | 运动主机模拟器 |
| docs/ | 项目设计及技术文档 |

## 六、开发环境

当前开发与验证环境：

- Ubuntu 22.04 LTS（ARM64）
- GCC / G++ 11.4.0
- CMake 3.20+
- C++17
- GoogleTest 1.11.0

### 安装依赖

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    libgtest-dev
```

## 七、构建项目

### 开发构建

```bash
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON

cmake --build build -j
```

### Release 构建

```bash
cmake -S . -B build-release \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=OFF

cmake --build build-release -j
```

## 八、运行示例

运行协议编码器示例：

```bash
./build/encoder_demo
```

当前示例用于验证协议编码及非法参数处理，不涉及真实网络通信或机器人运动控制。

## 九、自动化测试

项目使用 GoogleTest 编写单元测试，并通过 CTest 统一管理和执行。

### 执行全部测试

```bash
ctest --test-dir build --output-on-failure
```

### 执行协议模块测试

```bash
./build/test_protocol
```

### 查看测试列表

```bash
ctest --test-dir build -N
```

### 当前测试覆盖范围

- 32 位及 64 位无符号整数编码。
- IEEE 754 双精度浮点数序列化。
- 小端字节序验证。
- 完整指令报文编码。
- 整数边界值及浮点数正负零验证。
- NaN 与正负无穷参数拒绝。
- 独立 Golden Vector 字节序列验证。

后续将逐步增加协议解析、网络通信、模块集成、异常输入、故障注入及长时间运行测试。

## 十、开发路线

### Phase 1 — 最小通信闭环

- [x] 工程骨架初始化
- [x] Protocol Encoder
- [x] Encoder 自动化单元测试
- [ ] Protocol Decoder
- [ ] UDP Transport
- [ ] Simulator
- [ ] Gateway Core 基础实现
- [ ] 双向通信集成测试

### Phase 2 — 控制与安全管理

- [ ] Command Manager
- [ ] Safety Manager
- [ ] State Manager
- [ ] 指令优先级仲裁
- [ ] 心跳与超时检测
- [ ] 异常处理及故障恢复
- [ ] 并发安全与资源生命周期管理

### Phase 3 — 系统集成

- [ ] ROS 2 Adapter
- [ ] 运行日志
- [ ] 配置管理
- [ ] 通信监控
- [ ] 部署流程

### Phase 4 — 系统验证与交付

- [ ] 系统集成测试
- [ ] 故障注入测试
- [ ] 长时间稳定性测试
- [ ] 内存及并发安全检测
- [ ] 项目部署文档
- [ ] 模拟器演示
- [ ] 条件允许时开展授权实机联调

## 十一、开发协作

项目采用基于 GitHub Flow 的轻量级开发流程。

- main：稳定主分支。
- feature/*：功能开发。
- fix/*：缺陷修复。
- refactor/*：代码重构。
- test/*：测试体系完善。
- docs/*：文档维护。

开发流程：

```text
Task
  |
Feature Branch
  |
Implementation
  |
Build & Test
  |
Commit & Push
  |
Pull Request
  |
Code Review
  |
Merge
  |
Branch Cleanup
```

提交信息采用 Conventional Commits 风格。

```text
feat(protocol): implement command encoder
test(protocol): add golden vector tests
fix(protocol): correct frame validation
docs: update project documentation
refactor(transport): simplify socket lifecycle
```

## 十二、安全与使用限制

本项目目前为开发与验证阶段的机器人通信网关原型。

当前协议编码器已通过本地自动化测试，但尚未完成网络通信闭环及实机兼容性验证。

- 默认优先使用模拟环境进行开发和测试。
- 不将单元测试通过等同于真实机器人控制安全。
- 未经授权不得向实体机器人发送运动控制指令。
- 不公开未经授权的厂商源码、内部协议资料及设备配置。
- 实机部署前必须完成协议兼容性、安全机制及控制权限验证。w