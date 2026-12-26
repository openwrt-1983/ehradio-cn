# ESP32-C3 0.42" OLED 官方资料

针对 Aitver / 01Space ESP32-C3 0.42 寸 OLED 开发板（本项目板型 `aitver-c3-042-oled`）的官方一手资料存档，供后续学习与硬件核对使用。

## 来源与本地文件

### 1. Zephyr 官方板级定义（权威软件定义）
- 在线目录：`https://github.com/zephyrproject-rtos/zephyr/tree/main/boards/01space/esp32c3_042_oled`
- 文档页：`https://docs.zephyrproject.org/4.0.0/boards/01space/esp32c3_042_oled/doc/index.html`
- 本地目录：`Zephyr官方板级/`（文件名把原路径的 `/` 换成了 `_`）
  - `doc_index.rst` — 官方文档正文
  - `doc_img_esp32c3_042_oled.webp` — 板子实物图
  - `doc_img_esp32c3_042_oled_pinout.webp` — 官方引脚图（最重要）
  - `esp32c3_042_oled.dts` — 设备树（含 SSD1306 OLED 节点全部参数）
  - `esp32c3_042_oled-pinctrl.dtsi` — 引脚复用（明确 I2C0_SDA_GPIO5 / I2C0_SCL_GPIO6）
  - `board.yml` / `esp32c3_042_oled.yaml` / `Kconfig.esp32c3_042_oled` — 板级元信息

### 2. 01Space 厂商官方仓库（硬件一手资料）
- 在线仓库：`https://github.com/01Space/ESP32-C3-0.42LCD`
- 本地目录：`01Space厂商/`（完整 git clone --depth 1，约 11MB）
  - `Schematic/ESP32-C3-0.42OED Schematic.pdf` — **官方原理图（最权威的接线依据）**
  - `HelloWorld/HelloWorld.ino` — 官方示例，第 45-46 行 `#define SDA_PIN 5` / `#define SCL_PIN 6`
  - `image/` — 厂商实物/引脚照片，`ESP32-C3-0.42LCD.jpg` 等
  - 其余目录为 U8g2 / OneBitDisplay / MicroPython 等官方例程

### 3. 交叉验证资料（非官方，可作补充阅读）
- Schematik 引脚与原理图解读：`https://www.schematik.io/parts/01space-esp32-c3-0-42-oled-board`
  - GPIO5 = I2C SDA，GPIO6 = I2C SCL，均 10k 上拉到 3V3；GPIO8 = SPI MISO + strapping；SPX3819 3.3V 稳压
- Velxio 板级文档（含 U8g2/MicroPython 用法、列偏移说明）：`https://velxio.dev/docs/it/boards/reference/abrobot-esp32c3-oled`
- MicroCS U8g2 指南：`https://github.com/amir1387aht/MicroCS/blob/main/docs/guides/ESP32_C3_OLED.md`
- Zephyr 板级中文解析（含设备树参数逐项解释）：`https://blog.csdn.net/gitblog_01093/article/details/163264516`

## 关键结论（使用时先看这里）

**板载 OLED 真实接线：SDA = GPIO5，SCL = GPIO6，I2C 地址 0x3C**
- 三份一手资料一致：Zephyr 设备树 `I2C0_SDA_GPIO5 / I2C0_SCL_GPIO6`、厂商示例 `#define SDA_PIN 5 / SCL_PIN 6`、官方原理图。
- 丝印上 GPIO8 标 SDA、GPIO9 标 SCL 是「默认复用功能标签」，实际这两个脚是 WS2812B RGB LED（GPIO8，低电平亮）和 BOOT 键（GPIO9）；丝印 GPIO5/6 标的是 MISO/MOSI，容易误导。

**屏幕参数（来自 Zephyr `esp32c3_042_oled.dts` 的 `ssd1306@3c` 节点）**
- 驱动 IC：SSD1306 兼容，72×40 分辨率，非标准尺寸，是 128 列控制器中间的 columns 28~99
- `segment-offset = 28`、`page-offset = 0`、`display-offset = 0`
- `multiplex-ratio = 0x27`（对应 40 行）、`prechargep = 0x22`、`ready-time-ms = 10`
- `segment-remap`、`com-invdir`、`use-internal-iref`

**其他板载资源**
- WS2812B RGB LED：GPIO2（Zephyr 驱动未启用）
- UART1：TX=GPIO21、RX=GPIO20（片内 USB-UART，C3 无原生 USB）
- SPI2：MISO=GPIO8、SCLK=GPIO10、MOSI=GPIO7
- 4-pin SH1.0 1.0mm I2C 插座：SCL=GPIO6、SDA=GPIO5、3.3V、GND（Qwiic 兼容）
- C3 可用 GPIO：0~10、20、21；11~17 内部 Flash，18/19 USB；GPIO2/8/9 为 strapping 脚

**踩坑记录（本项目）**
- 之前 `config.h` 把 OLED 猜成 GPIO2/3，同时把音频 I2S 的 BCLK/WS 分给了 GPIO5/6，与 OLED 撞车导致屏幕不亮。
- 已修正：OLED 固化 GPIO5/6，音频 BCLK/WS 挪到 GPIO10/GPIO3。
- ESP-IDF 的 `i2c_master_probe(bus, addr, timeout_ms)` 超时参数不能给 0：它同时用于 `xSemaphoreTake(cmd_semphr, ticks)`，给 0 会导致每次探测都假超时，务必给 >0（如 100ms）。

> 资料下载于 2026-12-23（AI 整理）
