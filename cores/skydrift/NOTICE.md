# 云海疾风 (Sky Drifter) — 声明

本目录包含一个为 OpenOSC-RetroGo 编写的原创伪 3D 峡谷飞行射击游戏核心。

- **作者与来源**：本项目原创，专为 OpenOSC-RetroGo 核心 ABI 编写。
- **游戏设计、渲染器、游戏逻辑**：本项目原创实现，未使用第三方游戏引擎（doomgeneric、id Software 源码等均未使用）。
- **许可证**：GNU General Public License v2 或更高版本（GPL-2.0-or-later）。

## 技术参考说明

伪 3D 扫描线渲染与整数正弦表为常见的实时图形编程技巧，本项目为独立实现。核心遵循 `include/retrogo/core.h` 定义的 ABI 规范（格式 1，ABI 1）。

## 字体

HUD 使用的 5×7 ASCII 点阵字形为公共领域的经典位图字体布局，本项目独立录入。
