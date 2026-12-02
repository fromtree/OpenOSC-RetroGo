# SMS Plus GX 核心

本模块运行 Master System、Game Gear、SG-1000 和 ColecoVision 的 ROM。其模拟器为 SMS Plus GX，来自 Game & Watch Retro-Go 的下游快照，提交为 `1961864d746f72310111ba79deaa6caeda41ab78`，其中 `retro-go-stm32` 树为 `8e7a660d514da1a80eb5f87a8a35016d3af32adc`，源自 `retro-go-stm32/smsplusgx-go/components/smsplus`。[Game & Watch Retro-Go 上游](https://github.com/sylverb/game-and-watch-retro-go)、[retro-go-stm32 上游](https://github.com/sylverb/retro-go-stm32)

## 许可证

- SMS Plus GX 版权所有 (C) 1998-2007 Charles MacDonald，另有 Eke-Eke 的补充代码，按 GNU GPL v2 或更高版本发布。许可证文本位于 [smsplus/LICENSE](smsplus/LICENSE)。
- [z80/](../common/z80/) 中的 Z80 CPU 是 [superzazu/z80](https://github.com/superzazu/z80)，提交为 `d64fe10a2274e5e40019b1086bf7d8990cbc5f23`，版权所有 (c) 2019 Nicolas Allemand，按 MIT 许可证发布。文件 `z80.c`、`z80.h` 和 `LICENSE` 未经修改。许可证文本位于 [z80/LICENSE](../common/z80/LICENSE)。
- [adapter.c](adapter.c) 中的适配层，以及 [smsplus/cpu/sms_z80.c](smsplus/cpu/sms_z80.c) 和 [smsplus/cpu/sms_z80.h](smsplus/cpu/sms_z80.h) 中的 CPU 粘合层，按 GNU GPL v2 或更高版本发布。

## 未包含的上游文件

- `coleco_bios.h`：内嵌的 ColecoVision BIOS。请以 `/openosc/games/bios/colecovision.rom`（8192 字节）提供。
- `sound/sn76489.*`、`sound/emu2413.*`、`sound/ym2413.*`、`sound/fmintf.*` 以及音色表。宿主没有音频输出。
- `state.c`、`state.h`，以及 `loadrom.c` 的 `load_rom` 函数。适配层实现了 ROM 访问和快照。
- `cpu/z80.c`、`cpu/z80.h`、`cpu/cpuintrf.h` 和 `cpu/osd_cpu.h`：源自 MAME 的 Z80 核心及其头文件。它们由 superzazu 核心替代。
- `PORTING` 和 CMake 文件。

## 改动

修改过的文件在其头部带有标记。

- 卡带 ROM 通过由十四个 16 KiB 页组成的缓存读取。Z80 内存映射引用的页保持驻留。ROM 最大 4 MiB，可带可选的 512 字节复制器头。
- 粘合层将 superzazu 核心构建为单个翻译单元，并保留上游 CPU 接口。周期在指令开始时计入，待处理的中断在下一条指令前响应，IRQ 为电平触发，NMI 在上升沿触发。该核心通过粘合层通过了 ZEXDOC 和 ZEXALL 测试。在最初的 1 亿条 ZEXALL 指令中，其寄存器和周期跟踪与被替代的核心一致。
- 256 KiB 位平面表、64 KiB 精灵优先级表和 32 KiB TMS 多色表按需计算。
- 扫描线在渲染时转换为 RGB565，因此调色板更改逐行生效。
- SMS 背景渲染器为滚动行被裁剪的首列预留了边距，并使用非对齐安全的行缓冲访问。
- `z80_read_unmapped()` 正确索引 1 KiB 内存映射，并通过粘合层读取程序计数器。
- 不模拟 SMS BIOS 槽。禁用卡带读取的游戏会读到未映射内存。
- 音频接口丢弃 PSG 和 FM 写入。这些芯片不产生中断，也没有 CPU 可读寄存器。Mark III FM 检测锁存器在禁用 FM 的情况下保持上游行为。

## 行为

- 文件扩展名决定系统：`.sms`、`.gg`、`.sg` 和 `.col`。头和上游游戏数据库会细化 SMS 与 Game Gear 的设置，包括映射器、区域、PAL 时序和 Game Gear 的 SMS 模式。
- SMS、SG-1000 和 ColecoVision 输出为 256×192，Game Gear 为 160×144。Codemasters 的 SMS 游戏使用 256×224。其他 224 行和 240 行模式居中并裁剪。PAL 游戏以 50 Hz 运行。
- 按钮 1 为 B，按钮 2 为 A。在 SMS 和 SG-1000 上 Start 对应 Pause，在 Game Gear 上对应 Start。在 ColecoVision 上，Start 配合无方向、上、右、下、左、A 或 B 分别进入数字小键盘的 1、2、3、4、5、6 或 0。Select 配合相同的按键分别进入 #、\*、9、8、7、6 或 5。
- 卡带 SRAM 为 32 KiB，在游戏映射后保存。快照约 58 KiB。
- 桨、Light Phaser 和 Sports Pad 游戏可被识别，但没有模拟输入。
