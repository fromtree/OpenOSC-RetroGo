# 许可证声明

## Retro-Go 上游项目

- 面向 ODROID-GO 的 Retro-Go 版权所有 (C) 2020 Alex Duchesne。其上游 README 列出 GNU GPL v2 及组件特定的例外条款。[Retro-Go 源码与致谢](https://github.com/ducalex/retro-go)、[Retro-Go GPL v2 正文](https://github.com/ducalex/retro-go/blob/master/COPYING)
- Game & Watch Retro-Go 将 Retro-Go 移植到任天堂 Game & Watch。本项目从 sylverb 分支的下游快照导入了若干核心，快照提交为 `1961864d746f72310111ba79deaa6caeda41ab78`。[kbeckmann 的原始 Game & Watch 移植](https://github.com/kbeckmann/game-and-watch-retro-go)、[sylverb 的 Game & Watch Retro-Go 分支](https://github.com/sylverb/game-and-watch-retro-go)、[Game & Watch Retro-Go GPL v2 正文](https://github.com/sylverb/game-and-watch-retro-go/blob/msx_wsv_genesis/LICENSE)
- Game & Watch 移植版使用 `retro-go-stm32` 提供多个模拟器核心。导入的快照树为 `8e7a660d514da1a80eb5f87a8a35016d3af32adc`。[retro-go-stm32 源码](https://github.com/sylverb/retro-go-stm32)、[retro-go-stm32 GPL v2 正文](https://github.com/sylverb/retro-go-stm32/blob/main/COPYING)

## 组件

- 固件使用 OpenOSC 驱动和启动代码，遵循 GNU GPL v3。许可证文本位于项目根目录。[OpenOSC](https://github.com/bve/OpenOSC)
- GB/GBC 模块使用来自 `retro-go-stm32` 树的 GnuBoy。本移植适配了 ROM 分库访问、状态序列化、RTC 处理和音频寄存器模拟。对应的 GPL v2 文本随核心一并提供。[GnuBoy COPYING](../cores/gb/gnuboy/COPYING)
- Nofrendo 版权所有 (C) 1998–2000 Matthew Conte 及贡献者，按 GNU Library General Public License v2 发布。[Nofrendo 复制条款](../cores/nes/nofrendo/COPYING)
- FCEUmm 版权所有 (C) 1998 BERO、(C) 2002 Xodnizel 及贡献者，按 GPL v2 或更高版本发布。[FCEUmm 声明](../cores/fceumm/NOTICE.md)、[FCEUmm 复制条款](../cores/fceumm/fceumm/Copying)
- PCE-Go 来自 Game & Watch Retro-Go 的 `retro-go-stm32` 树。其源码包含 GPL 声明和原始致谢信息。[PCE-Go 复制条款](../cores/pce/pce-go/COPYING)
- ProSystem 版权所有 (C) 2005 Greg Stanton 及贡献者，按 GPL v2 或更高版本发布。[ProSystem 许可证](../cores/a7800/prosystem/License.txt)
- SMS Plus GX 保留该模拟器的上游声明。SMS Plus GX、BareMSX 和 Gwenesis 使用 superzazu/z80，提交为 `d64fe10a2274e5e40019b1086bf7d8990cbc5f23`，版权所有 (c) 2019 Nicolas Allemand，按 MIT 许可证发布。[SMS Plus GX 声明](../cores/sms/NOTICE.md)、[Z80 许可证](../cores/common/z80/LICENSE)
- Atari 2600 模拟使用 Tia，提交为 `6ae5bf998fe7a7842294089db17fc86fd73db1f0`。[Tia 复制条款](../cores/a2600/tia/COPYING)、[Tia 源码](https://github.com/warmenhoven/tia)
- Amstrad CPC 模拟使用 chips，提交为 `7ef8776f637a6424ac615da64de6b968b06de791`。[chips 许可证](../cores/cpc/vendor/LICENSE)、[chips 源码](https://github.com/floooh/chips)
- 由 bzhxx 开发的 LCD Game Emulator 来自 Game & Watch Retro-Go 树 `51e3ab3af356e1cb684e6997719e54b385993eeb`。LCD 模块使用 Igor Pavlov 的公有领域 LZMA 解码器和 ChaN 的 TJpgDec R0.03。[LCD Game Emulator 源码](https://github.com/bzhxx/LCD-Game-Emulator)、[LCD Game Emulator 许可证](../cores/gw/lcd/LICENSE)、[LZMA 解码器声明](../cores/gw/lzma/LzmaDec.c)、[TJpgDec 声明](../cores/gw/jpeg/tjpgd.c)
- Gwenesis 来自 Game & Watch Retro-Go，并附带其捆绑的 Musashi 68000 CPU。源码文件保留组件特定的声明。[Gwenesis 许可证文件](../cores/md/gwenesis/LICENSE)、[Musashi 声明](../cores/md/gwenesis/cpu/m68kcpu.c)
- BareMSX 来自提交 `66df161d0356bffd9f73b366e663437f2074b621`。V9938 模拟包含基于 MAME 的 V9938 实现（作者 Aaron Giles 和 Nathan Woods）的成果。[BareMSX 许可证](../cores/msx/baremsx/LICENSE)、[MAME V9938 声明](../cores/msx/baremsx/MAME-V9938-LICENSE)
- TGB Dual 来自 Game & Watch Retro-Go 树 `4d5e46bb5ac46072df3b0c8ca768988a5de84a85`。[TGB Dual 复制条款](../cores/tgbdual/tgbdual/COPYING)
- O2EM 来自 Game & Watch Retro-Go 树 `4a4f305fe71ef5f500fc02c8fef584c110cbe6cc`。[O2EM 许可证](../cores/videopac/o2em/COPYING)
- Supervision 接口借鉴了 Game & Watch Retro-Go 树中的 Potator。CPU 代码版权所有 (C) 2022 Troy Schrapel，来自提交 `aae98cb14386d832cb7357c99626520b6590bc24` 的 vrEmu6502。[Potator 许可证](../cores/wsv/Potator-LICENSE)、[vrEmu6502 许可证](../cores/wsv/vremu6502/LICENSE)
- TamaLIB 版权所有 (C) 2021 Jean-Christophe Rona，按 GPL v2 或更高版本发布。[TamaLIB 许可证](../cores/tama/tamalib/LICENSE)
- Arm CMSIS Cortex-M7 版权所有 (c) 2009–2019 Arm Limited，按 Apache 2.0 发布。STM32H7 HAL 版权所有 2017 STMicroelectronics，按 BSD 3-Clause 发布。OpenOSC CMSIS STM32H7B0xx 头文件保留 2019 年 STMicroelectronics 声明。[CMSIS 许可证](CMSIS-Apache-2.0.txt)、[HAL 许可证](STM32-HAL.txt)
- FatFs R0.16（含补丁 2）版权所有 (C) 2025 ChaN。[FatFs 声明](FatFs.txt)
- 最初的 Pixel Lab 和核心测试 ROM 生成器及其输出按 CC0-1.0 发布。

发布源码归档包含对应的固件和核心源码及其构建规则。
