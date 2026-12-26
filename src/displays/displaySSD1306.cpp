#include "../core/options.h"
#if DSP_MODEL==DSP_SSD1306
#include "dspcore.h"
#include "../core/config.h"
#include "../core/logging.h"

// 屏幕初始化标志：display.cpp 定义，这里 extern 引用
extern bool dspScreenReady;

#ifndef SCREEN_ADDRESS
  #define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32 or scan it https://create.arduino.cc/projecthub/abdularbi17/how-to-scan-i2c-address-in-arduino-eaadda
#endif

#ifndef I2CFREQ_HZ
  #define I2CFREQ_HZ 800000UL // set it to 0 for system default
#endif

#ifndef DEF_SPI_FREQ
  #define DEF_SPI_FREQ 8000000UL // set it to 0 for system default
#endif

// Shared post-begin tail for both interfaces. Public members and the global config only - nothing here touches a
// protected driver call, so one free function serves the I2C and SPI branches without straddling the #if.
static void dspMonoTail(DspCore& d) {
  #include "tools/oledcolorfix.h"
  d.cp437(true);
  d.flip();
  d.invert();
  d.setTextWrap(false);
}

// Auto-detect interface from pins: I2C if both I2C pins defined, else SPI
#if I2C_SDA!=255 && I2C_SCL!=255

  #include <Wire.h>

  TwoWire I2CSSD1306 = TwoWire(0);

  DspCore::DspCore(): Adafruit_SSD1306(DSP_WIDTH, DSP_HEIGHT, &I2CSSD1306, I2C_RST, I2CFREQ_HZ) { }

  void DspCore::initDisplay() {
    // 用 myoptions.h 配置的 I2C 引脚初始化，100kHz 稳定速率（避免长线在 800kHz 下失败）。
    // 必须在已 begin 的 I2CSSD1306 上扫描：全局 Wire 从未 begin()，其 txBuffer 为 NULL，
    // endTransmission() 恒返回 4，会导致永远扫不到设备。
    if (!I2CSSD1306.begin(I2C_SDA, I2C_SCL, 100000UL)) {
      ERRORLOG("I2C begin failed SDA=%d SCL=%d", I2C_SDA, I2C_SCL);
      return;
    }
    I2CSSD1306.setTimeOut(20000);           // 20ms，避免无设备时长等待
    uint8_t foundAddr = 0;
    const uint8_t preferred[] = { 0x3C, 0x3D, SCREEN_ADDRESS };
    for (uint8_t a : preferred) {
      if (a < 0x08 || a > 0x77) continue;
      I2CSSD1306.beginTransmission(a);
      if (I2CSSD1306.endTransmission() == 0) { foundAddr = a; break; }
    }
    if (foundAddr == 0) {
      ERRORLOG("I2C scan: no OLED found on SDA=%d SCL=%d (check wiring / power)", I2C_SDA, I2C_SCL);
      return;
    }
    BOOTLOG("I2C scan: found 0x%02X on SDA=%d SCL=%d", foundAddr, I2C_SDA, I2C_SCL);
    // periphBegin=false：不让 Adafruit 再调无参 begin() 覆盖已配置的引脚
    if (!begin(SSD1306_SWITCHCAPVCC, foundAddr, true, false)) {
      ERRORLOG("SSD1306/1315 init failed at 0x%02X", foundAddr);
      return;
    }
    dspScreenReady = true;
    BOOTLOG("SSD1306/1315 init OK at 0x%02X (SDA=%d SCL=%d)", foundAddr, I2C_SDA, I2C_SCL);
    ssd1306_command(SSD1306_CHARGEPUMP); ssd1306_command(0x14);
    ssd1306_command(SSD1306_SETCONTRAST); ssd1306_command(150); // 亮度 150/255（原 0xCF=207 偏高）
    ssd1306_command(SSD1306_DISPLAYON);
    dspMonoTail(*this);
  }

#else

  DspCore::DspCore(): Adafruit_SSD1306(DSP_WIDTH, DSP_HEIGHT, &SPI, TFT_DC, TFT_RST, TFT_CS, DEF_SPI_FREQ) { }

  void DspCore::initDisplay() {
    if (!begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
      ERRORLOG("SSD1306 allocation failed");
      for (;;);
    }
    dspMonoTail(*this);
  }

#endif

void DspCore::clearDsp(bool black) { fillScreen(TFT_BG); }
void DspCore::flip() {
  #if DSP_WIDTH==DSP_HEIGHT
    if(ROTATE_90) {
      setRotation(config.store.flipscreen?3:1);
    } else {
      setRotation(config.store.flipscreen?2:0);
    }
  #else
    setRotation(config.store.flipscreen?2:0);
  #endif
}
void DspCore::invert() { invertDisplay(config.displayIsInverted != DSP_INVERT_QUIRK); }
void DspCore::sleep(void) { ssd1306_command(SSD1306_DISPLAYOFF); }
void DspCore::wake(void) { ssd1306_command(SSD1306_DISPLAYON); }

#endif
