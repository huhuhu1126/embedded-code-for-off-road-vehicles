# 越野车嵌入式代码（STM32F103ZET6）

## 项目概述

基于 STM32F103ZET6 的智能越野小车嵌入式代码。工程包含 16 路循迹传感器输入、4 路编码器测速、8 路 PWM 电机输出、PID 闭环控制、OLED 显示与串口通信，采用 CubeMX 生成底层初始化、自定义逻辑集中在 `Hadeware/`。

- 芯片目标：**STM32F103ZET6**（ARM Cortex-M3）
- 开发方式：**STM32CubeMX** 生成初始化 + **Keil MDK** 编译
- 控制方式：编码器测速 + PID 闭环 + 循迹传感器决策
- 对外接口：USART1 / USART2、OLED 显示

## 系统架构

```mermaid
flowchart LR
    MAIN["main.c<br/>初始化 + 主循环"]
    BSP["bsp_sys<br/>板级系统"]
    CTRL["Control<br/>运动控制"]
    PID["pid<br/>闭环控制"]
    MOTOR["motor<br/>电机 PWM"]
    ENC["Encoder<br/>编码器测速"]
    XUNJI["Xunji<br/>循迹判断"]
    OLED["oled<br/>显示"]
    FIRE["Fire_protocol<br/>通信协议"]
    MAIN --> BSP
    BSP --> CTRL
    CTRL --> PID
    CTRL --> MOTOR
    CTRL --> XUNJI
    ENC --> CTRL
    BSP --> OLED
    BSP --> FIRE
```

## 目录结构

```mermaid
mindmap
  root((越野车))
    Core
      main_c 主程序
      gpio tim usart 外设
    Hadeware
      motor 电机
      pid 闭环
      Encoder 编码器
      Xunji 循迹
      Control 控制
      Opeartion 流程
      Fire_protocol 协议
      oled 显示
      bsp_sys 板级
    Drivers
      HAL 库
      CMSIS
    MDK-ARM
      Keil 工程
      ZET6_Dianji_uvprojx
    ZET6_Dianji_ioc CubeMX 配置
    越野车引脚_xls 引脚分配表
```

## 硬件连接（以 `ZET6_Dianji.ioc` 为准）

| 功能 | 引脚 | 说明 |
| --- | --- | --- |
| 循迹传感器 XIN1~XIN16 | PE0 / PE1 / PE2 / PE3 / PE4 / PE5 / PE6 / PF0 / PF1 / PF2 / PF3 / PF4 / PF5 / PF6 / PF7 / PF8 | GPIO 输入，16 路循迹 |
| 编码器 E1 / E2 / E3 | PF9 / PF11 / PF12 | 外部中断输入 |
| 编码器定时器 | TIM2 / TIM3 / TIM4 / TIM5 | 编码器接口模式 |
| 电机 PWM | TIM1 CH1-4 / TIM8 CH1-4 | 8 路 PWM 输出 |
| OLED | PB4 = SCL / PB5 = SDA | GPIO 模拟 |
| 串口 | PA9/PA10 = USART1，PA2/PA3 = USART2 | 调试与通信 |
| LED | PF10 | 状态指示 |
| 控制节拍 | TIM6 | 定时中断 |

## 构建与烧录

1. 用 STM32CubeMX 打开 `ZET6_Dianji.ioc` 可查看/修改外设配置；
2. 打开 `MDK-ARM/ZET6_Dianji.uvprojx`，编译后通过 ST-Link / 仿真器烧录；
3. `keilkill.bat` 可一键清理编译中间文件。

## 参数调整入口

| 要改什么 | 位置 |
| --- | --- |
| 引脚与外设 | `ZET6_Dianji.ioc` / `Core/Src/` |
| 板级初始化 | `Hadeware/bsp_sys.c` |
| PID 参数 | `Hadeware/pid.c` |
| 运动控制逻辑 | `Hadeware/Control.c` |
| 循迹判断 | `Hadeware/Xunji.c` |
| 通信协议 | `Hadeware/Fire_protocol.c` |

## 相关文档

| 文档 | 内容 |
| --- | --- |
| `越野车引脚.xls` | 引脚分配表 |
| `ZET6_Dianji.ioc` | CubeMX 工程配置 |

## 补充说明

- 文件夹名 `Hadeware/` 为工程原有命名（Hardware 的拼写），保留不改。
- 仓库仅包含源码，`MDK-ARM/ZET6_Dianji/`、`MDK-ARM/RTE/` 等编译产物已通过 `.gitignore` 排除。
