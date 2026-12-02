# FCEUmm 核心

本模块是备选的 NES 核心。其模拟器为 FCEUmm（FCE Ultra "mappers modified"，即映射器修改版），来自 Game & Watch Retro-Go 的下游快照，提交为 `1961864d746f72310111ba79deaa6caeda41ab78`，其中 `external/fceumm-go` 树为 `c4f14139b994f119abe21bf57393f82d0f6ad579`。源码包包含本构建所用的文件。[Game & Watch Retro-Go 上游](https://github.com/sylverb/game-and-watch-retro-go)

## 许可证

- FCEUmm 版权所有 (C) 1998 BERO、(C) 2002 Xodnizel，以及 [fceumm/Authors](fceumm/Authors) 中列出的贡献者，按 GNU GPL v2 或更高版本发布。许可证文本位于 [fceumm/Copying](fceumm/Copying)。除同一树中的头文件和数据表外，每个包含的源码文件都带有 GPL 声明。
- [fceumm/md5.c](fceumm/md5.c) 中的 MD5 实现由 Christophe Devine 编写，遵循 GPL。
- [adapter.c](adapter.c) 中的适配层和 [port/](port/) 中的平台层按 GNU GPL v2 或更高版本发布。

## 未包含的上游组件

- `boards/fceu-emu2413.c` 和 `.h`：用于 VRC7 音频的 YM2413 模拟器。所附副本没有许可证声明。映射器 85（VRC7）不参与构建。
- `filter.c` 和 `fcoeffs.h`：音频输出滤波器。音频采样已禁用，移植版提供空操作的滤波器。
- `cheat.c`、`fds.c`、`fds_apu.c`、`nsf.c`、`unif.c`、`vsuni.c`、输入外设、NTSC 滤波器以及 libretro 驱动。Famicom Disk System 需要 BIOS，因此不受支持。
- 其他所有映射器板卡。完整集合无法装入 512 KiB 的模块窗口。

## 映射器

0 NROM、1 MMC1、2 UNROM、3 CNROM、4 MMC3、5 MMC5、7 ANROM、9 MMC2、10 MMC4、11 Color Dreams、13 CPROM、16 Bandai 24C02、18 Jaleco SS880006、19 Namcot 106、21、22、23 和 25 Konami VRC2/VRC4、24 和 26 Konami VRC6、32 Irem G-101、33 Taito TC0190FMC/TC0350FMR、34 Irem I-IM/BNROM、48 Taito TCxxx、64 Tengen RAMBO-1、65 Irem H3001、66 MHROM、67 Sunsoft FZII、68 Sunsoft mapper 4、69 Sunsoft-5/FME-7、70 Bandai discrete、71 Camerica BF9093、72 Jaleco JF-17、73 Konami VRC3、75 Konami VRC1、76 Namcot 108 rev. A、77 Irem LROG017、78 Irem 74HC161/32、79 AVE/C&E/TXC、80 和 207 Taito X1-005、82 Taito X1-017、86 Jaleco JF-13、87 74×139/74 discrete、88 Namco 3433、89 Sunsoft-3、92 Jaleco JF-19、93 Sunsoft-3R、94 HVC-UN1ROM、95 Namcot 108 rev. B、96 Bandai Oeka Kids、97 Irem TAM-S1、118 TKSROM、119 NES-TQROM、140 Jaleco JF-11/14、152、154、158 Tengen 800037、159 Bandai 24C01、180、184、185、206 Nintendo DE(1)ROM、210 以及 232 BMC Quattro。名称沿用上游映射器表中的叫法。

## 改动

每个修改过的上游文件顶部都带有注明日期的 `OpenOSC-RetroGo` 标记。

- `fceu-cart.c`、`fceu-cart.h`：chip 0 的 PRG 和 CHR ROM 通过移植版的页缓存读取：八个 8 KiB PRG 页和六十四个 1 KiB CHR 页。当 CPU、PPU、MMC5 或命名表映射指向某页时，该页保持驻留。新的 CHR 页会在任何映射项改变之前先被查找。
- `boards/mmc5.c`、`boards/n106.c`、`boards/68.c`、`pputile.h`：这些板卡直接构建的 CHR 指针现在改为来自缓存。
- `ines.c`：ROM 保留在文件中。游戏数据库的校验和通过流式读取文件计算。数据库表保留在 RAM 中，而非 Game & Watch 的 flash 段。
- `ppu.c`：扫描线渲染到两行缓冲中，并在每行完成时转换为 RGB565。背景移位寄存器被保存在状态中，并在开机时清零。
- 内存分配使用每游戏竞技场（arena）。诊断打印、`rand` 和 C 堆在构建时被替换。

## 行为

- `.nes` 扩展名与 `nes` 模块共用。加载器会在两者之间选择。
- 支持 iNES 和 NES 2.0 头，ROM 最大 8 MiB，可带可选 trainer。输出为 256×240。来自 NES 2.0 头或游戏数据库的 PAL 和 Dendy 游戏以 50 Hz 运行。
- 音频采样已关闭。APU 长度计数器、帧计数器 IRQ、DMC DMA 和 IRQ 以及映射器 IRQ 按上游方式运行。
- 控制遵循 NES 手柄。当头声明电池时保存电池备份 RAM。快照使用本构建的 FCEUmm 状态格式。
