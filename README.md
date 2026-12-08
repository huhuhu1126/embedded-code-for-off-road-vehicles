# 越野车嵌入式代码（STM32F103ZET6）

基于 **STM32F103ZET6** 的智能越野小车嵌入式代码，包含电机闭环控制、循迹、编码器测速与显示等功能。

## 硬件平台

- 主控：**STM32F103ZET6**（ARM Cortex-M3）
- 外设：直流电机、编码器、OLED 显示屏、循迹/红外传感器

## 功能模块（`Hadeware/`）

> 注：文件夹名为工程原有命名（Hardware 的拼音式拼写），保留不改。

| 模块 | 功能 |
| --- | --- |
| `motor` | 电机驱动 |
| `pid` | PID 闭环控制 |
| `Encoder` | 编码器测速 |
| `Xunji` | 循迹（循线）检测 |
| `Control` | 运动控制 |
| `Opeartion` | 操作 / 任务流程 |
| `Fire_protocol` | 通信协议 |
| `oled` / `OLED_bmp` | OLED 显示与字库 |
| `bsp_sys` | 板级系统初始化 |

## 目录结构

- `Core/` — STM32CubeMX 生成的初始化代码（`main.c`、`gpio`、`tim`、`usart`）
- `Hadeware/` — 自定义外设驱动与业务逻辑
- `Drivers/` — STM32 HAL 库与 CMSIS
- `MDK-ARM/` — Keil MDK 工程（`ZET6_Dianji.uvprojx`）
- `ZET6_Dianji.ioc` — STM32CubeMX 工程配置
- `越野车引脚.xls` — 引脚分配表
- `keilkill.bat` — 编译产物清理脚本

## 开发环境

- **STM32CubeMX** 生成初始化代码 + **Keil MDK** 编译

## 说明

仓库仅包含源码。`MDK-ARM/ZET6_Dianji/`（编译输出）、`MDK-ARM/RTE/` 等已通过 `.gitignore` 排除。
