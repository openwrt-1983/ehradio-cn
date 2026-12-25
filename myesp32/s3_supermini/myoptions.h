#ifndef myoptions_h
#define myoptions_h

/*        ************************************************************************      */
/*        *        This file must be in the root folder of the sketch !!!        *      */
/*        ************************************************************************      */
/*        . . .  CHECK options.h for full options, examples, and overrides   . . .      */

// ESP32-S3 SuperMini (WROOM-1-N4R2: 4MB Flash + 2MB PSRAM)
// Display: SSD1306 128x64 OLED (I2C)
// Audio: MAX98357A I2S amp (BCLK=5 LRCK=4 DIN=6)
// Mic: INMP441 on I2S0 (WS=10 SCK=11 SD=3) — ehradio 不支持麦克风输入，仅功放输出
//
//                   |----------|
//               3V3 |          | G
//        OLED_SDA 8 |          | 18 OLED_SCL
//                 5 |          | 4 I2S_LRC
//                 6 |          | 5 I2S_BCLK
//                10 |          | 11 I2S_SCK (mic)
//                11 |          | 10 I2S_WS (mic)
//                 3 |          | 3 I2S_SD (mic)
//                18 |          | 8 OLED_SDA
//                   |----------|


/* --- Firmware File --- */
#define FIRMWARE "s3_supermini.bin"
#define FIRMWARE_NAME "s3_supermini"
#define ENABLE_UPDATER // enables online updates

/* --- SPI Bus Pins --- */
/* SuperMini 无屏 SPI 显示，I2C OLED 用 I2C_SDA/I2C_SCL */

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

/* --- No rotary encoder (SuperMini 无旋钮) --- */
/* ENC_CLK / ENC_DT / ENC_SW 全部留默认 255 */
#define ENC_STEPS            0

/* --- No touchscreen --- */
/* TS_MODEL 留默认 */

/* --- No IR remote --- */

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
