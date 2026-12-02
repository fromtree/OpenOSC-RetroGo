# TamaLIB —— 与硬件无关的拓麻歌子 P1 模拟库

## 请注意：本分支已针对 G&W Retro-Go 做过修改和优化。

## 简介

TamaLib 是一个从零构建的、与硬件无关的拓麻歌子 P1（Tamagotchi P1）模拟库。它自包含，目标是运行在任何性能足够的平台上，从微控制器（MCU）到台式计算机，从而将虚拟生命传播到数字世界的各个角落。

迄今为止，它已被成功移植到多个平台：
- 台式计算机（更多信息请查看 [TamaTool](https://github.com/jcrona/tamatool/)）
- 基于 STM32F072 MCU 的开发板（更多信息请查看 [MCUGotchi](https://github.com/jcrona/mcugotchi/)）
- OpenTama，一块基于 STM32L072 MCU 的开发板（更多信息请查看 [OpenTama](https://github.com/Sparkr-tech/opentama) 和 [MCUGotchi](https://github.com/jcrona/mcugotchi/)）
- Arduino UNO（更多信息请查看 [ArduinoGotchi](https://github.com/GaryZ88/ArduinoGotchi/)）
- R 软件环境（更多信息请查看 [tamaR](https://github.com/almarch/tamaR/)）

## 导入 TamaLIB

TamaLIB 不能原样使用。要在特定目标上"创造生命"，你需要将所有与 TamaLIB 相关的 __.c__ 和 __.h__ 文件导入你的项目（例如放在 __lib__ 子目录中），使用提供的模板创建 __hal_types.h__ 文件，并实现 __hal_t__ 结构体——它将作为 TamaLIB 与你的操作系统或 SDK 之间的抽象层（详细信息见 __hal.h__）。该抽象层基本上把 TamaLIB 与目标设备的按钮、时钟、音频和屏幕连接起来，同时定义 TamaLIB 用于表示 4 位、5 位、8 位、12 位、13 位和 32 位变量的 C 类型。完成后，你就可以在项目中调用 TamaLIB API。

## 使用 TamaLIB API

基本流程：
```
/* ... */

/* 注册 HAL */
tamalib_register_hal(&my_hal);

/* ... */

/* 初始化 TamaLIB */
tamalib_init(my_program, my_breakpoints, 1000000); // my_breakpoints 可以为 NULL，1000000 表示时间戳以 us 为单位

/* ... */

/* 进入 TamaLIB 主循环 */
tamalib_mainloop();

/* ... */

/* 释放 TamaLIB */
tamalib_release();

/* ... */
```
随后，你的主项目应使用 `tamalib_set_button()` 函数将任何按钮输入转发给 TamaLIB。

作为 `tamalib_mainloop()` 的替代方案，如果你的执行流程需要比简单主循环更复杂的结构，可以直接调用 `tamalib_step()`。在这种情况下，TamaLIB 既不会调用 HAL 的 `handler()` 函数，也不会自行调用 HAL 的 `update_screen()` 函数。

## 许可证

TamaLIB 按 GPLv2 许可证发布。更多信息请见 LICENSE 文件。

## 硬件信息

拓麻歌子 P1 基于一颗
[爱普生 E0C6S46 MCU](https://download.epson-europe.com/pub/electronics-de/asmic/4bit/62family/technicalmanual/tm_6s46.pdf)，
运行频率为 32,768 kHz。其 LCD 为 32x16 黑白像素，带有 8 个图标。
据我所知，网上流传的 ROM 是从一张芯片裸片的高清照片中提取的。ROM 的掩膜足够清晰，可以被光学读取。这些照片可以在[这里](https://siliconpr0n.org/map/bandai/tamagotchi-v1/)看到（感谢 asterick 提供链接！）。
我很乐意看到有人在 P2 上完成同样的工作，并在 TamaLIB/TamaTool 中加入对它的支持！

__  
版权所有 (C) 2021 Jean-Christophe Rona
