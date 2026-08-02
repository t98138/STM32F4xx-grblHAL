# STM32F4xx grblHAL driver

A grblHAL driver for the STM32F401xC, STM32F407xx, STM32F411xE and STM32F446xx ARM processors.

Loosely based on code from robomechs [6-AXIS-USBCNC-GRBL](https://github.com/robomechs/6-AXIS-USBCNC-GRBL) port, updated for the latest STM HAL drivers where appropriate.

## CLion + CMake（本项目的STM32F407移植说明）

本仓库增加了一套面向 STM32F407VET6、8 MHz 外部晶振的 CLion/CMake 配置。它用于验证 grblHAL 核心、STM32F4 底层驱动和 OpenPnP 插件可以在 ARM GCC 工具链下编译、下载和调试。

当前配置文件：

- `CMakeLists.txt`：选择 STM32F407xx、Cortex-M4、启动文件和链接脚本。
- `CMakePresets.json`：Debug 预设 `clion-f407-8mhz` 和 Release 预设 `clion-f407-8mhz-release`。
- `cmake/arm-none-eabi.cmake`：ARM GCC 工具链。
- `Inc/my_machine_clion.h`：本地功能开关。
- `my_machine.h-配置说明.md`：`Inc/my_machine.h` 各配置部分的中文说明。
- `build-clion/`：生成的构建文件，不应提交到 Git。

### 命令行编译

```bash
cmake --preset clion-f407-8mhz
cmake --build build-clion

# 正式版本
cmake --preset clion-f407-8mhz-release
cmake --build build-clion-release
```

Debug 生成文件位于 `build-clion/`，Release 生成文件位于 `build-clion-release/`：

```text
grblhal.elf   调试和GDB使用
grblhal.hex   STM32CubeProgrammer使用
grblhal.bin   二进制烧录文件
grblhal.map   链接和内存分析
```

### CLion配置

1. 用 CLion 打开本仓库根目录。
2. 选择 CMake 预设 `clion-f407-8mhz`。
3. 编译目标选择 `grblhal`。
4. 在“运行 → 编辑配置”中建立 Embedded GDB Server。
5. GDB服务器选择 `OpenOCD` ST-LINK GDB服务器。
6. 使用项目中的 `stm32f407vtx_stlink.cfg` 配置文件。
7. 可执行文件选择 `build-clion/grblhal.elf`。
8. “上传二进制文件”第一次选择“始终”，之后可以选择“如果已更新”。

点击绿色调试按钮时，CLion会通过 ST-LINK 下载程序并进入源码调试。普通的CMake运行按钮不负责STM32烧录。

### 当前板级配置状态

当前 `Inc/my_machine_clion.h` 没有选择最终的自定义PCB映射，因此 `Inc/driver.h` 会使用 `boards/generic_map.h`。这只是编译、下载和调试基线，不能直接作为最终步进电机控制引脚。

完成自有PCB移植时：

1. 新建 `boards/my_machine_map.h`。
2. 在 `Inc/my_machine_clion.h` 中增加 `#define BOARD_MY_MACHINE`。
3. 根据原理图填写步进、方向、使能、限位、串口、主轴和控制输入引脚。
4. 重新编译并逐项验证 GPIO、定时器和串口。

当前默认功能包括三轴和 OpenPnP，Trinamic、USB CDC、以太网、WebUI 和 SD 卡功能关闭。实际使用步进电机前，必须先完成自定义引脚映射。

# 构建方式

本仓库当前只维护 CLion + CMake 构建方式。Web Builder、STM32CubeIDE
工程和 PlatformIO 配置已移除，避免多套构建入口造成配置漂移。

功能宏和板卡映射仍分别位于 `Inc/my_machine_clion.h`、`Inc/my_machine.h`
以及 `boards/`，修改后使用 CMake Debug 或 Release 预设重新构建。

# See also

CNC breakout boards:

[Minimal breakout for Blackpill](https://github.com/avizienis/Minimal-Black-Pill--STM32F4xx-BOB-for-grblHAL) by avizienis.

[CNC breakout for Nucleo-64](https://github.com/terjeio/CNC_Breakout_Nucleo64) by Terje Io.

---
2025-06-27
