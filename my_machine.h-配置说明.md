# `my_machine.h` 配置说明

适用范围：STM32F4xx grblHAL 驱动。

本文专门解释 `Inc/my_machine.h`。它是官方提供的功能选项模板，主要通过注释或取消注释 `#define` 来选择编译期功能。

## 1. 三个判断规则

### 1.1 注释状态

```c
//#define SDCARD_ENABLE 1
```

表示没有在这个文件中打开 SD 卡。

```c
#define SDCARD_ENABLE 1
```

才表示请求编译 SD 卡功能。

### 1.2 宏不是完整功能

一个功能通常需要同时具备：

```text
配置宏 + 插件源码加入 CMake + PCB 引脚/外设映射 + 运行时参数
```

例如，打开 `TRINAMIC_ENABLE` 还需要 SPI/UART、片选、电机资源和对应 CMake 目标。

### 1.3 当前 CLion 工程的入口不同

当前 F4 的 CMake 通过 `-include Inc/my_machine_clion.h` 强制包含 CLion 配置。因此本文件是官方选项模板，而当前实际 CLion 固件必须结合以下文件判断：

- [Inc/my_machine_clion.h](Inc/my_machine_clion.h)
- [boards/my_machine_map.h](boards/my_machine_map.h)
- [CMakeLists.txt](CMakeLists.txt)

## 2. 第一部分：板卡选择

文件开头列出许多预定义板卡：

```c
//#define BOARD_CNC3040
//#define BOARD_STM32F407VET6_DEV
//#define BOARD_MY_MACHINE
```

作用是选择对应的 `boards/*_map.h` 引脚映射。

规则：

- 同一时间只能选择一个板卡；
- 没有选择板卡时使用 `generic_map.h`；
- 自定义 PCB 应使用 `BOARD_MY_MACHINE`；
- `BOARD_MY_MACHINE` 需要配套 `boards/my_machine_map.h`；
- MCU 型号相同不代表引脚映射相同。

当前 CLion 配置已经定义 `BOARD_MY_MACHINE`，所以实际使用本地自定义映射，而不是简单使用 `generic_map.h`。

## 3. 第二部分：Nucleo 检测和 USB CDC

文件通过 `NUCLEO_F401`、`NUCLEO_F411`、`NUCLEO_F446` 等宏识别开发板，并设置 `IS_NUCLEO_DEVKIT`。

这段逻辑主要决定 USB 串口默认值：

- 普通板卡可能默认启用原生 USB CDC；
- Nucleo 板通常使用板载 ST-LINK 提供的 USB-UART，不自动启用 USB CDC；
- 如果其他配置已经定义 `USB_SERIAL_CDC`，这里不会覆盖它。

```c
#define USB_SERIAL_CDC 1
```

表示使用 STM32 原生 USB 虚拟串口，需要确认 USB 外设、USB 引脚和中间件。

当前 F4 CLion 配置明确设置 `USB_SERIAL_CDC 0`，因此当前使用普通 UART 配置。

## 4. 第三部分：通信接口

```c
#define BLUETOOTH_ENABLE 2
```

通常用于 HC-05 等串口蓝牙模块。它还会占用一个辅助输入资源。

```c
#define MPG_ENABLE 1
```

启用 MPG 手轮：

- `1`：用握手引脚切换普通串口和 MPG 模式；
- `2`：用实时命令 `CMD_MPG_MODE_TOGGLE` 切换。

```c
#define KEYPAD_ENABLE 1
```

使用 I2C 键盘。

```c
#define KEYPAD_ENABLE 2
```

使用串口键盘。MPG 同时启用时会共享串口资源。

```c
#define DISPLAY_ENABLE 9
```

表示 I2C 显示协议；`17` 表示 I2C LED 协议。OLED 等其他显示设备可能由插件提供其他编号。

## 5. 第四部分：主轴选择

```c
#define SPINDLE0_ENABLE SPINDLE_HUANYANG1
#define SPINDLE1_ENABLE SPINDLE_PWM0
#define SPINDLE2_ENABLE SPINDLE_NONE
#define SPINDLE3_ENABLE SPINDLE_NONE
```

这部分决定实例化哪些主轴驱动，可能包括普通 PWM、Huanyang VFD、Modbus、激光或多个主轴。

主轴数量还受 `N_SPINDLE`、`N_SYS_SPINDLE` 和 PWM/方向/使能资源限制。

```c
#define SPINDLE_OFFSET 1
```

用于激光主轴 XY 偏移补偿，普通铣削主轴通常不需要。

## 6. 第五部分：Modbus、网络和 SD 卡

```c
#define MODBUS_ENABLE 1
```

- `1`：自动处理收发方向；
- `2`：使用单独的方向控制输出。

```c
#define ETHERNET_ENABLE 1
#define _WIZCHIP_ 5500
```

常用 WIZnet 芯片值：`5500` 为 W5500，`5105` 为 W5105S/W5100S 系列。需要确认 SPI、CS、复位、IRQ 和网络芯片供电。

```c
#define WEBUI_ENABLE 3
#define WEBUI_AUTH_ENABLE 1
```

WebUI 通常依赖：

```text
网络 + HTTP/WebSocket + SD卡或LittleFS文件系统
```

文件注释说明，部分 WebUI 模式只对特定 F4 MCU 完全兼容。

```c
#define SDCARD_ENABLE 1
```

启用 SD 卡运行 G-code；设为 `2` 时还增加 YModem 上传功能。需要确认 SDIO/SPI、卡检测、FatFS、CMake 和引脚映射。

## 7. 第六部分：宏、键盘和界面

```c
#define MACROS_ENABLE 1
#define N_MACROS 4
```

`MACROS_ENABLE` 的取值：

- `1`：辅助输入触发；
- `2`：键盘触发；
- `3`：辅助输入和键盘都触发。

`N_MACROS` 设置宏数量，通常最多为 8。宏需要辅助输入、键盘或文件系统资源。

## 8. 第七部分：机器扩展插件

| 宏 | 功能 | 主要依赖 |
|---|---|---|
| `ODOMETER_ENABLE` | 里程统计 | 存储空间 |
| `PLASMA_ENABLE` | 等离子/THC | THC 输入、步进注入 |
| `EMBROIDERY_ENABLE` | 刺绣 | 通常依赖 SD 卡 |
| `PPI_ENABLE` | 激光 PPI | 激光主轴和定时器 |
| `LASER_COOLANT_ENABLE` | 激光冷却 | 冷却输出 |
| `LASER_OVD_ENABLE` | 激光过驱 PWM | PWM 输出 |
| `LB_CLUSTERS_ENABLE` | LightBurn Cluster | 激光和通信 |
| `OPENPNP_ENABLE` | OpenPnP 扩展 | OpenPnP、辅助 I/O |
| `FANS_ENABLE` | M106/M107 风扇 | PWM 或数字输出 |
| `PWM_SERVO_ENABLE` | M280 舵机 | PWM 输出 |
| `BLTOUCH_ENABLE` | M401/M402 BLTouch | PWM Servo + Probe |
| `EVENTOUT_ENABLE` | 事件触发输出 | 辅助输出 |
| `ESP_AT_ENABLE` | ESP-AT 网络模块 | UART 和 ESP 模块 |
| `FEED_OVERRIDE_ENABLE` | M200 进给倍率 | 核心覆盖逻辑 |
| `HOMING_PULLOFF_ENABLE` | 独立回零脱离距离 | 回零配置 |

文件中带有 `To be completed` 的功能应视为实验功能，启用前必须检查源码和 CMake 是否完整。

## 9. 第八部分：Trinamic 步进驱动

以下宏是型号选择，不能同时全部启用：

```c
#define TRINAMIC_ENABLE 2130
#define TRINAMIC_ENABLE 2209
#define TRINAMIC_ENABLE 2240
#define TRINAMIC_ENABLE 2660
#define TRINAMIC_ENABLE 5160
```

相关参数：

```c
#define TRINAMIC_R_SENSE 110
#define TRINAMIC_R_REF 12
#define TRINAMIC_I2C 1
#define TRINAMIC_DEV 1
```

- `TRINAMIC_R_SENSE`：采样电阻，单位通常为毫欧；
- `TRINAMIC_R_REF`：TMC2240 参考电阻；
- `TRINAMIC_I2C`：SPI-I2C 桥接方式；
- `TRINAMIC_DEV`：开发调试模式，不建议用于生产固件。

启用 TMC 必须同时确认 SPI/UART、CS/地址、电机通道、使能、电流和 CMake 目标。当前 F4 的 `cnc3040_map.h` 明确禁止 TMC，需要重新设计板级映射。

## 10. 第九部分：EEPROM、FRAM 和存储

```c
#define EEPROM_ENABLE 16
```

容量取值：

| 数值 | 容量 |
|---|---|
| `16` | 2 KB |
| `32` | 4 KB |
| `64` | 8 KB |
| `128` | 16 KB |
| `256` | 32 KB |

如果芯片是 FRAM：

```c
#define EEPROM_IS_FRAM 1
```

当前项目的 8 把刀具表使用 MCU 提供的非易失存储，并未启用外部 EEPROM。

## 11. 第十部分：RGB、舵机和辅助输出

```c
#define RGB_LED_ENABLE 2
```

- `1`：启用灯带长度设置；
- `2`：同时启用 M150 LED 控制。

```c
#define PWM_SERVO_ENABLE 1
#define BLTOUCH_ENABLE 1
```

BLTouch 依赖 PWM Servo，并会占用一个 PWM 输出和一个 Probe 输入。

## 12. 第十一部分：I/O 扩展器

| 宏 | 功能 | 总线 |
|---|---|---|
| `MCP3221_ENABLE` | 12 位 ADC | I2C |
| `MCP4725_ENABLE` | 12 位 DAC | I2C |
| `MCP23017_ENABLE` | 16 路数字 I/O | I2C |
| `PCA9654E_ENABLE` | 8 路数字输出 | I2C |
| `THCAD2_ENABLE` | 电压转频率 | 指定输入资源 |
| `FNC_EXPANDER_ENABLE` | FluidNC Airedale | 外部扩展 |

`MCP23017_ENABLE` 的端口方向：

- `1`：A 口输出、B 口输入；
- `2`：A/B 都输出；
- `3`：A/B 都输入。

还要确认 I2C 地址不冲突。

## 13. 第十二部分：可选输入

```c
#define PROBE_ENABLE 0
#define PROBE2_ENABLE 1
#define TOOLSETTER_ENABLE 1
#define SAFETY_DOOR_ENABLE 1
#define MOTOR_FAULT_ENABLE 1
#define MOTOR_WARNING_ENABLE 1
#define PROBE_DISCONNECT_ENABLE 1
#define STOP_DISABLE_ENABLE 1
#define BLOCK_DELETE_ENABLE 1
#define SINGLE_BLOCK_ENABLE 1
#define LIMITS_OVERRIDE_ENABLE 1
```

主要作用：

| 宏 | 功能 |
|---|---|
| `PROBE_ENABLE` | 控制默认 Probe；设为 0 可关闭，设为 2 可启用继电器切换 Probe |
| `PROBE2_ENABLE` | 第二探针 |
| `TOOLSETTER_ENABLE` | 对刀仪 |
| `SAFETY_DOOR_ENABLE` | 安全门 |
| `MOTOR_FAULT_ENABLE` | 电机故障 |
| `MOTOR_WARNING_ENABLE` | 电机预警 |
| `PROBE_DISCONNECT_ENABLE` | 探针断线检测 |
| `STOP_DISABLE_ENABLE` | 禁用可选停止 |
| `BLOCK_DELETE_ENABLE` | Block Delete |
| `SINGLE_BLOCK_ENABLE` | 单段执行 |
| `LIMITS_OVERRIDE_ENABLE` | 限位覆盖 |

这些信号通常从辅助输入自动分配。启用后使用 `$pins` 检查实际分配；输入资源不足时，某些分配可能失败。

## 14. 第十三部分：双电机和自动找正

```c
#define X_GANGED 1
#define X_AUTO_SQUARE 1
#define Y_GANGED 1
#define Y_AUTO_SQUARE 1
#define Z_GANGED 1
#define Z_AUTO_SQUARE 1
```

- `*_GANGED`：一个轴使用两个电机；
- `*_AUTO_SQUARE`：回零时两个电机分别调整；
- `*_GANGED_LIM_MAX`：将额外限位作为最大行程限位。

这需要额外 STEP/DIR/ENABLE、额外限位和板级映射支持。当前 F4 的 `cnc3040_map.h` 对额外电机和自动找正存在限制，不能只取消注释使用。

## 15. 第十四部分：网络派生配置

```c
#ifdef _WIZCHIP_
#define ETHERNET_ENABLE 1
#endif
```

只要定义 `_WIZCHIP_`，就会自动打开 Ethernet。

```c
#if ETHERNET_ENABLE || WEBUI_ENABLE
#define TELNET_ENABLE 1
#define WEBSOCKET_ENABLE 1
#endif
```

启用 Ethernet 或 WebUI 后，Telnet 和 WebSocket 默认会被打开。启用 SD 卡或 WebUI 时，还可以继续加入 FTP、HTTP、WebDAV，但原文件中的这些宏仍然是注释状态。

## 16. 第十五部分：网络默认参数

```c
#define NETWORK_HOSTNAME "grblHAL"
#define NETWORK_IPMODE 1
#define NETWORK_IP "192.168.5.1"
#define NETWORK_GATEWAY "192.168.5.1"
#define NETWORK_MASK "255.255.255.0"
```

`NETWORK_IPMODE`：

- `0`：静态 IP；
- `1`：DHCP；
- `2`：AutoIP。

默认端口通常为：FTP 21、Telnet 23、HTTP 80、WebSocket 80 或 81。它们是编译期默认值，服务是否存在仍取决于插件、CMake 和硬件映射。

## 17. 当前 F4 CLion 实际配置

当前 F4 的实际 CLion 配置为：

```text
板卡：BOARD_MY_MACHINE
轴数：5，X/Y/Z/A/B
串口：USART1
刀具表：8 把
刀长补偿：Z 轴

OpenPnP：关闭
Trinamic：关闭
USB CDC：关闭
Ethernet：关闭
WebUI：关闭
SD 卡：关闭
EEPROM：关闭
```

当前顶层 CMake 只直接加入：

```cmake
add_subdirectory(grbl)
add_subdirectory(openpnp)
add_subdirectory(motors)
```

因此，`my_machine.h` 中的许多功能即使取消注释，也还需要补充 CMake、源码链接和引脚映射。

## 18. 推荐修改流程

1. 在对应子仓库执行 `git status`。
2. 确认 PCB 真的有该硬件和外设。
3. 在当前使用的配置头中写入功能宏。
4. 在 `boards/my_machine_map.h` 中完成引脚映射。
5. 检查插件目录的 `CMakeLists.txt`。
6. 在顶层 CMake 中加入插件源码和链接库。
7. 重新配置和编译。
8. 使用 `$pins`、`$G`、`$$` 和 `$#` 检查固件状态。
9. 无负载测试 GPIO、步进、限位和主轴。
10. 最后连接电机、主轴、SD、网络或贴片机执行机构。

推荐开发顺序：

```text
五轴基础运动
→ 刀具表
→ OpenPnP
→ SD卡
→ 网络/WebUI
→ TMC、自动找正、自动换刀
```

