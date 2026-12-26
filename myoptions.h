#ifndef myoptions_h
#define myoptions_h

/*        ************************************************************************      */
/*        *        This file must be in the root folder of the sketch !!!        *      */
/*        ************************************************************************      */
/*        . . .  CHECK options.h for full options, examples, and overrides   . . .      */

// Super Mini ESP32-S3（4MB Flash + 2MB PSRAM，引脚 GP 命名 = GPIO 编号）
// Display: SSD1306 128x64 OLED（I2C，来自 0.96 寸 OLED 模块带 4 按键）
// Audio: MAX98357A I2S 功放（BCLK=GP5 LRCK=GP4 DIN=GP6）
// RGB: WS2812 板载灯（GP48 DIN）
// Battery: 板载锂电池充电（B+/B-），ADC 读取 GP39
// Buttons: OLED 模块 4 键 → BTN_PLAY/PREV/NEXT/MODE
//
//                   |----------|
//               3V3 |          | G
//        BTN_PLAY 4 |          | 5 BTN_PREV
//        BTN_NEXT 6 |          | 7 BTN_MODE
//        OLED_SCL 1 |          | 2 OLED_SDA
//        BAT_ADC 39 |          | 48 RGB_DIN
//                   |----------|
// OLED(I2C): SCL=GPIO1, SDA=GPIO2（用户已确认）
// 按键 4 个: GPIO4/5/6/7（GPIO3 留空；4/5/6 原为 I2S 功放，I2S 已挪到 10/11/12 让给按键）


/* --- Firmware File --- */
#define FIRMWARE "s3_supermini.bin"
#define FIRMWARE_NAME "s3_supermini"
#define ENABLE_UPDATER // enables online updates

/* --- SPI Bus Pins --- */
/* Super Mini 无屏 SPI 显示，I2C OLED 用 I2C_SDA/I2C_SCL */

/* --- Display --- */
#define DSP_MODEL            DSP_SSD1306
#define I2C_SDA              2
#define I2C_SCL              1
#define DSP_WIDTH            128
#define DSP_HEIGHT           64
#define BIG_BOOT_LOGO        true
#define DSP_LOCALE           "zh_CN"   // 屏幕 + WebUI 均为简体中文

/* --- Audio Decoder (I2S 从 4/5/6 挪到 10/11/12：4/5/6 让给 4 个按键) --- */
/* 注：原 MAX98357A 接在 4/5/6，如需声音需把功放线改接到 10/11/12 */
#define I2S_DOUT             10
#define I2S_BCLK             11
#define I2S_LRC              12

/* --- VS1053 disabled --- */
#define VS1053_CS            255

/* --- Buttons (4 个按键: GPIO4/5/6/7，GPIO3 留空) --- */
#define BTN_PLAY             4
#define BTN_PREV             5
#define BTN_NEXT             6
#define BTN_MODE             7

/* --- No rotary encoder (SuperMini 无旋钮) --- */

/* --- No touchscreen --- */
/* TS_MODEL 留默认 */

/* --- No IR remote --- */

/* --- RGB LED (板载 WS2812, GP48) --- */
#define RGB_LED_PIN          48

/* --- Battery (板载锂电池, ADC 读取 GP39, 需分压电路) --- */
#define BATTERY_PIN          39
#define BATTERY_DIVIDER_RATIO 2.0

/* --- User Defaults --- */
#define TIMEZONE_NAME        "Asia/Shanghai"
#define TIMEZONE_POSIX       "CST-8"
#define CLOCK_TWELVE         false
#define NUMBERED_PLAYLIST    true
#define SHOW_VU_METER        true
#define SMART_START          true
#define SNTP_1               "0.pool.ntp.org"
#define SNTP_2               "pool.ntp.org"

#endif // myoptions_h
