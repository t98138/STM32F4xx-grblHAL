/*
  my_machine.h - STM32F4xx ARM 处理器配置

  grblHAL 项目文件

  Copyright (c) 2020-2025 Terje Io

  grblHAL is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  grblHAL is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with grblHAL. If not, see <http://www.gnu.org/licenses/>.
*/

// ============================================================================
// 文件用途：STM32F4xx grblHAL 的编译期功能选项模板
//
// 阅读方法：
// 1. 取消注释一个 #define 才表示请求启用该功能。
// 2. 功能宏还需要对应的 CMake 源码、PCB 引脚映射和硬件资源。
// 3. 当前 CLion 工程通过 -include my_machine_clion.h 使用本地配置；
//    因此修改本文件前，先确认当前构建是否真的包含它。
// 4. 运行中的 $ 参数、刀具表和坐标系不在本文件中设置。
// ============================================================================

// ============================ 1. 板卡选择 ================================
// 只能选择一个 BOARD_*。板卡宏会选择 boards/*_map.h 中的引脚映射。
// 自定义 PCB 使用 BOARD_MY_MACHINE，并配套 boards/my_machine_map.h。
// 注意：同一时间只能启用一个板卡宏！
// 如果没有启用任何板卡，将使用 generic_map.h 中的引脚映射。
//#define BOARD_BLACKPILL           // F411 BlackPill，支持一个轴的可选自动找正
//#define BOARD_BLACKPILL_ALT2      // F411 BlackPill，支持一个轴的可选自动找正、I2C 和主轴同步
//#define BOARD_BTT_OCTOPUS_PRO     // 基于 F446 的 3D 打印机控制板
//#define BOARD_BTT_SKR_20          // 基于 F407 的 3D 打印机控制板
//#define BOARD_BTT_SKR_20_DAC      // 基于 F407 的 3D 打印机控制板，使用 DAC 模拟量控制主轴转速
//#define BOARD_BTT_SKR_PRO_1_1     // 基于 F407 的 3D 打印机控制板
//#define BOARD_BTT_SKR_PRO_1_2     // 基于 F407 的 3D 打印机控制板
//#define BOARD_CNC_BOOSTERPACK
//#define BOARD_CNC3040
//#define BOARD_DEVTRONIC_CNC       // Devtronic CNC 控制器（F411 BlackPill），带 I2C 和主轴同步
//#define BOARD_DEVTRONIC_CNC_V2    // Devtronic CNC V2 控制器（F411 BlackPill），带 I2C 和主轴同步
//#define BOARD_FLEXI_HAL           // F446 CNC 控制板
//#define BOARD_FYSETC_S6           // 基于 F446 的 3D 打印机控制板
//#define BOARD_GENERIC_UNO         // 用于 Nucleo-F411RE 和 F446RE
//#define BOARD_HALCYON_V1          // 基于 F407 的 3D 打印机控制板
//#define BOARD_LONGBOARD32         // F412 Sienci SLB，板载 Trinamic 驱动版本
//#define BOARD_LONGBOARD32_EXT     // F412 Sienci SLB，外置驱动版本
//#define BOARD_MINI_BLACKPILL      // 用于 F411 BlackPill
//#define BOARD_MKS_EAGLE           // 基于 F407 的 3D 打印机控制板
//#define BOARD_MKS_ROBIN_NANO_30   // 基于 F407 的 3D 打印机控制板，尚未测试
//#define BOARD_MORPHO_CNC          // 用于 Nucleo-F411RE 和 F446RE，开发中
//#define BOARD_MORPHO_DAC_CNC      // 用于 F446，使用 32 位 I2S DAC 输出 X/Y，实验功能
//#define BOARD_PROTONEER_3XX       // 用于 Nucleo-F411RE 和 F446RE
//#define BOARD_STM32F401_UNI       // F401 CNC 控制板
//#define BOARD_STM32F407VET6_DEV   // 基于 F407 的工业控制板
//#define BOARD_MY_MACHINE          // 启用前请准备 my_machine_map.h！

// 警告：BOARD_BTT_SKR_20 的硬件设计可能损坏 Trinamic 驱动器。
//      如果将 Q1（HY1904C2）的源极 S 与漏极 D 短接，可以避免该风险。
//      详情参见：https://github.com/bigtreetech/SKR-2/issues/63
//      注意：grblHAL 不会检查驱动器电源极性是否接反。

#if defined(NUCLEO_F401) || defined(NUCLEO_F411) || defined(NUCLEO_F446)
#define IS_NUCLEO_DEVKIT 64
#elif defined(NUCLEO144_F446)
#define IS_NUCLEO_DEVKIT 144
#else
#define IS_NUCLEO_DEVKIT 0
#endif

// ======================== 2. 开发板和通信基础 =============================
// IS_NUCLEO_DEVKIT 用于识别 Nucleo 板，主要影响 USB CDC 的默认选择。
// USB_SERIAL_CDC=1：使用 STM32 原生 USB 虚拟串口。
// 非 Nucleo 板会在没有其他定义时默认启用 USB CDC。

#if IS_NUCLEO_DEVKIT != 64 && !defined(USB_SERIAL_CDC) // Nucleo 板通常使用板外 UART 转 USB 接口。
#define USB_SERIAL_CDC            1 // 通过 STM32 原生 USB 进行串口通信。
#endif

// ============================ 3. 蓝牙 ====================================
// BLUETOOTH_ENABLE=2：HC-05 等串口蓝牙模块；会占用一个辅助输入资源。
//#define BLUETOOTH_ENABLE        2 // 设为 2 以使用 HC-05 模块；需要并占用一个辅助输入引脚。

// ============================ 4. 主轴 ====================================
// SPINDLE0~3_ENABLE 选择最多四个主轴驱动实例。
// 如果不指定，通常使用默认 PWM 主轴。
// 主轴选择：
// 一次最多可以实例化四个指定的主轴驱动，具体数量取决于
// grbl/config.h 中 N_SPINDLE 和 N_SYS_SPINDLE 的定义。
// 如果没有指定任何主轴，将实例化默认 PWM 主轴。
// 主轴定义可在 grbl/spindle_control.h 中查看。
// 更多信息：https://github.com/grblHAL/Plugins_spindle
//#define SPINDLE0_ENABLE         SPINDLE_HUANYANG1
//#define SPINDLE1_ENABLE         SPINDLE_PWM0
//#define SPINDLE2_ENABLE         SPINDLE_NONE
//#define SPINDLE3_ENABLE         SPINDLE_NONE
//#define SPINDLE_OFFSET          1 // 取消注释以启用激光主轴 XY 偏移量设置。

// ======================== 5. Modbus / 网络 / SD ===========================
// MODBUS_ENABLE：Modbus RTU，1=自动收发方向，2=使用独立方向输出。
// ETHERNET_ENABLE：网络通信，需要 networking 插件和板级网络资源。
// _WIZCHIP_：WIZnet 芯片型号，5500=W5500，5105=W5100S 系列。
// WEBUI_ENABLE：WebUI，通常连带网络、HTTP/WebSocket 和文件系统。
// SDCARD_ENABLE：SD 卡运行 G-code；设为 2 时增加 YModem 上传。
// WEBUI_AUTH_ENABLE：WebUI 认证功能。
//#define MODBUS_ENABLE           1 // 设为 1 使用自动方向控制，设为 2 使用辅助输出引脚提供方向信号。
//#define ETHERNET_ENABLE         1 // 通过网络传输 G-code；需要 networking 插件。
//#define _WIZCHIP_            5500 // 通过 SPI 连接的 WIZnet 扩展板启用以太网；5500=W5500，5105=W5100S。
//#define WEBUI_ENABLE            3 // 与 networking 和 SD 卡插件一起启用 ESP3D-WEBUI 插件。
                                    // 注意：目前仅与 F412 和 F429 MCU 完全兼容。
//#define WEBUI_AUTH_ENABLE       1 // 启用 ESP3D-WEBUI 身份认证。
//#define SDCARD_ENABLE           1 // 从 SD 卡运行 G-code；设为 2 时启用 YModem 上传。
//#define MPG_ENABLE              1 // 启用手轮 MPG 接口；需要串口数据流以及普通模式和 MPG 模式之间的切换方式。
                                    // 1：通过握手引脚切换模式。
                                    // 2：通过 CMD_MPG_MODE_TOGGLE（0x8B）命令字符切换模式。
//#define KEYPAD_ENABLE           1 // 1：使用 I2C 键盘输入。
                                    // 2：使用串口数据流输入；如果 MPG_ENABLE 大于 0，则与 MPG 共用串口数据流。
//#define DISPLAY_ENABLE          9 // 设为 9 使用 I2C 显示协议，设为 17 使用 I2C LED 协议；其他选项可能由插件提供。
//#define MACROS_ENABLE           2 // 宏插件；宏可以由键盘插件或辅助输入触发。
                                    // 设为 1 使用辅助输入触发，设为 2 使用键盘触发，设为 3 使用两者。
//#define N_MACROS                4 // 启用的宏数量，最多 8 个；注释掉时，辅助输入触发默认为 4 个，否则默认为 8 个。

// ======================= 6. 机器功能插件 ================================
// 以下选项属于 grblHAL/第三方扩展，不是原始 Grbl 的基础运动功能。
// OpenPnP：贴片机扩展；PLASMA：等离子/THC；EMBROIDERY：刺绣。
// PPI/LASER_*：激光相关；FANS：M106/M107；ODOMETER：里程统计。
// 标注“尚未完成”的功能应视为实验功能，启用前检查源码和 CMake。
//#define ODOMETER_ENABLE         1 // 里程统计插件。
//#define PLASMA_ENABLE           1 // 等离子（THC）插件；尚未完成。
//#define EMBROIDERY_ENABLE       1 // 刺绣插件；尚未完成。
//#define PPI_ENABLE              1 // 激光 PPI 插件；尚未完成。
//#define LASER_COOLANT_ENABLE    1 // 激光冷却插件；尚未完成。
//#define LASER_OVD_ENABLE        1 // 在转速控制模式且主轴关闭时，启用用于 PWM 超速输出的 M 代码。
//#define LB_CLUSTERS_ENABLE      1 // LaserBurn 集群支持。
//#define OPENPNP_ENABLE          1 // OpenPnP 插件；尚未完成。

// ======================= 7. Trinamic 步进驱动 ============================
// TRINAMIC_ENABLE 只能选择一种芯片型号：2130、2209、2240、2660 或 5160。
// 还需要 SPI/UART、CS/地址、电机资源、采样电阻和 trinamic CMake 目标。
// TRINAMIC_DEV 仅用于开发调试，不要用于生产固件。
//#define TRINAMIC_ENABLE      2130 // 支持 Trinamic TMC2130 步进驱动器。
//#define TRINAMIC_ENABLE      5160 // 支持 Trinamic TMC5160 步进驱动器。
//#define TRINAMIC_ENABLE      2209 // 支持 Trinamic TMC2209 步进驱动器。
//#define TRINAMIC_ENABLE      2660 // 支持 Trinamic TMC2660 步进驱动器。
//#define TRINAMIC_R_SENSE      110 // 采样电阻，单位为毫欧；2130 和 2209 默认 110，5160 默认 75。
//#define TRINAMIC_ENABLE      2240 // 支持 Trinamic TMC2240 步进驱动器。
//#define TRINAMIC_R_REF         12 // R_REF 电阻，单位为千欧，用于 2240；默认值为 12。
//#define TRINAMIC_I2C            1 // Trinamic I2C-SPI 桥接接口。
//#define TRINAMIC_DEV            1 // 开发模式，增加若干用于调试的 M 代码；不要在生产固件中启用。

// ===================== 8. 存储、风扇和辅助输出 ===========================
// FANS_ENABLE：风扇控制；EEPROM_ENABLE：外部 EEPROM/FRAM 容量。
// EEPROM_IS_FRAM：外部芯片为 FRAM 时取消 EEPROM 写延时。
// RGB_LED_ENABLE：RGB 灯带；PWM_SERVO_ENABLE：M280；BLTOUCH_ENABLE：M401/M402。
// BLTouch 需要同时拥有 PWM 输出和 Probe 输入。
//#define FANS_ENABLE             1 // 通过 M106/M107 启用风扇控制，同时启用 fans 插件。
//#define EEPROM_ENABLE          16 // 支持 I2C EEPROM/FRAM；容量参数：16=2K、32=4K、64=8K、128=16K、256=32K。
//#define EEPROM_IS_FRAM          1 // 启用 EEPROM 且芯片为 FRAM 时取消注释，以移除写入延时。
//#define ESTOP_ENABLE            0 // 启用后，复位引脚有效时只执行实时报告请求。
                                    // 注意：如果保持注释，默认设置由 COMPATIBILITY_LEVEL 决定。
//#define RGB_LED_ENABLE          2 // 设为 1 启用灯带长度设置 $536 和 $537；设为 2 时还启用 M150 LED 灯带控制。
//#define PWM_SERVO_ENABLE        1 // 启用 M280 PWM 舵机支持；至少需要一个支持 PWM 的辅助输出。
//#define BLTOUCH_ENABLE          1 // 启用 M401/M402 BLTouch 支持；需要并占用一个辅助 PWM 舵机输出。
//#define EVENTOUT_ENABLE         1 // 启用事件（触发器）绑定，用于控制辅助输出。
//#define ESP_AT_ENABLE           1 // 支持通过 UART 连接、运行 ESP-AT 的 ESP32 进行 Telnet 通信。
//#define FEED_OVERRIDE_ENABLE    1 // 启用 M200 进给倍率覆盖控制。
//#define HOMING_PULLOFF_ENABLE   1 // 启用各轴独立的回零退让距离设置。

// ========================= 9. I/O 扩展器 ================================
// 这些功能使用外部 I2C ADC、DAC、数字 I/O 或 THC 扩展器。
// 启用前确认 I2C 总线、地址、供电和对应插件 CMake 目标。
// I/O 扩展器：
//#define MCP3221_ENABLE          1 // MCP3221 I2C 12 位 ADC 输入，默认地址为 0x9A（MCP3221_ADDRESS）。
//#define MCP4725_ENABLE          1 // MCP4725 I2C 12 位 DAC 输出，默认地址为 0xC0（MCP3221_ADDRESS）。
//#define MCP23017_ENABLE         1 // MCP23017 I2C 16 路数字 I/O，默认地址为 0x40（MCP23017_ADDRESS）。
                                    // 1：A 口为输出，B 口为输入。
                                    // 2：A 口和 B 口均为输出。
                                    // 3：A 口和 B 口均为输入。
//#define PCA9654E_ENABLE         1 // PCA9654E I2C 8 路数字输出，默认地址为 0x40（PCA9654E_ADDRESS）。
//#define THCAD2_ENABLE           1 // 电压转频率 ADC 转换器，可用于 PA1 和 PB3。
//#define FNC_EXPANDER_ENABLE     1 // FluidNC STM32F103 型 I/O 扩展器（Airedale）。

// ======================== 10. 可选输入信号 ===============================
// 这些信号通常从 AUX 输入资源自动分配，资源不足时可能分配失败。
// 启用后使用 $pins 检查最终引脚：Probe2、Toolsetter、安全门、电机故障、
// 电机预警、Probe 断线、Stop Disable、Block Delete、Single Block、限位覆盖。
// 可选控制信号：
// 以下信号会分配到辅助输入引脚。使用 $pins 命令检查最终分配结果。
// 注意：如果可用引脚不足，分配可能会静默失败。
//#define PROBE_ENABLE            0 // 默认已启用；取消注释可禁用 Probe 输入，设为 2 可启用继电器切换式 Probe。
//#define PROBE2_ENABLE           1 // 启用第二路普通 Probe 输入；具体分配引脚可能由板卡预先定义。
//#define TOOLSETTER_ENABLE       1 // 启用对刀仪输入；具体分配引脚可能由板卡预先定义。
//#define SAFETY_DOOR_ENABLE      1 // 启用安全门输入。
//#define MOTOR_FAULT_ENABLE      1 // 启用电机故障输入。
//#define MOTOR_WARNING_ENABLE    1 // 启用电机预警输入。
//#define PROBE_DISCONNECT_ENABLE 1 // 启用 Probe 断线检测输入。
//#define STOP_DISABLE_ENABLE     1 // 启用停止功能屏蔽输入。
//#define BLOCK_DELETE_ENABLE     1 // 启用程序段跳过（Block Delete）输入。
//#define SINGLE_BLOCK_ENABLE     1 // 启用单段运行输入。
//#define LIMITS_OVERRIDE_ENABLE  1 // 启用限位覆盖输入。

// ======================= 11. 双电机和自动找正 ============================
// *_GANGED：一个轴使用两个电机；*_AUTO_SQUARE：回零时两个电机独立找正。
// *_GANGED_LIM_MAX：将额外限位输入作为最大行程限位。
// 这些选项要求板卡有额外电机通道和限位资源，不能只取消注释使用。
// 以下配置用于支持额外电机通道的板卡，可启用轴分组和/或自动找正。
//#define X_GANGED            1
//#define X_AUTO_SQUARE       1
//#define Y_GANGED            1
//#define Y_AUTO_SQUARE       1
//#define Z_GANGED            1
//#define Z_AUTO_SQUARE       1
// 对于分组轴，如果有可用输入，可将限位开关配置为最大行程限位开关。
// 注意：如果板卡映射已经定义了最大限位输入，此配置将被忽略。
//#define X_GANGED_LIM_MAX    1
//#define Y_GANGED_LIM_MAX    1
//#define Z_GANGED_LIM_MAX    1
//

// ======================= 12. 网络派生配置 ================================
// 定义 _WIZCHIP_ 会自动打开 ETHERNET_ENABLE。
// ETHERNET 或 WEBUI 打开后，Telnet 和 WebSocket 默认打开。
// FTP/HTTP/WebDAV、mDNS、SSDP、MQTT 仍需按文件系统和网络需求单独启用。
#ifdef _WIZCHIP_
#define ETHERNET_ENABLE 1
#endif

#if ETHERNET_ENABLE || WEBUI_ENABLE
#define TELNET_ENABLE       1 // Telnet 服务；需要启用以太网数据流。
#define WEBSOCKET_ENABLE    1 // WebSocket 服务；需要启用以太网数据流。
//#define MDNS_ENABLE         1 // mDNS 服务。
//#define SSDP_ENABLE         1 // SSDP 服务；需要启用 HTTP。
//#define MQTT_ENABLE         1 // MQTT 客户端 API；仅在插件代码需要时启用。
#if SDCARD_ENABLE || WEBUI_ENABLE
//#define FTP_ENABLE         1 // FTP 服务；需要启用 SD 卡。
//#define HTTP_ENABLE         1 // HTTP 服务；需要启用 SD 卡。
//#define WEBDAV_ENABLE       1 // WebDAV 协议；需要启用 HTTP 服务和 SD 卡。
#endif

// ======================= 13. 网络默认参数 ================================
// 以下是编译期默认值，不等于运行时网络一定已经可用。
// NETWORK_IPMODE：0=静态 IP，1=DHCP，2=AutoIP。
// 以下宏显示了默认值；需要时取消注释并修改。
//#define NETWORK_HOSTNAME        "grblHAL" // 网络主机名。
//#define NETWORK_IPMODE          1 // 0=静态 IP，1=DHCP，2=AutoIP。
//#define NETWORK_IP              "192.168.5.1" // 本机 IP 地址。
//#define NETWORK_GATEWAY         "192.168.5.1" // 网关地址。
//#define NETWORK_MASK            "255.255.255.0" // 子网掩码。
//#define NETWORK_FTP_PORT        21 // FTP 端口。
//#define NETWORK_TELNET_PORT     23 // Telnet 端口。
//#define NETWORK_HTTP_PORT       80 // HTTP 端口。
#if HTTP_ENABLE
//#define NETWORK_WEBSOCKET_PORT  81 // WebSocket 端口；HTTP 已启用时使用独立端口。
#else
//#define NETWORK_WEBSOCKET_PORT  80 // WebSocket 端口；HTTP 未启用时使用默认端口。
#endif
#endif
