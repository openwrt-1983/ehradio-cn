# s3_supermini

ESP32-S3 SuperMini 板级目录（ehradio / PlatformIO 体系，自包含汉化增强包）。

## 硬件

- Super Mini ESP32-S3（4MB Flash + 2MB PSRAM，引脚 GP 命名 = GPIO 编号）
- 显示屏：SSD1306 128x64 OLED（I2C，来自 0.96 寸 OLED 模块带 4 按键）
- 音频：MAX98357A I2S 功放（BCLK=GP5 LRCK=GP4 DIN=GP6）
- RGB：板载 WS2812（GP48 DIN）
- 电池：板载锂电池充电（B+/B-），ADC 读取 GP39（需分压电路）
- 按键：OLED 模块 4 键 → BTN_PLAY=GP7 / BTN_PREV=GP2 / BTN_NEXT=GP9 / BTN_MODE=GP1
- 无旋钮、无触摸屏

## 目录内容

| 文件 | 说明 |
|---|---|
| `platformio.ini` | PlatformIO 编译环境（4MB QIO flash + OPI PSRAM，ehradio_4MB.csv 分区表：app0 3.57MB + littlefs 364KB） |
| `myoptions.h` | 引脚配置（屏幕/音频），`DSP_LOCALE "zh_CN"` 全汉化 |
| `locale/display/zh_CN.json` | 屏幕文字汉化（81 键） |
| `locale/www/zh_CN.json` | WebUI 汉化（274 键） |
| `build.sh` | 一键编译（复制配置 + 部署汉化 + 生成头文件 + pio run） |
| `改动记录.md` | 汉化改动清单与官方源码更新后的迁移指南 |
| `work/` | 归档目录（固件、图片、日志） |

## 编译

```bash
./myesp32/s3_supermini/build.sh
```

本目录独立于官方 `builds/` 体系，官方更新 platformio.ini 模板时不影响此配置。
整个文件夹可复制到任意 ehradio 官方源码下使用，编译出来即汉化增强固件。

## 待确认

- OLED 引脚 SDA=GP8 / SCL=GP18 为按 Super Mini 板引脚选的默认值，接线后按实际修改 `myoptions.h`
- 4 个按键引脚（PLAY=7/PREV=2/NEXT=9/MODE=1）按模块接线实际修改
- 电池 ADC 用 GP39，需外接分压电路（若板载已有分压则直接用）
- 若 OLED 模块实为 SH1106 控制器，把 `DSP_MODEL` 改为 `DSP_SH1106`

> AI生成
