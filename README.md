# Infrared Car — 红外线循迹避障遥控小车

基于 **TI TM4C123GXL (Tiva C LaunchPad)** 的多功能智能小车项目，支持红外循迹、红外避障和红外遥控三种工作模式。

## Overall System Architecture / 系统架构

![Overall System Architecture](docs/Overall_System_Architecture_Diagram.png)

## Wiring Diagram / 接线图

![Wiring Diagram](docs/Wiring_Diagram.png)

## Features / 功能特性

### 三种工作模式（通过 IR 遥控器或板载按键切换）

| 模式 | LED 指示 | 说明 |
|------|----------|------|
| **Mode 0 — 避障** | 🔴 红灯 | 左右红外避障传感器实时检测障碍物，自动避让 |
| **Mode 1 — 循迹** | 🟢 绿灯 | 左右红外循迹传感器沿黑线行驶 |
| **Mode 2 — 遥控** | 🔵 蓝灯 | 通过 NEC 红外遥控器手动控制前进/后退/左转/右转 |

### 其他功能
- **SW1 板载按键**：在避障和循迹模式间快速切换
- **OK 键暂停/恢复**：任意模式下可暂停小车运行
- **平滑启动**：防止电机启动瞬间电流过大导致 VBUS 掉电
- **UART 调试输出**：115200 bps 实时打印传感器状态和模式切换信息

## Hardware / 硬件

- **MCU**: TI TM4C123GH6PM (ARM Cortex-M4, 80 MHz)
- **Motor Driver**: L298N 双 H 桥驱动模块
- **IR Obstacle Sensors**: 左右各一路红外避障传感器 (PA5, PA4)
- **IR Tracking Sensors**: 左右各一路红外循迹传感器 (PB1, PB0)
- **IR Receiver**: NEC 协议红外接收头 (PB4)
- **LED Indicators**: TM4C123GXL 板载 RGB LED (PF1/PF2/PF3)

### Pin Mapping / 引脚分配

| 功能 | 引脚 |
|------|------|
| 左电机 IN1 | PA6 |
| 左电机 IN2 | PA2 |
| 右电机 IN3 | PA3 |
| 右电机 IN4 | PA7 |
| 左电机 PWM (ENA) | PB6 (M0PWM0) |
| 右电机 PWM (ENB) | PB7 (M0PWM1) |
| 左避障传感器 | PA5 |
| 右避障传感器 | PA4 |
| 左循迹传感器 | PB1 |
| 右循迹传感器 | PB0 |
| IR 接收器 | PB4 |
| SW1 按键 | PF4 |
| 红灯 (避障) | PF1 |
| 蓝灯 (遥控) | PF2 |
| 绿灯 (循迹) | PF3 |

## Project Structure / 项目结构

```
├── user/                  # 用户源代码
│   ├── main.c             # 主程序 — 模式切换与状态机
│   ├── IR.c / IR.h        # NEC 红外遥控解码
│   ├── Irobstacle.c/.h    # 红外避障传感器驱动
│   ├── Irtracking.c/.h    # 红外循迹传感器驱动
│   ├── L298N.c / L298N.h  # L298N 电机驱动 (PWM)
│   ├── LED.c / LED.h      # RGB LED 模式指示
│   ├── key.c / key.h      # 板载按键 SW1 驱动
│   ├── my_uart.c/.h       # UART 串口初始化与 printf 重定向
│   ├── uartstdio.c        # TI 官方 UART stdio 库
│   ├── stdbool.h          # bool 类型兼容定义
│   └── tm4c123_fix.h      # TM4C123 头文件冲突修复
├── RTE/                   # Keil Run-Time Environment 配置
├── infrared_Car.uvprojx   # Keil µVision 工程文件
├── infrared_Car.uvoptx    # Keil µVision 选项文件
└── docs/                  # 文档图片
    ├── Overall_System_Architecture_Diagram.png
    └── Wiring_Diagram.png
```

## Build / 编译

1. 安装 [Keil MDK-ARM](https://www.keil.com/mdk5/) 及 TM4C123 Device Family Pack
2. 安装 [TivaWare SDK](https://www.ti.com/tool/SW-TM4C)
3. 用 Keil µVision 打开 `infrared_Car.uvprojx`
4. 编译并下载到 TM4C123GXL LaunchPad

## IR Remote Key Map / 遥控器键值 (NEC)

| 按键 | 键值 | 功能 |
|------|------|------|
| 1 | `0x45` | 切换到避障模式 |
| 2 | `0x46` | 切换到循迹模式 |
| 3 | `0x47` | 切换到遥控模式 |
| ▲ | `0x18` | 前进 |
| ▼ | `0x52` | 后退 |
| ◄ | `0x08` | 左转 |
| ► | `0x5A` | 右转 |
| OK | `0x1C` | 暂停/继续 |

## License

This project is for educational purposes (MUST Embedded Systems course).
