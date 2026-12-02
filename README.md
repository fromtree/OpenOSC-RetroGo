# OpenOSC-RetroGo

我的侄子很喜欢玩我的示波器，所以我做了这个构建，给他准备了几款复古游戏试试。这只是一个好玩的小副业项目。

该构建将 OpenOSC 和 Retro-Go 整合到 ZT703S 与 ZT706S 上。它通过原厂 OpenOSC Recovery 安装，并从示波器的 FAT 卷加载模拟器核心。

| 开机时按住 | 进入 |
| --- | --- |
| 不按键 | OpenOSC |
| **F4** | Retro-Go |
| **F2** | OpenOSC Recovery。若同时按住两个键，F2 优先。 |

## 安装

使用与你机型对应的 `.osc` 文件（`openosc-retro-go-zt703s.osc` 或 `openosc-retro-go-zt706s.osc`），以及你想玩的游戏系统对应的 `.rgc` 模块。两者都可在发布下载和本地构建中获取。

1. 按住 **F2** 开机。将对应的 `.osc` 文件复制到示波器 U 盘的 `/openosc/UPDATE` 目录，然后安全弹出。
2. 在 Recovery 中选择 **Update Firmware（更新固件）**，确认目标机型后继续。该安装包会同时更新 OpenOSC 和 Retro-Go。
3. 按 **F4** 返回 Recovery 菜单并重新连接 U 盘。将 `.rgc` 模块复制到 `/openosc/games/cores`，ROM 复制到 `/openosc/games/roms`，所需的 BIOS 文件复制到 `/openosc/games/bios`。这些目录可以直接在电脑上创建，Retro-Go 首次启动时也会自动创建。
4. 弹出 U 盘，按住 **F4** 重启直到出现游戏库。松开按键，用方向键选择 ROM，按 **F1** 开始游戏。

如果游戏库为某个文件找到了多个模拟器，用**上/下**键和 **F1** 进行选择。

## 支持的核心

| 模块 | 系统 | 游戏镜像 |
| --- | --- | --- |
| `a2600.rgc` | Atari 2600 | `.a26`、`.a2600` |
| `a7800.rgc` | Atari 7800 | `.a78`、`.a7800` |
| `cpc.rgc` | Amstrad CPC6128 | `.dsk` |
| `fceumm.rgc` | NES（FCEUmm） | `.nes` |
| `gb.rgc` | Game Boy 与 Game Boy Color（GnuBoy） | `.gb`、`.gbc` |
| `gw.rgc` | Game & Watch LCD | `.gw` |
| `md.rgc` | Mega Drive 与 Genesis | `.md`、`.gen` |
| `msx.rgc` | MSX、MSX2 与 MSX2+ | `.msx`、`.mx2`、`.mxp`、`.dsk` |
| `nes.rgc` | NES（Nofrendo） | `.nes` |
| `pce.rgc` | PC Engine 与 TurboGrafx-16 | `.pce` |
| `sms.rgc` | Master System、Game Gear、SG-1000 与 ColecoVision | `.sms`、`.gg`、`.sg`、`.col` |
| `tama.rgc` | Tamagotchi P1 | `.tama` |
| `tgbdual.rgc` | Game Boy 与 Game Boy Color（TGB Dual） | `.gb`、`.gbc` |
| `videopac.rgc` | Videopac 与 Odyssey² | `.o2`、`.videopac` |
| `wsv.rgc` | Watara Supervision | `.wsv`、`.sv` |

将所需的 BIOS 文件放在 `/openosc/games/bios` 目录下。

| 系统 | 所需文件 |
| --- | --- |
| Amstrad CPC6128 | `cpc6128-os.rom`、`cpc6128-basic.rom`、`amsdos.rom`（各 16 KiB） |
| ColecoVision | `colecovision.rom`（8 KiB） |
| MSX | `msx.rom`（32 KiB） |
| MSX2 | `msx2.rom`（32 KiB）、`msx2-ext.rom`（16 KiB），玩磁盘游戏还需 `msx-disk.rom`（16 KiB） |
| MSX2+ | `msx2plus.rom`（32 KiB）与 `msx2plus-ext.rom`（16 KiB） |
| Videopac 与 Odyssey² | `odyssey2.rom`（1 KiB）与 `odyssey2-vdc.bin`（512 字节） |
| Philips Videopac+ | 以 `odyssey2.rom` 提供兼容的 G7400 BIOS，另加 `odyssey2-vdc.bin` 与 `videopac-vpp.bin`（2.5 KiB） |

## 游玩与存档

方向键默认负责移动。F1/F2 对应 Start/Select，F3/F4 对应 A/B。在 Mega Drive 和 Genesis 上，F1/F2 对应 C/Start。长按 **MENU** 半秒可暂停。在菜单中，**MENU** 或 F1 用于确认，F2 用于返回或取消。

在暂停菜单中选择**控制 / 按键映射**，或在游戏库中按 F3，即可编辑所选核心的按键绑定。选择一个动作，按 **MENU**，再按下你想分配的物理按键。**AUTO**、**HOLD** 和 **MODE** 可分配给核心支持的任意动作。在确认界面按 **MENU** 确认新绑定，或按 F2 取消。若发生冲突，两个动作会交换各自的绑定。若所选动作原本未绑定，则另一动作变为未绑定。按 F3 清除绑定，按 F4 恢复默认设置。

在游戏库中按 **F2**，或在暂停菜单中选择**设置**，可调整显示或 CPU 时钟。在**亮度**下，用左/右方向键预览 10% 到 100% 的亮度，按 **MENU** 保存选择。菜单顶部会显示预估电量和电压。

在 **CPU 时钟**下，选择 200、280、340 或 360 MHz，按 **MENU** 应用该速度，直到下次重启。340 和 360 MHz 属于实验性超频。重启后 Retro-Go 以 200 MHz 启动。

带电池存档 SRAM 的核心会在打开游戏时读取存档。可用**保存卡带**手动保存。Retro-Go 也会在退出游戏时以及游戏过程中每 90 秒自动保存。**保存状态**和**读取状态**用于支持该功能的核心的模拟器快照。存档和映射分别位于 `/openosc/games/saves` 和 `/openosc/games/controls`。在暂停菜单中选择**返回 OpenOSC**，或在游戏库中按 F4，即可重启进入 OpenOSC。

在游戏或菜单中长按电源键两秒可关机。Retro-Go 会在关机前保存卡带数据并刷新存储。

音频输出已禁用。

## 本地构建

使用 Linux，并准备 Git、GNU Make、Python 3.9 或更高版本、PlatformIO，以及一份 [OpenOSC](https://github.com/bve/OpenOSC) 源码。

```sh
make OPENOSC=../OpenOSC
```

构建过程会将本地 OpenOSC 的 `main` 分支与 `origin/main` 比较：若本地 `main` 包含远端最新提交，则选用本地 `main`，否则选用远端最新提交。要锁定源码，可将 `OPENOSC_REF` 设为本地标签或提交。PlatformIO 会安装 OpenOSC 指定的 ARM 工具链。如需使用其他安装版本，可设置 `ARM_PREFIX`。

两个整合安装包、所有已构建的核心模块、构建来源信息和校验和都会输出到 `build/combined/dist`。使用 `make PROFILE=1` 可在 `build/profile/combined` 下生成带性能分析的构建。

## 自动发布

GitHub Actions 每 10 分钟检查一次 OpenOSC 的新稳定版本，并在 `main` 分支上的发布工作流或 `VERSION` 发生变化时触发检查。它会构建两个机型的安装包、校验发布校验和，并连同所有核心模块和源代码一起发布。[发布工作流](.github/workflows/release.yml)

## 许可证

参见[许可证与组件声明](LICENSES/README.md)。
