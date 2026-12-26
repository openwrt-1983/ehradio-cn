# ESP32-S3 SuperMini 板官方资料归档

> 归档时间：2026-12-25
> 用途：s3_supermini 板级适配（myesp32/s3_supermini/）的官方资料

## 目录内容（板子「官方」资料）

| 文件 | 官方来源 | 说明 |
|------|---------|------|
| `esp32-s3_datasheet_v2.2_cn.pdf` | 乐鑫官方 | ESP32-S3 芯片数据手册（中文，1.6MB） |
| `esp32-s3_TRM_v1.8_cn.pdf` | 乐鑫官方 | ESP32-S3 技术参考手册（中文，15MB） |
| `README.md` | — | 本索引 + 接线表 + 规格 |

**ESP32 通用资料（2026-12-25 用户决定放上级目录 `参考资料/` 根，
不属于本板专属，以后不再挪回本目录）：**

| 目录（位于 `参考资料/` 根） | 说明 |
|---------------------------|------|
| `esp-adf/` | 乐鑫官方 ESP-ADF 音频框架（158MB，docs 已删）——音乐播放源码：`adf_examples/player/`、`adf_examples/music_player/`、`adf_examples/play_music_control/`；本地参考不入库 |
| `esp-idf-examples/i2s/` | ESP-IDF 自带 I2S 官方示例（i2s_basic/i2s_codec/i2s_recorder 等） |

**说明**：板子为 1688 小厂货（ESP32-S3 SuperMini「丐版小智」），
**生产厂家没有公开的文档/原理图/固件仓库**——网上查不到厂家官方资料。
板级适配以「乐鑫官方芯片文档 + 小智社区默认接线」为依据。

## 未能自动下载的官方文档（网站反爬，需浏览器手动下载）

| 文档 | 官方直链 | 备注 |
|------|---------|------|
| ESP32-S3-WROOM-1 模组数据手册 | espressif.com 官网（文档平台已改版，旧链接失效） | 模组级 pinout/天线说明 |
| SSD1306 数据手册 | https://www.alldatasheet.com/datasheet-pdf/download/1425553/ETC/SSD1306.pdf | OLED 驱动芯片 |
| INMP441 数据手册 | invensense.tdk.com 官网 | I2S 麦克风 |
| MAX98357A 数据手册 | https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a.pdf | I2S 功放 |

> 以上四份对适配非必需（核心寄存器逻辑在乐鑫官方文档 + IDF 驱动 + 官方源码里都有），
> 拿到后直接丢进本目录即可。

## 板子规格（多源交叉验证）

- 芯片：ESP32-S3（Xtensa LX7 双核 240MHz，原生 USB Device，AI 向量指令）
- 模组：**ESP32-S3-WROOM-1-N4R2** = Flash 4MB + PSRAM 2MB（「4+2」）
- SRAM：512KB 片内 + 16KB RTC；无线：Wi-Fi b/g/n + BT5(LE)
- USB：板载 USB-C 原生 Device（D+=GPIO20，D-=GPIO19，VBUS=GPIO21），无 CH340

## GPIO 接线（小智官方默认接线，面包板 DIY 方案）

### MAX98357 功放（I2S 输出）
| 模块引脚 | GPIO |
|---------|------|
| LRC | 4 |
| BCLK | 5 |
| DIN | 6 |
| GAIN | GND（音量过大接 3.3V） |
| SD / VIN / GND | 3.3V / 3.3V或5V / GND |

### INMP441 麦克风（I2S 输入）
| 模块引脚 | GPIO |
|---------|------|
| WS | 10 |
| SCK | 11 |
| SD | 3 |
| L/R | GND |
| VDD / GND | 3.3V / GND（接反会烧毁） |

### OLED（外接 1.3" 四脚 SSD1306，I2C）
- 板子无屏，自备 1.3" 四脚 OLED（VCC/GND/SCL/SDA）
- SCL/SDA 引脚由接线决定，config.h 当前占位 GPIO8/18，接线后修改
- 常见规格 128x64（I2C）

## 与当前 C3 板的关键差异

| 项 | aitver C3 板 | s3_supermini |
|----|-------------|-------------|
| 芯片/架构 | C3 RISC-V 单核 160MHz | S3 Xtensa 双核 240MHz |
| PSRAM | 无 | **2MB**（AAC 51.2KB 连续块死结解开） |
| I2S | 单控制器全双工共享 BCLK/WS | mic I2S0 + amp I2S1 分口（官方接线 GPIO 不共享） |
| 音频 codec | NoAudioCodecDuplex | **NoAudioCodecSimplex** |
| OTA | 已砍（ENABLE_OTA=0） | 已砍（同左 + otadata 分区移除） |
| 控制台 | USB-Serial-JTAG | 原生 USB Device |

## 资料来源

- 小智官方接线：https://github.com/IUYSY/xiaozhi-esp32 README「GPIO 接线指引」
- Supermini USB 模式引脚：CSDN 付费文（已取到 USB D+/D-）
- N4R2 规格：什么值得买/百度百科/微雪交叉验证
- 1688 商品页（offerId=1048082309686）：反爬未取到 IO 图，以官方接线表为准

> AI生成
