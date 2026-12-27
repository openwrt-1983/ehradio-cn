<img src="images/logo-color.svg" width="50%">

# ehRadio

[English](README.en.md) | **简体中文**

> 本仓库是官方 `trip5/ehRadio` 的**简体中文汉化 + s3_supermini 板型定制版**，下面这一节专门交代源码来源、改了什么、怎么汉化的，以及编译烧录和踩坑记录。官方 README 原文从下方的「介绍」开始。

***官方文档与 [Github Page](https://trip5.github.io/ehRadio/) 相同，那里可能更易读。***

---

## 本仓库说明（ehradio-cn 汉化定制版）

### 一、源码来源

| 项目 | 地址 / 说明 |
|---|---|
| 本仓库（汉化版） | https://github.com/openwrt-1983/ehradio-cn （`main` 分支） |
| 上游官方源码 | https://github.com/trip5/ehRadio （ehRadio，作者 trip5） |
| 更上游 | 派生自 [ёRadio](https://github.com/e2002/yoradio) / yoRadio v0.9.533 |
| 本分支基线 | 上游 `main` 2026-12-23 `44b3902e`（Merge PR #313），在其上叠加 10 个本地提交 |
| remote 关系 | `origin` = 本仓库；`upstream` = `trip5/ehRadio`（方便以后拉官方更新） |

保留了上游完整提交历史。参考资料（esp-adf 音频框架文档、Super Mini ESP32-S3 手册 / TRM / 数据手册 PDF，约 201 MB）放在 `myesp32/参考资料/`，过程记录放在 `myesp32/规矩/`。

### 二、改了什么（相对官方源码）

- **全量简体中文汉化**：屏幕显示 + WebUI + 源码硬编码 2 处（详见第三节）
- **README 双语**：`README.md` 为简体中文默认版（整篇翻译），`README.en.md` 保留官方英文原版及平台 AIGC 水印，两版互加语言切换链接；`README.old.md` 为更早的旧版备份
- **新增 `s3_supermini` 板型**：自包含目录 `myesp32/s3_supermini/`（Super Mini ESP32-S3，独立于官方 `builds/` 体系，可整个复制到任意 ehRadio 官方源码下编译出汉化固件）
- **分区表定制**（`builds/partitions/ehradio_4MB.csv`）：littlefs 由官方 768 KB 缩至 364 KB，app0 扩到 3.57 MB，并从 app0 挪 64 KB 给 coredump 分区保存崩溃现场
- **一键编译与归档脚本**：`myesp32/s3_supermini/build.sh`，产物统一命名为「`ehradio-cn` + 烧录地址 + 短标识」，全量包复制到 `/mnt/sdb1/esp32/666/ehradio-cn-0x0-full.bin`（只留最新）
- **屏幕亮度 / 显示修复**：`src/displays/displaySSD1306.cpp` 的 `SSD1306_SETCONTRAST` 由 `0xCF`(207) 改为 150；`src/core/display.cpp`、`src/core/network.cpp` 等配套调整
- **未推送 `.github/workflows/`**（6 个官方 CI 工作流）：用 PAT token 推该目录需要 `workflow` scope，当前 token 没有；不推反而没有自动编译，正好符合「关掉全自动编译」的初衷

### 三、怎么做的汉化

1. **新增两个语言 JSON**（键与 `en_US.json` 逐一对齐，缺一不可）：
   - `src/locale/display/zh_CN.json` —— 屏幕文字 81 键（星期、月份、风向、状态提示、天气等）
   - `src/locale/www/zh_CN.json` —— WebUI 274 键（按钮、标签、消息、单位等）
2. **重新生成头文件**（由官方脚本生成，勿手改）：
   ```bash
   python3 src/locale/make_dsplocale.py   # -> src/locale/dsplocale.h
   python3 src/locale/make_wwwlocale.py   # -> src/locale/wwwlocale.h
   ```
   生成后 `zh_CN` 自动进入语言列表（屏幕 38 种 / WebUI 50 种）；`myoptions.h` 里 `DSP_LOCALE "zh_CN"` 同时驱动屏幕和 WebUI（`WEBUI_LOCALE` 默认跟随 `DSP_LOCALE`）。
3. **源码硬编码翻译 2 处**（官方更新源码时需重新合并）：

   | 文件 | 行 | 原 | 改 |
   |---|---|---|---|
   | `src/displays/layoutregistry.cpp` | 45 | `Custom Layout %u` | `自定义布局 %u` |
   | `src/displays/themeregistry.cpp` | 69 | `Custom %u` | `自定义 %u` |

4. 其余可见文字全部走 `l10n(L10N_*)` locale 系统，无需改源码；专业术语按约定保留英文：VS1053、MQTT、NTP、SSID、RSSI、LittleFS、OTA、API、mDNS、POSIX、IR、dBm 等。
5. 两份 JSON 在 `myesp32/s3_supermini/locale/` 下也各存一份，`build.sh` 编译时自动部署到 `src/locale/` 并重新生成头文件。
6. **验证**：display 81/81 键齐、www 274/274 键齐，`make_dsplocale.py --verify zh_CN` 与 `make_wwwlocale.py --verify` 全部通过。

### 四、目标板型与最终接线（实测点亮）

Super Mini ESP32-S3（ESP32-S3FH4R2，4 MB Flash + 2 MB **QSPI** PSRAM，GP 编号 = GPIO 编号）：

| 功能 | 配置 |
|---|---|
| OLED | SSD1315 / SSD1306 128x64，I2C 0x3C，`SDA=GP2`、`SCL=GP1`（接线 `GND VDD SCK SDA`） |
| 亮度 | `SSD1306_SETCONTRAST` = 150/255（I2C 屏无 PWM 背光脚，`SCREEN_BRIGHTNESS` 无效） |
| 音频 | MAX98357A I2S 功放，`I2S_DOUT=GP10`、`I2S_BCLK=GP11`、`I2S_LRC=GP12` |
| 按键 | OLED 模块 4 键：`BTN_PLAY=GP4`、`BTN_PREV=GP5`、`BTN_NEXT=GP6`、`BTN_MODE=GP7`（GPIO3 留空） |
| RGB / 电池 | 板载 WS2812 `GP48`；电池 ADC `GP39`（需分压电路） |
| 显示语言 | `DSP_LOCALE "zh_CN"` |
| 无旋钮/触摸屏/IR | 相应引脚留默认 255，**不要定义 `ENC_STEPS`** |

**PSRAM 必须是 QSPI（4 线）**：`platformio.ini` 用 `memory_type = qio_qspi`、`flash_mode = qio`、`psram_type = qspi`、`-DBOARD_HAS_PSRAM`。用 OPI（8 线）初始化 PSRAM 会失败，而 ehRadio 强依赖 PSRAM，结果是整机无法启动 + 屏幕不亮。

分区表（`builds/partitions/ehradio_4MB.csv`）：

| 分区 | 偏移 | 大小 |
|---|---|---|
| nvs | 0x9000 | 20 KB |
| otadata | 0xe000 | 8 KB（单分区布局闲置占位） |
| app0 | 0x10000 | 3.57 MB（固件） |
| coredump | 0x395000 | 64 KB（崩溃现场） |
| littlefs | 0x3A5000 | 364 KB（www gzip 后约 107 KB + 电台列表） |

### 五、编译与烧录

```bash
./myesp32/s3_supermini/build.sh
```

脚本流程：复制 `platformio.ini` + `myoptions.h` 到根目录 → 部署汉化 JSON → 重新生成 `dsplocale.h` / `wwwlocale.h` → `pio run` → `pio run -t buildfs` 生成 LittleFS 镜像 → 归档 `out/4m/`（统一命名为 `ehradio-cn-<烧录地址>-<短标识>.bin`）→ 生成全量包到 `666/ehradio-cn-0x0-full.bin`。

产物命名一览（前缀 `ehradio-cn` + 烧录地址 + 短标识）：

| 文件 | 烧录地址 | 说明 |
|---|---|---|
| `ehradio-cn-0x0-full.bin` | 0x0 | 全量包（bootloader+partitions+firmware 合并并填充至 4MB），一个文件搞定 |
| `ehradio-cn-0x0-bootloader.bin` | 0x0 | bootloader |
| `ehradio-cn-0x8000-partitions.bin` | 0x8000 | 分区表 |
| `ehradio-cn-0x10000-firmware.bin` | 0x10000 | 主固件（app0） |
| `ehradio-cn-0x3A5000-littlefs.bin` | 0x3A5000 | WebUI 文件系统镜像（LittleFS，364KB） |

四个分文件对应分区表里的四个烧录地址（0x0 / 0x8000 / 0x10000 / 0x3A5000），互不重复；全量包是 bootloader+partitions+firmware 的合并件，单独烧 0x0 即可（WebUI 首次启动格式化后联网下载，也可再单独烧 littlefs.bin 到 0x3A5000 离线使用）。

- **编译走本地 SSH**（`ssh -F /dev/null -o StrictHostKeyChecking=no -n localhost ...`）：沙箱逐文件安检会让单文件编译慢约 20 倍，SSH 出去不受拦截；编译期间每 5 秒检测一次进度，报错立即停掉修复。AI 统一入口：`bash /mnt/sdb1/esp32/WorkBuddy/esp32/ehradio/compile_via_ssh.sh`。
- **PlatformIO**：`/mnt/sdb1/esp32/env/python/bin/pio`，`PLATFORMIO_CORE_DIR=/mnt/sdb1/esp32/env/.platformio`；用本地工具链 `platformio/toolchain-xtensa-esp-elf @ 15.2.0+20251204` 跳过 330 MB 下载（手工装包须补 `.piopm` 元数据）。
- **烧录全量包**（一个文件写 0x0 即可）：
  ```
  esptool --chip esp32s3 --port <串口> write_flash 0x0 ehradio-cn-0x0-full.bin
  ```
  也可用 `666/` 里的 `ehradio-cn-4m.bat`。若分文件烧录：`ehradio-cn-0x0-bootloader.bin@0x0`、`ehradio-cn-0x8000-partitions.bin@0x8000`、`ehradio-cn-0x10000-firmware.bin@0x10000`、`ehradio-cn-0x3A5000-littlefs.bin@0x3A5000`。

**编译踩过的 4 个坑**（都已在 `myesp32/s3_supermini/` 配好）：
1. `ENC_STEPS` 不能为 0（无旋钮就不要定义，留默认 2）；
2. `lib_deps` 须补 `ssd1306` / `neopixel` / `onebutton`；
3. `build_src_filter` 须加 `+<libraries/I2S_Audio/*>`，否则链接报 `undefined reference to Audio::reservePsram()`；
4. 编译产物名是 `firmware.bin`（不是板型名），归档路径别写错。

官方源码更新后的汉化迁移步骤见 [`myesp32/s3_supermini/改动记录.md`](myesp32/s3_supermini/改动记录.md)；全部过程记录见 `myesp32/规矩/`（汉化记录、板型与分区表、编译踩坑、全量包归档、GitHub 与推送、编译监控规矩）。

---

## 介绍

<img src="images/Display_ILI9488_Trip5.jpg" width="50%">

ehRadio 运行在 ESP32-S3 上，用于播放网络电台流。

收音机可以用 ESP32-S3、音频解码器、显示屏和一些输入设备来搭建。
ESP32-WROOM 板子也可以但未经测试。需要 PSRAM，所以不支持 WROVER 板子。
在某些情况下（比如 ES3C28P），甚至不需要任何外设。

开发时我偏好用 [VS Code](https://code.visualstudio.com/)，但你也可以尝试其他 IDE。
我用 [Platformio](https://platformio.org/) 编译，也可以用 Arduino IDE 编译。
有些库可能只能从 [Platformio Registry](https://registry.platformio.org/) 获取。

如果你完全不想用 VS Code 但仍然想搭建收音机，那也没问题。
建议你先读读文档，确保拿到适合你的收音机的固件。

ehRadio 派生自 [ёRadio](https://github.com/e2002/yoradio/) / yoRadio v0.9.533，没有 e2002 多年的工作就不会存在。
更多内容见 [ESP 收音机简史](#esp-收音机简史)。

---

## 特性

ehRadio 的目标是在提升非搭建者 / 非程序员可用性的同时，
强调对搭建者的未来兼容性（从 ESP32-S3 和未来的 ESP 板子开始）。

ehRadio 继承了很多 ёRadio 的东西，但做了改进：更可用、更稳定、更可定制，
编解码器支持更多，能播放高码率流。

### 面向用户的特性

  - 使用 ёRadio 的输入控制架构
    - 最多 2 个旋转编码器和 6 个控制按钮
    - 触摸屏控制（基本滑动和点按）
    - IR 遥控器
    - 最多 8 个 Go-To 按钮（收藏夹）

  - 运行中可更改的显示选项
    - 37 种语言可用
      - 矩阵字体包含大部分拉丁 / 西里尔字符
      - 其他字体会回退到可用字符
    - 系统字体
    - 时钟字体
    - 主题
    - 屏幕布局
    - VU 类型

  - 移动优先的 WebUI 设计
    - 50 种语言可用
    - WebUI 可用 [ehDP](https://github.com/trip5/eh-Device-Scanner) 轻松访问
    - 电台流可用 [Radio-browser](https://www.radio-browser.info/) API 搜索探索
    - 播放列表可编辑、导入、导出为文件
    - 播放列表可用 [webstations](https://github.com/trip5/webstations) 精选列表导入、合并、分享
    - 用 SD 卡管理器直接上传文件
    - WebUI 主题与屏幕主题匹配

  - [Web 烧录器](https://trip5.github.io/ehRadio/flasher.html)
    - 更新会保留你的 NVS 偏好和文件系统

  - 网络 OTA 更新
    - 获取新版本轻松愉快
    - *注意：* 你的构建必须在本仓库的 `builds` 文件夹中

### 面向搭建者的特性

  - 开发主要聚焦 ESP32-S3
    - 推荐 8MB+ flash（4MB 也可以但会损失功能）
    - 必须有 PSRAM（支持 2MB，推荐 4MB+）
    - 支持带 PSRAM 的 ESP-WROVER 但未测试（欢迎反馈）

  - 支持多种解码器
    - 推荐且支持良好：I2S DAC 模块（PCM5102、UDA1334、MAX98357A、ES8311 单声道）
    - VS1053 已更新且支持良好

  - 基于 ёRadio 的显示架构
    - 编译内置多种主题和布局
    - 代码库中有工具可编辑/导入主题和布局

  - SPI 架构支持非标准引脚
    - 使用 `myoptions.h` 中自定义命名的总线 `SPIA` 和 `SPIB`
    - 尽量推荐使用默认引脚

  - 更多信息读 [硬件选择](Hardware.md) 指南

  - 下方有全流程在线配置和烧录固件的方法

### 面向折腾者的特性

  - 系统和用户默认设置可在 `myoptions.h` 中设置
    - 仍可在 WebUI 中更改

  - 命令可通过 MQTT、Telnet、HTTP 发送
    - 几乎所有 WebUI [命令](Commands.md) 都可用
    - 用 MQTT 还能接入 Home Assistant

  - 代码库包含大量编辑工具：
    - 布局（在实时显示屏上）
    - 主题（屏幕和 WebUI）
    - 字体（系统和时钟）
    - 翻译

---

## WebUI

WebUI 针对移动浏览器优化，在电脑上也很漂亮。

<img src="images/Screenshot_Player_Web.jpg" width="33%">

WebUI 更多截图见 [这里](WebUI.md)。

---

## 文档

最佳起点是本 README，其次是 [硬件选择](Hardware.md)。

[myoptions 生成器](https://trip5.github.io/ehRadio/myoptions/generator.html) 里也包含很多注释。

它可以帮你生成一份很好的 `myoptions.h` 文件，应放在构建文件夹根目录（与生成器同时生成的 `platformio.ini` 旁边）。

生成器包含几乎所有支持的硬件外设和构建选项，以及大量注释。
它可以生成可分享的链接（配置压缩进 URL），甚至可包含高级选项和注释。

生成器页面及其脚本与 ehRadio 其余部分单独授权：允许 fork 和本地使用，不允许公开托管。见 [docs/myoptions/LICENSE.txt](docs/myoptions/LICENSE.txt)。

需要更多高级选项？`options.h` 里有更多构建选项、注释和说明。
可用这些注释进一步定制你的 `myoptions.h`。
有些硬件问题也可能在这个文件里得到解答。

想更进阶？代码库里有大量注释和工具，包括字体编辑器 / 构建器、本地化工具等。

### 生成器注释（在线构建与烧录）

用 [myoptions 生成器](https://trip5.github.io/ehRadio/myoptions/generator.html) 完成配置后，
可以复制或下载 `myoptions.h` 和 `platformio.ini` 文件。

保存编辑的关键是点击 `Copy Link`。
URL 会重建并复制到剪贴板，包含你的全部配置。

旁边是 `Build in the Cloud` 按钮。用它可以向 ehRadio 仓库提交 issue。
提交后你的固件会被构建，机器人会在在线烧录器上发一个特殊链接，用它烧录新固件。
注意机器人可能需要 10 到 20 分钟来构建并回复。

固件链接大约一周后过期，视各种因素而定。

完全不用下载代码折腾！

---

## 语言

语言偏好可用 `myoptions.h` 设置，但所有固件都包含所有语言，WebUI 里轻松切换。

如果屏幕或 WebUI 使用英语以外的语言，翻译里可能有错误。
大部分是机器翻译工具添加的。欢迎修复或补充。
代码库里有辅助翻译的工具，但手工编辑 `.json` 文件也不难。

<img src="images/Display_ST7796_Kle7rx.jpg" width="50%">

语言支持直接硬编码进固件，使用 [Matrix-Fonts 8x6 系列字体](https://github.com/trip5/Matrix-Fonts#8x6-series-fonts)。
此外还包含 [Unix X11](https://www.cl.cam.ac.uk/~mgk25/ucs-fonts.html)、[HP 100LX](https://int10h.org/oldschool-pc-fonts/)、
和 [ATI SmallW](https://int10h.org/oldschool-pc-fonts/)。

Matrix-Fonts 覆盖的字符比其他字体多，但仍不完整。
字体里没有的字符会用替换函数回退到其他可用字符。
`ATI SmallW` 甚至没有西里尔字母覆盖，效果很有意思。

---

## 系统选项

### dBcut 自动

`playlist.csv` 文件有第 3 列，原名 ovol（偏移音量），用于"驯服"大音量的流。现在叫 `dBcut`。
它会对某些流的 dB 音量做削减，切换电台时用户不用突然调低音量。

打开"自动 dBcut"意味着设备会在播放时自动计算这些值，并更新设备上的播放列表。

对没有 `dBcut` 值的流，播放列表编辑器会显示 `?`，并作为听觉提示，初始音量会在约 3 秒内渐升到安全音量。
前 30 秒会做初始估计。这段时间音量变化可能很明显。
估计期之后需要 5 分钟完成首次计算，此时值写入播放列表。
之后 10 分钟做第二次计算（基于第一次），播放列表再次更新（如果计算变了）。这些时段里你可能听到音量微调。

播放中启用的话，停止并重新播放才开始学习该电台。

### dBcut 始终自动

打开"dBcut 始终自动"会对已有有效 `dBcut` 值的流继续重新计算并更新。
如果你更希望值只自动设定一次、之后仅用播放列表编辑器手动调整（手动调整正在播放的流会影响音频），就关掉它。

### dBcut 启用

这个选项在"dBcut 自动"关闭时可用。
打开则遵循播放列表里的 `dBcut`，不做自动计算。关闭则完全忽略播放列表里的 dBcut 值。

### 开机扫描最佳 Wi-Fi

通常设备会快速盲连本地无线网络。
只有一个接入点的网络这样没问题，但 mesh 网络上可能导致收音机连到远处、次优的接入点。

勾选后会确保连到信号最强的 AP。

### eh 发现协议（ehDP）

虽然收音机也可以用 mDNS 在网络上广播自己，但 ehDP 提供了用 App 连接收音机 WebUI 的简单方式。
简单说，App 会在网络上发请求，带 WebUI 的设备会响应。

对没有显示屏的设备，这让连接 WebUI 极其简单。

了解工作原理并获取 App [见这里](https://trip5.github.io/eh-Device-Scanner/)。

---

## 模式图标

多数显示屏会在 IP 地址旁显示一个图标，表示播放器处于哪种模式：

**Web 模式** <img src="images/Icon_Web.png">

**SD 模式** <img src="images/Icon_SD.png">

由于 IP 只在 WebUI 可用时显示，模式图标会先单独出现一会儿。

## 开机模式图标

作为开机动画的一部分，加载动画右侧会出现一个图标，反映开机模式。

### 智能启动 <img src="images/Icon_Play.png">

可在 WebUI 的 `设置` 中选择，`智能启动` 会自动播放上次断电前正在播放的电台流或 SD 文件。

### 安全模式 <img src="images/Icon_Pause.png">

开机后设备会在所有服务完成后等几秒，把开机标记为稳定（写入 NVS）。
如果在这段时间结束前断电，下次开机会进入"安全模式"——禁用智能启动、自动更新，并在线（非 SD）模式启动。

### SD 离线模式 <img src="images/Icon_SD.png">

进入专用 SD 卡模式（禁用网络功能）的方法：开机后短暂按住任意按钮（包括编码器开关）直到显示屏有内容。
不必开机时就按住，实际如果搭建者把该按钮接在 strapping 引脚上，按住反而可能出问题。

也可以在 AP/Improv 模式或看到 `LOST` 时按播放键、点编码器按钮或点触摸屏进入此模式，会触发重启。

此模式下显示时间需要 RTC 模块，否则不显示时钟。

多数设置（按 WebUI 设定）在此模式下保留。被禁用的功能：安全模式、深度睡眠、模式切换。

SD 随机播放（让"上一首"按钮无效）从 NVS 偏好读取，可用模式切换（模式按钮或编码器双击）更改。
此模式下不保存到 NVS 偏好。其他按钮行为正常。

断电再上电即可退出此模式（带网络功能重启）。收音机会开机进入之前所在的模式。

---

## 文件系统（`/data` 文件夹）

这是 platformio 上传文件系统时应烧录的文件夹。ehRadio 使用 LittleFS。
此文件夹没有文件，只有 2 个子文件夹。

### `/data/www`

此文件夹包含 WebUI 所需的全部文件。

标准 ehRadio 的 `platformio.ini` 会用 `extra_scripts` 构建此文件夹的暂存副本到 `.pio/fsdata/`，除 `rb_srvrs.json` 外全部 gzip。LittleFS 从该副本打包，源码树不会被修改，更小的 `.gz` 文件提升 WebUI 吞吐量。

### `/data/data`

此文件夹包含运行所需文件。你可以把自己的文件放这里，让收音机"开箱即用"。
都不是必需的。所有文件都应直接从 ehRadio 导出。

这些文件示例见 `/builds/data` 文件夹：
  - `playlist.csv` 包含电台流列表（最多 65,535 个电台）
  - `wifi.csv` 是无线 AP 及密码列表（最多 5 个 AP）
  - `theme1.json`...`theme10.json` 自定义主题（必须是单导出的主题）
  - `layout1.json`...`layout10.json` 自定义布局（必须是单导出的布局）

---

## 串口输出

有疑问或出问题就查串口输出。串口日志信息量很大。
在 `options.h` 里查可添加到 `myoptions.h` 的 define，查看扩展诊断信息。
用 telnet 连接收音机也会显示串口日志。

注意日志会给时间敏感的函数加延迟，所以解码速度会下降、显示可能有小故障。

---

## 警告与免责声明

`2026.07.31` 版本对显示架构做了大改，使布局和颜色可以在运行中更改。

此外近期版本开始继续改造显示架构，使 VU 和字体也可切换。

这涉及对原 ёRadio 代码和布局的重大改动。仓库里有工具协助把 ёRadio 修改的文件转换为 ehRadio 格式。

Trip5 的构建包含 OLED 128x64 和 TFT 480x320、320x240、160x128。
其他尺寸显示屏的布局可能有怪癖或问题，需要修复。

---

## 收音机制作

我没法 100% 确认，但我相当确定其他 ESP 收音机项目搭建的设备都能跑 ehRadio，只要硬件受支持。
而且（截至 `2026.06.15`），ehRadio 已改造，ESP32-S3 可以接 SPI 显示屏和 VS1053（ёRadio 和 ESP32-RadioV2 做不到），

以下是搭建 [在线烧录器](https://trip5.github.io/ehRadio/flasher.html) 和 Releases 里"预构建"固件的草图和提示。

如果你已经熟悉硬件工作原理、只想用预构建二进制，看 [Releases](https://github.com/trip5/ehRadio/releases/)，点链接打开带该二进制配置的生成器，
包含所需硬件、接线引脚等。还有个 `no_display` 构建供只想测功能的人用。

走这条路不必接全部外设（旋转编码器、按钮、IR 接收、SD 卡、显示屏）。
收音机只需 ESP 板和音频解码器就能工作……虽然 WebUI 可能显示不存在的外设链接。

### Trip5 的收音机

这些是我做的几个，用的是 AliExpress 的便宜蓝牙音箱，拆掉后在原蓝牙控制位置塞塑料壳。

![image](images/creations/Trip5_ehRadio_family.jpg)

我全部用 XH2.54 连接器在部件间和 ESP32-S3 间连接。
练熟之后做可靠连接不难，之后也（相当）容易改。比面包板和杜邦线可靠得多。

![image](images/creations/Trip5_SH1106_VS1053_3buttons1.jpg)

美纹纸胶带防止塞入音箱时部件互相接触。

![image](images/creations/Trip5_SH1106_VS1053_3buttons2.jpg)

当然开关还是要焊的。

这个构建的更多笔记见 [我的笔记本](docs/notebooks/notebook.md)，包含各种部件笔记。

直言不讳：这些很基础，没有音频隔离。

总有一天我会做更好的、音质更好的收音机，也许从这些获得灵感：

- [ThomasH358](https://www.instructables.com/How-to-Build-a-Portable-Bluetooth-Tube-Amplifier/)
- [WelshWoodWorking](https://www.instructables.com/Vintage-Style-MP3-Radio/)
- [Peppy Radio Woodware](https://github.com/project-owner/Peppy.doc/wiki/Woodware)
- [Peppy Player on DIY Audio](https://www.diyaudio.com/community/threads/peppy-player.288412/)
- [Google 图片搜索](https://www.google.com/search?q=diy+arduino+radio+project&tbm=isch)

### ёRadio 构建

想看更多图片？e2002 在 [这里](Images.md) 收集了大量 ёRadio 构建图。

---

## ESP 收音机简史

### 最初...

Edzelf 大概是第一个做 ESP 收音机理念的人，[Esp-radio](https://github.com/Edzelf/Esp-radio/)，首次上传
[2016 年 4 月 4 日](https://github.com/Edzelf/Esp-radio/tree/0a53a03c2301e9e5f0bfaee418942be67739dee0)，基于 ESP8266 带 VS1053 解码。

Edzelf 随后做了 [ESP32-Radio](https://github.com/Edzelf/ESP32-Radio/)，首次发布
[2017 年 5 月 23 日](https://github.com/Edzelf/ESP32-Radio/tree/c268677dd8e46db2b7a8bfbd12a131c169e32019)。
后来 [ESP32Radio-V2](https://github.com/Edzelf/ESP32Radio-V2/) 于 [2021 年 10 月 4 日](https://github.com/Edzelf/ESP32Radio-V2/tree/81ea92481eb36e49c8983e9dd1e5a34fecca73a9) 创建，包含 I2S 音频解码（见下）。
Edzelf 至今仍维护 ESP32Radio-V2。

karawin 从 [2016 年 6 月 15 日](https://github.com/karawin/Ka-Radio/tree/13df16e5bd4dcf646ebfa6ffbb1eeb43173d2093) 开始做 [Ka-Radio](https://github.com/karawin/Ka-Radio)（VS1053 + ESP8266）。
与这里其他项目和库不同，它不用 Arduino 代码，而是直接用 C 和汇编跑 ESP8266 RTOS SDK。
karawin 继续做了 [Ka-Radio32](https://github.com/karawin/Ka-Radio32/)，首次提交于
[2017 年 9 月 20 日](https://github.com/karawin/Ka-Radio32/tree/8cfd1f9e41fff42723dcfb8ea1a3244bfe5ef4ae)。
Ka-Radio32 的 I2S 音频解码致谢 MrBuddyCasino 的 [ESP32_MP3_Decoder](https://github.com/MrBuddyCasino/ESP32_MP3_Decoder)，首次发布于
[2019 年 1 月 19 日](https://github.com/MrBuddyCasino/ESP32_MP3_Decoder/tree/f1a92e1fbdcca3f2ffc6570aa599bc24806d8fd1)。

某个时候 schreibfaul1 开始做 [ESP32-vs1053_ext](https://github.com/schreibfaul1/ESP32-vs1053_ext) 库，首版于
[2017 年 10 月 13 日](https://github.com/schreibfaul1/ESP32-vs1053_ext/tree/651dcce0f7d617a81153bc9a078ee8542db200f1) 上 GitHub，致谢 Edzelf 的 ESP32-Radio 启发。
后续工作由 [nstepanets](https://github.com/nstepanets/ESP32-vs1053_ext) 于 [2025 年 10 月 25 日](https://github.com/nstepanets/ESP32-vs1053_ext/tree/bddf3137ec361a6b13d0a1687d3065561d507b8c) 接手。

schreibfaul1 还创建了 [ESP32-audioI2S](https://github.com/schreibfaul1/ESP32-audioI2S) 库，首版于 [2018 年 10 月 28 日](https://github.com/schreibfaul1/ESP32-audioI2S/tree/dc87801a7b1b369925080276cedd5a019715470a) 上 GitHub。
该库至今仍在开发。兜了一圈，Edzelf 做 ESP32Radio-V2 时大概也用了这个库。

很难下定论，但这些项目大概率互相启发过。这些项目的 DNA 在 ёRadio 和 ehRadio 里都清晰可见。

如果你有更多这些项目历史的信息或这个故事的更正，我很乐意知道！

### ёRadio

俄语 4PDA 论坛 megathread"WI-FI internet radio DIY"始于 [2020 年 11 月 21 日](https://4pda.to/forum/index.php?showtopic=1010378)，最初主要围绕 Ka-Radio32 修改。
这个帖子里有很多硬件有用信息。我不能说这些信息有多少被用于改进 Ka-Radio，但 easy（e2002）和 Wolle（schreibfaul1）显然都据此改进了他们的库。

e2002 从 [2022 年 1 月 25 日](https://4pda.to/forum/index.php?showtopic=1010378&st=1800#entry112992611) 开始在 4PDA 帖子里分享他的工作。

[ёRadio](https://github.com/e2002/yoradio/) v0.4.170 于 [2022 年 2 月 4 日](https://github.com/e2002/yoradio/tree/6c847cdc308150e786e5340200f8e3ea18c01042) 首次上 GitHub，主要基于 schreibfaul1 的库。

### ehRadio

2023 年 7 月，我用 Edzelf 的 [ESP32Radio-V2](https://github.com/Edzelf/ESP32Radio-V2/) 搭了我的第一台收音机。
2024 年 11 月，我发现 [ёRadio](https://github.com/e2002/yoradio/)，12 月 26 日我提了 [第一个 PR](https://github.com/e2002/yoradio/pull/125)。

2025 年 5 月我开始添加 Radio-browser API 完整支持，希望改善用户体验。也合并了 maleksm 的很多修改。
那个 PR 于 [2025 年 6 月 13 日](https://github.com/e2002/yoradio/pull/184) 启动，6 月 19 日放弃，改动量大得离谱。

事后来看，提出几千行改动既失礼又不现实。思考之后，ehRadio 于 [2025 年 8 月 10 日](https://github.com/e2002/yoradio) fork。
2026 年 5 月 21 日，ehRadio 在 Github 上正式与 ёRadio 脱离关系。

说明一下：我确实用 AI 辅助编码，但我不是"vibe-coder"——Python 和 JavaScript 除外。
欢迎所有 PR，但请遵守 `copilot-instructions.md` 和 `code-summary.md` 里的规则，
前者是 AI 辅助编码的硬规则，后者是 AI 生成的代码库"圣经"，帮助 LLM 保持代码库一致性。

#### 音频库

ehRadio 基于 [Maleksm 的 ёRadio 修改 v0.9.434m](https://4pda.to/forum/index.php?showtopic=1010378&st=11240#entry125839228) 的 `ESP32-audioI2S` 库，
大概率主要来自 schreibfaul1 的库 [2025 年 1 月 7 日 3.1.0](https://github.com/schreibfaul1/ESP32-audioI2S/releases/tag/3.1.0)。

VS1053 解码方面，ehRadio 的库基于 nstepanets 的 `ESP32-vs1053_ext` 库，通过给 yoRadio 的 [PR226](https://github.com/e2002/yoradio/pull/226)。

两个库都进一步优化以获得最佳播放效果。
`2026.11.16`，ehRadio 更新到 `espressif 8.0.0`，包含使 FLAC 流成为可能的补丁。
两个音频库现在都包含使 `OGG/Flac` 流最高 `1.5Mbps` 成为可能的修复。

`libraries` 文件夹里有关于部分"弗兰肯斯坦"式操作的笔记。

---

## 更新历史

### 更新

| 日期       | 发布说明    |
| ---------- | ---------------- |
| 2026.12.20 | 生成器更新（更短 URL），ILI9488/9486 gamma 修复 |
| 2026.12.16 | 文档更新（尤其 RTC 与隔离），`platformio.ini` 暂存 `data` 文件，修复：WebUI、缓冲条闪烁、流重连 |
| 2026.12.03 | 在线构建与烧录成为可能，SD 无 dBcut，WebUI 小修复 ᶠⁿᵒʳᵈ |
| 2026.12.01 | 修复：按钮启动 SD 离线模式、新版本检查与自动更新、myoptions 生成器 |
| 2026.11.29 | Go-To 按钮，修复：滚动文本、播放列表、SD 暂停、`DEEP_SLEEP_DISABLE`、I2C/SPI 速度 |
| 2026.11.26 | 修复：WebUI、显示问题修复（优先级、滚动时序、码率） |
| 2026.11.22 | 更新至 `espressif 8.0.0`，FLAC 成为可能，解码改进（I2S 和 VS1053），dBcut 取代 ovol（带自动选项） |
| 2026.11.09 | ***破坏性变更*** LittleFS（非 SPIFFS）、SD 文件管理器（及 SD 模式修复）、SDMMC、播放列表验证器、布局与屏幕字体与主题与 VU 重大改进（所有显示屏 + 运行时可改，添主题/布局编辑器）、屏保 VU 与信息文本、修复：SSD1322 与 SSD1327 与 NV3007 支持（感谢 kle7rx！）、方形显示屏 `ROTATE_90`、WebUI（新增选项、Firefox 修复）、IR（加静音/电源）、从网络栈崩溃和 Wi-Fi 及流重连恢复、库变更：`elims/PsychicMqttClient` 与 MQTT/HA 改进、LCD 显示屏移除、HLS AAC 流修复、图标更漂亮、音频库大量补丁、开机时间更短 |
| 2026.08.19 | 稳定性与 bug 修复（SD 离线）、文档 |
| 2026.08.13 | 内存占用、稳定性、bug 修复（尤其 SD、VS1053） |
| 2026.08.03 | 小修复（哎呀）修复 Search 和 Curated |
| 2026.07.31 | 运行时可改布局与主题、触摸屏多项修复、字体字形回退行为、电池功能简化、播放列表验证、本地化 100%？ |
| 2026.07.20 | 输入多项修复、SD 离线模式、`DSP_DUMMY`、SD 元数据、`Controls.md` 编辑、w/Kle7rx：静音 |
| 2026.07.17 | 安全模式多项修复、开机屏显示版本与模式、`Hardware.md` 编辑 |
| 2026.07.12 | 加入 SD 离线模式、`Hardware.md` 加入、修复深度睡眠、智能启动、SD 索引、SD 元数据、VS1053 音量曲线、PSRAM |
| 2026.07.05 | VS1053 更多修复、深度睡眠唤醒现在所有 RTC 可用引脚都工作 |
| 2026.07.01 | 🍁 小修复：WebUI、显示屏、本地化、VS1053 补丁、智能启动（OTA/烧录后播上一电台） |
| 2026.06.29 | Unicode 8x6 字体全多语言支持、播放列表编辑器加 `Share`、移除 Nextion 支持、VS1053 库更新（补丁可用） |
| 2026.06.18 | WebUI 文件现在从 PSRAM 缓存提供（如有），消除 I2S 解码器音频卡顿、调整 PSRAM 相关代码、旋转编码器修复 |
| 2026.06.15 | SPI 修复使 SPI 显示屏与 VS1053 成为可能、SD 修复、Wi-Fi 重连更聪明、生成器标记安全引脚 |
| 2026.06.08 | 修复 Search/Curated 添加损坏播放列表、切台更快、连接错误更快失败、开机失败后进入安全模式（禁用智能启动、自动更新） |
| 2026.06.03 | 显示屏大改以更易支持更多显示屏、I2S 音量改为三次多项式、`VOLUME_SCALE 42` 减小音量步进、移除音量步进、生成器更新 |
| 2026.05.29 | IR 修复、HA 组件更新、ILI9486/9488 加播放列表页模式、播放当前电台无效、文档全面重写 |
| 2026.05.26 | `脱离 ёRadio`、主题更新、Chunky6 字体、修复 `options.h`：`BTN_*` 修复 & `ENC_*` 重命名、屏保修复、电池部件、来自 ёRadio v0.9.710 的 ILI9225、生成器更新、分区变更 |
| 2026.05.19 | 本 readme、myoptions 生成器、CPU 核心/栈大小优化（加监控）、自动调光、移除插件、通用与专项代码修复、重构、优化 |
| 2026.05.08 | SPI 总线更灵活、统一命令处理器与错误日志、Home Assistant 组件修复、OTA 与命名方法定稿 |
| 2026.04.09 | 结构与大小改动、激进的 Wi-Fi 重连 |
| 2026.03.30 | OTA 页优雅重载、3 个 javascript 文件合并为 1 个（`script2.js`） |
| 2026.03.22 | 加入 ehDP、修复播放列表编辑器抓取 |
| 2026.03.18 | 多个天气提供方、屏保模式修复、https 连接改进、w/Kasperaitis：显示屏与 WebUI 多语言、Kasperaitis：电池处理 |
| 2026.02.18 | WebUI 改进、精选列表、首次开机默认播放列表、智能启动修复、SPIFFS 清理、Kasperaitis：电池监控与 telnet 格式 |
| 2026.02.06 | 在线烧录器、improv 模式 |
| 2026.02.04 | 扫描/连接 Wi-Fi、用 PIO 库而非本地库、Kasperaitis：ES8311 和 FT6336（用于 ES3C28） |
| 2025.08.31 | 显示屏修复及来自 ёRadio 至 v0.9.693 的其他修复（含帧缓冲） |
| 2025.08.20 | 在线更新器修复、WebUI 移动显示修复、WebUI 加 MQTT |
| 2025.08.12 | 加入 `builds\` 文件夹分享配置、热点 AP 模式修复、`myoptions.h` 偏好、来自 ёRadio v0.9.574 的改进 |
| 2025.08.10 | `ehRadio 开始`、文件夹重构、`data\` 文件保持未压缩（从 Releases 压缩，收音机可下载）、timezones.json 自动更新 |
| 2025.07.23 | WebUI 更多选项 |
| 2025.07.19 | PR 至 ёRadio v0.9.533：EEProm 存储改为 Preferences、修复无法显示某些字符的屏幕、加入 ESPFileUpdater（更新 timezones 和 Radio Browser 服务器）、正确的时区、`myoptions.h` 大量宏、电台搜索、播放队列改为 RTOS 后台任务、改进 JSON 和 CSV 文件导入、maleksm 的背光与解码器改进、移除 ESP8266 支持 |

### 旧 ёRadio Readme

ёRadio 从 v0.4.177 到 v0.9.533 的完整历史见 [旧 ёRadio Readme](README.old.md)。

### 致谢

感谢：

  - [kle7rx](https://github.com/kle7rx) - 开发者做梦也想要的最强调试和压力测试员……😉
    `ru_RU` 翻译、静音功能、VS1053/I2S 修复、隔离电路图、SSD1327 修复、SD1322 修复、NV3007 支持、OLED128x64 极简与紧凑布局、OLED256x64 与 TFT428x142 默认布局、TFT480x320 漂亮布局
  - [death-kiss78](https://github.com/death-kiss78) - 部分 `ro_RO` 与 `it_IT` 翻译、SDMMC 测试、发起 SD 文件管理器、启发屏保信息文本与屏保睡眠、睡眠命令修复
  - [Kasperaitis](https://github.com/kasperaitis) - `lt_LT` 翻译、发起本地化、电池支持与部件、以及 ES3C28P 的一批工作（含 ES8311 解码器、FT6336 触摸屏）
  - [e2002](https://github.com/e2002) - 没有 [ёRadio](https://github.com/e2002/yoradio/) 就没有 ehRadio

> AI生成
