# STM32 grblHAL 配置手册

更新时间：2026-07-31

本文用于说明本项目中 STM32F4、STM32F7、STM32H723 和 STM32H743 工程的 grblHAL 配置方法。重点以 STM32F407VET6 的 CLion/CMake 工程为例。

F4 `my_machine.h` 专项说明：[my_machine.h-配置说明.md](my_machine.h-配置说明.md)

## 1. 配置前必须理解的四层结构

一个功能能否真正使用，通常需要同时满足四个条件：

```text
功能宏
  + 插件源码加入 CMake
  + PCB 引脚和 MCU 外设映射
  + 运行时参数和硬件验证
```

这四层分别对应：

| 层次 | 主要文件 | 作用 |
|---|---|---|
| 编译功能 | `Inc/my_machine_clion.h` | 决定编译哪些功能、多少轴、多少刀具 |
| 板级映射 | `boards/*_map.h` | 决定 GPIO、定时器、串口、SPI、I2C 等连接到哪里 |
| 源码构建 | `CMakeLists.txt`、各插件目录的 `CMakeLists.txt` | 决定哪些源码真正参与编译和链接 |
| 运行参数 | `$` 设置、刀具表、坐标系 | 固件下载后调整机器的具体行为 |

网页 Web Builder 主要生成前面三层中的编译配置，不能替代实际 PCB 引脚核对，也不能替代首次上电调试。

## 2. 项目架构

```text
STM32 MCU/PCB
    ↓
STM32 HAL、定时器、GPIO、UART、SPI、I2C、PWM
    ↓
grblHAL HAL 硬件抽象层
    ↓
Grbl 核心：G-code、规划器、步进、限位、主轴、设置
    ↓
第一方插件：OpenPnP、SD、网络、TMC、工具表等
    ↓
第三方插件和上位机
```

### 2.1 原始 Grbl 功能

位于各工程的 `grbl/` 目录，属于控制器的基础功能：

- G-code 解析和执行
- G0/G1/G2/G3 运动
- 运动规划和加速度
- 步进脉冲生成
- 主轴 PWM、方向和启停
- 冷却液
- 限位、回零、探针
- 急停、暂停、继续
- 坐标系和 `$` 参数
- 状态报告和实时命令

### 2.2 grblHAL 核心扩展

这些是 grblHAL 的框架能力，不一定是独立插件：

- HAL 硬件抽象
- 3～8 轴配置
- A/B/C 或 U/V/W 轴
- 双电机和自动找正
- CoreXY、Delta、Polar 等运动学
- 多主轴框架
- 工具表和刀长补偿
- NGC 参数、部分表达式和宏
- 插件事件接口
- 外部文件系统和网络接口

### 2.3 第一方插件

工程中常见的插件目录包括：

| 插件 | 主要功能 |
|---|---|
| `openpnp/` | 为 OpenPnP 上位机提供运动和贴片机辅助功能 |
| `motors/` | 额外电机、驱动器和多电机功能 |
| `trinamic/` | TMC2130、TMC2209、TMC2240、TMC2660、TMC5160 等 |
| `sdcard/` | SD 卡文件运行和文件传输 |
| `eeprom/` | 外部 EEPROM/FRAM 设置存储 |
| `networking/` | Ethernet、WiFi、Telnet、HTTP、WebSocket 等 |
| `webui/` | WebUI 接口 |
| `encoder/` | 编码器 |
| `fans/` | 风扇和 M106/M107 |
| `keypad/` | I2C 或串口键盘 |
| `laser/` | PPI、LightBurn、CO2 激光等 |
| `plasma/` | 等离子和 THC |
| `embroidery/` | 刺绣机扩展 |
| `plugins/` | BLTouch、PWM Servo、RGB、I/O 扩展等通用插件 |

仓库中存在插件目录，不代表该插件已经参加当前目标的编译。还必须检查顶层 `CMakeLists.txt` 是否调用了对应的 `add_subdirectory()`，并检查最终目标是否链接了插件库。

## 3. 配置文件说明

### 3.1 `Inc/my_machine_clion.h`

当前 F4 的 CMake 通过 `-include` 强制包含此文件。它是本地 CLion 配置入口，适合放置：

- `N_AXIS`
- `AXIS_REMAP_ABC2UVW`
- `N_TOOLS`
- OpenPnP、SD、网络、TMC 等功能宏
- 串口选择
- 工具长度补偿轴
- 兼容性和运动算法选项

当前 F4 配置摘要：

```c
#define N_AXIS                   5
#define AXIS_REMAP_ABC2UVW      0
#define BOARD_MY_MACHINE

#define OPENPNP_ENABLE          0
#define TRINAMIC_ENABLE         0
#define USB_SERIAL_CDC          0
#define SERIAL_PORT             1
#define ETHERNET_ENABLE         0
#define WEBUI_ENABLE            0
#define SDCARD_ENABLE           0

#define N_TOOLS                 8
#define TOOL_LENGTH_OFFSET_AXIS 2       // Z 轴
```

### 3.2 `boards/my_machine_map.h`

这是 PCB 资源映射文件，负责定义：

- 每个电机的 STEP、DIRECTION、ENABLE
- 每个轴的限位和回零输入
- Reset/E-Stop、Feed Hold、Cycle Start、Safety Door
- Probe、Toolsetter
- 主轴 PWM、Enable、Direction
- 串口、SPI、I2C、SD 卡和网络芯片引脚

推荐继承一个最接近的参考板映射，然后只覆盖经过原理图确认的差异：

```c
#pragma once

#include "cnc3040_map.h"

#undef M4_STEP_PORT
#define M4_STEP_PORT GPIOD
#undef M4_STEP_PIN
#define M4_STEP_PIN 15
```

注意：参考板映射只能作为学习和编译基线，不能代替实际 PCB 原理图。

### 3.3 `CMakeLists.txt`

CMake 决定插件源码是否参加编译。例如：

```cmake
add_subdirectory(grbl)
add_subdirectory(openpnp)
add_subdirectory(motors)
```

如果要加入 TMC，还需要根据 `trinamic/CMakeLists.txt` 的目标名称加入对应子目录和链接库。只写：

```c
#define TRINAMIC_ENABLE 2130
```

并不能保证 TMC 源码已经进入固件。

### 3.4 `CMakePresets.json`

它定义芯片、工具链、时钟、构建目录和 CLion 预设：

| 工程 | 预设 |
|---|---|
| F4 Debug | `clion-f407-8mhz` |
| F4 Release | `clion-f407-8mhz-release` |
| F7 Debug | `clion-arm` |
| F7 Release | `clion-arm-release` |
| H723 | `clion-h723-8mhz` |
| H743 | `clion-h743-8mhz` |

F4 的 `HSE_VALUE` 当前为 `8000000`，对应 8 MHz 外部晶振。换芯片或换开发板时，必须同时核对启动文件、链接脚本和时钟配置。

## 4. 常用功能宏

| 宏 | 作用 | 主要依赖 |
|---|---|---|
| `N_AXIS` | 轴数量，当前为 5 | 足够的 STEP/DIR/限位资源 |
| `AXIS_REMAP_ABC2UVW` | 将 A/B/C 映射为 U/V/W | 后处理器轴名称必须一致 |
| `N_TOOLS` | 刀具表数量，当前为 8 | 非易失存储空间 |
| `TOOL_LENGTH_OFFSET_AXIS` | 刀长补偿轴，当前为 Z | 通常设为 2 |
| `OPENPNP_ENABLE` | OpenPnP 扩展 | OpenPnP 源码、辅助 I/O |
| `TRINAMIC_ENABLE` | TMC 驱动 | SPI/UART、CS、地址、电机映射 |
| `SDCARD_ENABLE` | SD 卡功能 | SDIO 或 SPI、FatFS、引脚映射 |
| `ETHERNET_ENABLE` | 网络功能 | Ethernet 或 WIZnet、SPI/IRQ |
| `WEBUI_ENABLE` | WebUI | 网络、HTTP/WebSocket、文件系统 |
| `USB_SERIAL_CDC` | 原生 USB 串口 | USB 外设、USB 引脚和中间件 |
| `ENCODER_ENABLE` | 编码器 | 定时器/输入资源 |
| `FANS_ENABLE` | 风扇 | PWM 或数字输出 |
| `KEYPAD_ENABLE` | 键盘 | I2C 或串口 |
| `MACROS_ENABLE` | 宏触发 | 辅助输入或键盘 |
| `N_MACROS` | 宏数量，最多通常为 8 | 宏触发资源 |
| `PWM_SERVO_ENABLE` | M280 PWM Servo | PWM 输出 |
| `BLTOUCH_ENABLE` | BLTouch | PWM Servo + Probe 输入 |
| `PROBE2_ENABLE` | 第二探针 | 辅助输入 |
| `TOOLSETTER_ENABLE` | 对刀仪输入 | 辅助输入 |
| `SAFETY_DOOR_ENABLE` | 安全门输入 | 辅助输入 |
| `MOTOR_FAULT_ENABLE` | 电机故障输入 | 辅助输入 |
| `MOTOR_WARNING_ENABLE` | 电机预警输入 | 辅助输入 |
| `MCP23017_ENABLE` | I2C 数字 I/O 扩展 | I2C 和外部芯片 |
| `MCP3221_ENABLE` | I2C ADC | I2C 和 ADC 芯片 |
| `MCP4725_ENABLE` | I2C DAC | I2C 和 DAC 芯片 |

## 5. 典型功能依赖关系

```text
WEBUI
 ├─ Networking
 ├─ HTTP/WebSocket
 └─ SD卡或LittleFS文件系统

BLTouch
 ├─ PWM Servo
 └─ Probe输入

自动找正
 ├─ 额外电机
 └─ 额外限位输入

TMC
 ├─ SPI或UART
 ├─ CS/地址
 └─ 电机资源

Embroidery
 └─ SD卡

I2C键盘/显示屏/扩展器/EEPROM
 └─ I2C总线和地址
```

同一条 SPI 总线可以共享 SCK、MISO、MOSI，但每个设备必须有独立且正确的 CS。SPI 共享不等于所有设备可以共用一个片选。

## 6. 轴和电机配置

### 6.1 五轴配置

当前 F4 使用：

```c
#define N_AXIS 5
```

对应轴名称为：

```text
X、Y、Z、A、B
```

`N_AXIS` 只决定核心编译多少轴，真正能否运动还取决于 `my_machine_map.h` 是否提供对应的 STEP、DIR、ENABLE 和限位资源。

### 6.2 双电机和自动找正

自动找正不仅是增加一个轴名称，还需要：

- 一个额外电机通道
- 一个额外限位输入
- 合适的轴分组宏
- 板级映射支持
- 回零逻辑验证

当前 F4 的 `cnc3040_map.h` 明确限制自动找正和部分额外电机组合，不能只修改 `N_AXIS` 绕过限制。

## 7. 刀具表和刀长补偿

当前 F4 已启用：

```c
#define N_TOOLS 8
#define TOOL_LENGTH_OFFSET_AXIS 2
```

这表示启用 8 个刀具表项，刀长补偿作用于 Z 轴。

### 7.1 设置刀具表

可以通过支持 grblHAL 刀具表的上位机，或使用 G-code 设置：

```gcode
G10 L1 P1 Z-12.345 R3.0
```

含义：

- `P1`：刀具 1
- `Z-12.345`：刀长偏置
- `R3.0`：刀具半径

### 7.2 使用刀具表

```gcode
T1 M6
G43 H1
...
G49
```

当前项目没有自动换刀机构。手动换刀可以设置：

```text
$341=1
```

暂时忽略 M6 可以设置：

```text
$341=4
```

启用刀具表后，建议先备份原有 `$` 设置，再烧录新固件。刀具表和设置会占用驱动提供的非易失存储空间。

## 8. FANUC 风格后处理器

可以使用 FANUC 后处理器作为起点，但应输出 grblHAL 支持的子集。

推荐程序头：

```gcode
G21 G90 G17 G40 G49 G80 G91.1
G54
```

推荐圆弧模式：

```text
G02/G03 X Y I J K
```

优先使用 I/J/K 圆心偏移，不建议初期使用自动判断或 R 半径模式。

通常可保留：

- `G0/G1/G2/G3`
- `G17/G18/G19`
- `G20/G21`
- `G54`～`G59.3`
- `G90/G91/G91.1`
- `G28/G30`
- `G40/G49/G80`
- `M3/M4/M5`
- `M0/M1/M2/M30`
- `T`、`M6`、`G43 H`，前提是刀具表和换刀流程已配置

初期不要输出：

- `G41/G42` 刀具半径补偿
- `G54.1 P#` 扩展坐标格式
- `G43.4` 五轴 TCP
- 完整 FANUC Macro B
- 未确认的厂商专用 M-code

## 9. 编译和下载

### 9.1 F4 命令行

```bash
cd /Users/tangqian/Documents/STM32-grblHAL-Projects/STM32F4xx-grblHAL
cmake --preset clion-f407-8mhz
cmake --build build-clion

# Release 正式版本
cmake --preset clion-f407-8mhz-release
cmake --build build-clion-release
```

生成文件在 `build-clion/`：

```text
grblhal.elf   源码调试和 GDB
grblhal.hex   编程器下载
grblhal.bin   二进制固件
grblhal.map   内存和链接分析
```

### 9.2 F7、H723、H743

分别进入对应子仓库，使用各自的 CMake 预设。不能把 F4 的启动文件、链接脚本或板级映射直接复制到 F7/H7。

### 9.3 ST-LINK 调试

调试前确认：

- SWDIO、SWCLK、GND、目标电压连接正确
- ST-LINK 能识别目标电压
- MCU 型号和链接脚本一致
- ELF 与刚刚编译的源码匹配
- 首次测试不要连接大功率执行机构

## 10. 首次上电测试顺序

按下面顺序测试，避免多个问题同时出现：

1. 只连接 ST-LINK 和串口。
2. 确认固件能启动并读取 `$I`。
3. 读取 `$$`、`$#`、`$G`。
4. 使用 `$pins` 检查实际资源分配。
5. 不接负载测试 STEP、DIR 和 ENABLE 电平。
6. 单独测试 X、Y、Z，再测试 A、B。
7. 测试限位和回零。
8. 测试 Probe 和 Toolsetter。
9. 测试主轴 PWM、方向和停止。
10. 最后测试 OpenPnP、SD、网络或自动换刀。

每次只增加一种硬件或一种插件，便于定位冲突。

## 11. 常见问题

### 只加了宏，功能却没有

检查：

1. 宏是否写入当前 CLion 强制包含的配置文件；
2. 插件源码是否加入 `add_subdirectory()`；
3. 最终目标是否链接插件库；
4. 板级映射是否定义所需引脚；
5. 是否被参考板的 `#error` 限制拦截。

### TMC 或 EEPROM 无法打开

当前 F4 的 `boards/cnc3040_map.h` 对 TMC、EEPROM、自动找正和额外电机存在明确限制。需要重新设计自己的板级映射，不能只在功能头文件中强行打开。

### WebUI 打开后编译失败

WebUI 通常会连带网络、HTTP/WebSocket 和文件系统。应先分别验证网络、SD/LittleFS 和引脚映射，再组合 WebUI。

### G-code 报不支持

先检查：

- 是否使用了 FANUC 专用指令；
- 是否启用了相应核心选项或插件；
- `G54.1`、`G41/G42`、宏变量、TCP 等是否超出当前配置；
- 后处理器是否输出了不必要的 `O` 程序号或专用 M-code。

## 12. 推荐配置开发顺序

### 阶段一：基础运动

- 3 或 5 轴
- UART1
- 基础限位、Probe、主轴
- 不启用 SD、网络、TMC、WebUI

### 阶段二：刀具表

- `N_TOOLS=8`
- Z 轴刀长补偿
- 手动 `M6`
- `G43 H` 和 `G49`

### 阶段三：OpenPnP

- 加入 OpenPnP 插件
- 验证辅助输出
- 验证真空、气阀、吸嘴动作

### 阶段四：SD 卡

- 确定 SDIO 或 SPI
- 加入 FatFS 和 SD 卡 CMake 目标
- 验证文件读取和运行

### 阶段五：网络和 WebUI

- 先验证网络链路
- 再验证 HTTP/WebSocket
- 最后启用 WebUI 和文件服务

### 阶段六：TMC 或自动换刀

- 重新检查电机资源和总线
- 修改板级映射
- 加入插件 CMake
- 在无负载状态验证

## 13. Git 和文件管理约定

- F4、F7、H723、H743 是独立 Git 仓库。
- 修改前先在对应子仓库执行 `git status`。
- 不要提交 `build-clion/` 和 `.idea/`。
- 不要覆盖已有的用户修改。
- 每个仓库独立提交和推送。
- 根目录文档只说明项目整体，不合并子仓库 Git 历史。

完成一次功能后，建议分别记录：

```text
功能宏是否打开
CMake是否加入
引脚是否确认
编译是否成功
下载是否成功
运行时测试是否通过
```
