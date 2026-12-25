# s3_supermini

ESP32-S3 SuperMini 板级目录（ehradio / PlatformIO 体系，自包含汉化增强包）。

## 硬件

- ESP32-S3-WROOM-1-N4R2（4MB Flash + 2MB PSRAM）
- 显示屏：SSD1306 128x64 OLED（I2C）
- 音频：MAX98357A I2S 功放（BCLK=5 LRCK=4 DIN=6）
- 麦克风：INMP441（I2S0：WS=10 SCK=11 SD=3）—— ehradio 不支持麦克风输入，仅功放输出
- 无旋钮、无触摸屏

## 目录内容

| 文件 | 说明 |
|---|---|
| `platformio.ini` | PlatformIO 编译环境（4MB QIO flash + OPI PSRAM，ehradio_4MB.csv 分区表） |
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

- OLED 引脚 SDA=8 / SCL=18 为占位值，接线后按实际修改 `myoptions.h`

> AI生成
