# myesp32 板级目录

## 用途

本目录是个人 ESP32 板子的总目录，位于源码仓库根目录，每块板子在下面建立独立子目录，存放板级定义、引脚配置、构建脚本和硬件资料。

实际位置：`/mnt/sdb1/esp32/ym/xiaozhi-esp32-radio/myesp32/`

`main/boards/aitver/myesp32` 是指向本目录的兼容链接，供现有构建系统发现板型；实际资料统一存放在这里。

## 目录结构

- `aitver-c3-042-oled/`：现有 ESP32-C3 板，源码在板级目录，日志/图片/固件归档在同目录的 `work/`，整体随 Git 同步。
- `s3_supermini/`：ESP32-S3 SuperMini 板，已初始化目录；资料归档在同目录的 `work/`。
- `esp32_wroom_32u/`：ESP32-WROOM-32U 开发板，三张实拍图已归档在 `work/images/`；引脚与外设待确认。

## s3_supermini 当前状态

仅完成小写目录初始化，尚未确定 GPIO、Flash 容量、屏幕或音频硬件，也未注册到工程的板级构建列表。不要将其视为可编译固件。

## 待确认

- SuperMini 的具体型号、Flash 容量与 PSRAM 容量。
- 屏幕型号、分辨率与接口（ST7789 或其他驱动）。
- 音频模块、麦克风、功放及喇叭接口。
- I2C/I2S/SPI 引脚分配。
- 电源、按键与 LED 引脚。
- 所需固件功能与分区方案。

## 商品来源

- 名称：ESP32-S3 开发板 ESP32 SuperMini 开发板 ESP32开发板 WiFi 蓝牙
- 分享文案：复制 `JWcZ8D1006Uah`，打开手机阿里，或支付宝首页搜索查看
- 分享链接：https://qr.1688.com/s/bLNLxAkH
- 文案标记：CZ4860
