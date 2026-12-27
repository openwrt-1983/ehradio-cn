# 2026-12-25 s3_supermini 板型配置与分区表

## 板型

Super Mini ESP32-S3（4MB Flash + 2MB PSRAM，引脚 GP 命名 = GPIO 编号）。
配置目录：`myesp32/s3_supermini/`（自包含，独立于官方 builds/ 体系）。

## 引脚配置（myoptions.h）

| 功能 | 配置 |
|---|---|
| OLED | SSD1306 128x64，I2C SDA=GP8 / SCL=GP18 |
| 功放 | MAX98357A I2S：BCLK=GP5 / LRCK=GP4 / DIN=GP6 |
| 按键 | OLED 模块 4 键：BTN_PLAY=GP7 / BTN_PREV=GP2 / BTN_NEXT=GP9 / BTN_MODE=GP1 |
| RGB 灯 | 板载 WS2812：RGB_LED_PIN=GP48 |
| 电池 | 板载锂电池充电（B+/B-）：BATTERY_PIN=GP39（需分压电路） |
| 语言 | DSP_LOCALE "zh_CN"（屏幕 + WebUI 同语言） |

无旋钮/触摸屏/IR（相应引脚留默认 255，不定义 ENC_STEPS）。

## 分区表（builds/partitions/ehradio_4MB.csv，仅 s3_supermini 使用）

| 分区 | 偏移 | 大小 |
|---|---|---|
| nvs | 0x9000 | 20 KB |
| otadata | 0xe000 | 8 KB（单分区布局，闲置占位） |
| app0 | 0x10000 | **3.57 MB**（固件） |
| littlefs | 0x3A5000 | **364 KB**（www gzip 后约 107KB + 电台列表） |

- 官方原版 littlefs 768KB，定制为 364KB，app0 相应扩容
- 依据：实测 data/www gzip 后仅 106.6KB，364KB 装网页 + 约两千台电台绑绑有余
- 官方更新源码若把表改回 768KB（0x340000, 0x0C0000），按本记录改回 364KB（0x3A5000, 0x5B000）

## 编译环境

- PlatformIO 6.2.0 装在 `/mnt/sdb1/esp32/env/python/bin/pio`（esp32 目录下，持久可用）
- build.sh 自动用该路径，找不到时回退 PATH 里的 pio

## out/ 归档（源码目录下）

```
out/
├── 4m/   ← 本次固件（ehradio-cn-0x0-bootloader.bin + ehradio-cn-0x8000-partitions.bin + ehradio-cn-0x10000-firmware.bin + ehradio-cn-0x3A5000-littlefs.bin）
├── 8m/   ← 待用
└── 16m/  ← 待用
```

烧录四个文件：bootloader@0x0、partitions@0x8000、firmware@0x10000、littlefs@0x3A5000；或只烧根目录全量包 `ehradio-cn-0x0-full.bin` 到 0x0。

> AI生成
