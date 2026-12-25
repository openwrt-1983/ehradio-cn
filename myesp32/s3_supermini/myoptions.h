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
//        OLED_SDA 8 |          | 18 OLED_SCL
//                 5 |          | 4 I2S_LRC
//                 6 |          | 5 I2S_BCLK
//         BTN_MODE 1 |          | 2 BTN_PREV
//         BTN_PLAY 7 |          | 9 BTN_NEXT
//        BAT_ADC 39 |          | 48 RGB_DIN
//                   |----------|


/* --- Firmware File --- */
#define FIRMWARE "s3_supermini.bin"
#define FIRMWARE_NAME "s3_supermini"
#define ENABLE_UPDATER // enables online updates

/* --- SPI Bus Pins --- */
/* Super Mini 无屏 SPI 显示，I2C OLED 用 I2C_SDA/I2C_SCL */

/* --- Display --- */
#define DSP_MODEL            DSP_SSD1306
#define I2C_SDA              8
#define I2C_SCL              18
#define DSP_WIDTH            128
#define DSP_HEIGHT           64
#define BIG_BOOT_LOGO        true
#define DSP_LOCALE           "zh_CN"   // 屏幕 + WebUI 均为简体中文

/* --- Audio Decoder (I2S output → MAX98357A amp) --- */
#define I2S_DOUT             6
#define I2S_BCLK             5
#define I2S_LRC              4

/* --- VS1053 disabled --- */
#define VS1053_CS            255

/* --- Buttons (OLED 模块 4 键) --- */
#define BTN_PLAY             7
#define BTN_PREV             2
#define BTN_NEXT             9
#define BTN_MODE             1

/* --- No rotary encoder (SuperMini 无旋钮) --- */
/* ENC_CLK / ENC_DT / ENC_SW 全部留默认 255 */
#define ENC_STEPS            0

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
