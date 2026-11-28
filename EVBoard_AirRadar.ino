// ============================================================================
//  Gerçek Zamanlı Hava Trafik Radarı  —  ESP32-S3-LCD-EV-Board uyarlaması
//
//  Orijinal proje : "Real-Time Air Traffic Radar using ESP32 + ADS-B Data"
//                   mircemk, CrowPanel 7.0" için (GPL3+)
//  Bu sürüm       : Espressif ESP32-S3-LCD-EV-Board (480x480, SUB2) ve
//                   ESP32-S3-LCD-EV-Board-2 (800x480, SUB3), kart v1.4 / v1.5
//
//  Harita         : OpenStreetMap karoları (c) OpenStreetMap contributors; bir kez
//                   indirilir ve cihazın FATFS bölümünde saklanır.
//  Veri kaynağı   : adsb.fi açık veri API'si (https://adsb.fi), yedek: adsb.lol
//                   Anahtar gerekmez; kişisel / ticari olmayan kullanım içindir,
//                   saniyede en fazla 1 istek. Kaynağın adı ekranda gösterilir.
//                   (Orijinal projedeki airplanes.live, 2026'da herkese açık
//                   erişimi kapattı ve her isteğe HTTP 403 dönüyor.)
//
//  Gerekli kütüphaneler (Library Manager): LovyanGFX, ArduinoJson
//
//  Arduino IDE > Tools ayarları:
//    Board            : ESP32S3 Dev Module
//    Flash Size       : 16MB (128Mb)
//    PSRAM            : OPI PSRAM            <-- ZORUNLU
//    Partition Scheme : 16M Flash (3MB APP/9.9MB FATFS)   <-- harita karoları bu
//                       FATFS bölümünde saklanır; başka şema seçilirse her
//                       açılışta yeniden indirilir
//    USB CDC On Boot  : Disabled  (kartın "UART" yazan USB portunu kullanın)
//
//  Kullanım (480x480 ekran):
//    * İlk açılışta WiFi kurulum ekranı gelir: ağı seçin, şifreyi ekran
//      klavyesiyle yazın. Ayar cihazda saklanır, yeni yazılım yükleyince silinmez.
//    * Radarda bir uçağa dokunun -> o uçağın ayrıntıları (tip, tescil, irtifa,
//      hız, güzergâh ...). Uçak radarda beyaz halkayla işaretli kalır (TRACK).
//    * Radarda boş bir yere dokunun -> uçak listesi (yakından uzağa; < > ile
//      sayfa değişir). Bir satıra dokunmak da ayrıntıyı açar.
//    * Listede MENU -> SETTINGS (konum, menzil, ekran yönü, birimler), WiFi
//      ayarı, dokunmatik testi.
//    * MENU > APRS MAP: harita ekranı (OpenStreetMap). Üst çubukta - / + yakınlık,
//      ortadaki ZOOM yazısına dokunmak harita parlaklığını değiştirir.
//      Çağrı işaretinizi MENU > SETTINGS > CALLSIGN ile girince cihaz APRS-IS'e
//      bağlanır (giriş kodu çağrı işaretinden hesaplanır; cihaz yalnızca dinler)
//      ve haritadaki alanda duyulan istasyonları gösterir. İstasyona dokunmak
//      ayrıntısını açar.
//    * APRS modunda MENU > SETTINGS > BEACON: kendi konumunuzu ağa bildirme.
//      Varsayılan KAPALIDIR. Açılınca LOCATION ayarındaki nokta (varsayılan
//      olarak 1-2 km belirsizlikle), simge, yorum ve isteğe bağlı durum yazısı
//      seçilen aralıkla gönderilir. Yalnızca kendi çağrı işaretinizle kullanın.
//    * MENU > SETTINGS hangi moddaysanız onun ayarlarını gösterir: radar modunda
//      menzil, birimler, etiketler; APRS modunda çağrı işareti, harita parlaklığı,
//      etiketler, istasyonların tutulma süresi.
//    * BOOT tuşu her ekrandan radara döndürür (radar <-> liste arasında da geçirir).
//      BOOT 1,5 sn basılı tutulursa dokunmatik test ekranı açılır.
//  800x480 ekranda dokunmatik arayüz yoktur; WiFi aşağıdaki sabitlerden okunur.
//
//  Teşhis: Seri monitöre (115200) 10 saniyede bir kare hızı (fps) yazılır.
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Preferences.h>
#include <FS.h>
#include <FFat.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <stdarg.h>

// Ekran sürücüsü yalnızca ESP32-S3'te var; yanlış kart seçiliyse açıkça söyle
#if defined(ARDUINO) && !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Yanlis kart secili: Tools > Board > esp32 > ESP32S3 Dev Module secin."
#endif

// ============================================================================
// [1] KULLANICI AYARLARI
// ============================================================================
// WiFi bilgisi artık ekrandan girilir ve cihazda saklanır; bu ikisini BOŞ
// bırakabilirsiniz. Doldurursanız yalnızca cihazda kayıtlı ayar yokken kullanılır.
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";

// Konum ve menzil artık ekrandan (MENU > SETTINGS) değiştirilir ve cihazda
// saklanır. Aşağıdakiler yalnızca cihazda kayıtlı ayar yokken kullanılan
// başlangıç değerleridir.
const double HOME_LAT  = 41.0082;
const double HOME_LON  = 28.9784;
const char*  HOME_NAME = "ISTANBUL";      // Sadece ASCII harf (yerleşik font)

const float  RADAR_RANGE_KM = 100.0f;     // Başlangıç menzili (en yakın basamak seçilir)
const float  SWEEP_PERIOD_S = 6.0f;       // Tarama çizgisinin bir tur süresi
const float  FETCH_INTERVAL_S = 10.0f;    // İki veri isteği arasındaki en kısa süre.
                                          // Gönüllü servisleri yormamak için düşürmeyin.
const char*  TZ_INFO = "<+03>-3";         // Saat dilimi: Türkiye (UTC+3)

// APRS-IS sunucusu (çağrı işareti ekrandan girilir: APRS modunda
// MENU > SETTINGS > CALLSIGN)
const char*    APRS_SERVER = "rotate.aprs2.net";
const uint16_t APRS_PORT   = 14580;

// Servislere gönderilen kimlik. Bazıları kimliksiz istekleri reddediyor;
// isterseniz parantezin içine kendi adınızı / e-postanızı ekleyin.
const char*  USER_AGENT = "EVBoard-AirRadar/1.1 (ESP32-S3 hobby radar display)";

// Kart otomatik algılanır. Algılama yanlış çalışırsa buradan elle seçin.
#define FORCE_BOARD_REV 0   // 0 = otomatik | 14 = v1.4 (N16R8) | 15 = v1.5 (N16R16V)
#define FORCE_SUBBOARD  0   // 0 = otomatik |  2 = SUB2 480x480 |  3 = SUB3 800x480

// ============================================================================
// [2] DONANIM: ESP32-S3-LCD-EV-Board
//     Pinler ve zamanlamalar Espressif'in resmi BSP'sinden (esp-bsp) alınmıştır.
// ============================================================================
#define PIN_LCD_VSYNC 3
#define PIN_LCD_HSYNC 46
#define PIN_LCD_DE    17
#define PIN_LCD_PCLK  9
#define PIN_BOOT_BTN  0

#define I2C_ADDR_TCA9554 0x20   // IO genişletici (LCD'nin SPI ayar hatları burada)
#define I2C_ADDR_FT5X06  0x38   // SUB2 (480x480) dokunmatik
#define I2C_ADDR_GT1151  0x14   // SUB3 (800x480) dokunmatik

#define EXP_LCD_CS  0x02        // TCA9554 IO1
#define EXP_LCD_SCK 0x04        // TCA9554 IO2
#define EXP_LCD_SDA 0x08        // TCA9554 IO3

int boardRev = 0;               // 14 veya 15
int subBoard = 0;               // 2 (480x480) veya 3 (800x480)

class LGFX_EVBoard : public lgfx::LGFX_Device {
  lgfx::Bus_RGB   _bus;
  lgfx::Panel_RGB _panel;

public:
  // lcd.init() çağrılmadan ÖNCE çağrılmalı
  void configure(int rev, int sub) {
    const bool wide = (sub == 3);
    {
      auto cfg = _panel.config();
      cfg.memory_width  = cfg.panel_width  = wide ? 800 : 480;
      cfg.memory_height = cfg.panel_height = 480;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      _panel.config(cfg);
    }
    {
      auto cfg = _bus.config();
      cfg.panel = &_panel;

      // RGB565: d0-d4 = Mavi, d5-d10 = Yeşil, d11-d15 = Kırmızı
      cfg.pin_d0  = 10;
      cfg.pin_d1  = 11;
      cfg.pin_d2  = 12;
      cfg.pin_d3  = 13;
      cfg.pin_d4  = 14;
      cfg.pin_d5  = 21;
      // v1.5'te (N16R16V modül) GPIO47/48 1.8V olduğundan I2C'ye verilmiş,
      // LCD'nin bu iki veri hattı GPIO8/18'e taşınmıştır.
      cfg.pin_d6  = (rev == 15) ? 8  : 47;
      cfg.pin_d7  = (rev == 15) ? 18 : 48;
      cfg.pin_d8  = 45;
      cfg.pin_d9  = 38;
      cfg.pin_d10 = 39;
      cfg.pin_d11 = 40;
      cfg.pin_d12 = 41;
      cfg.pin_d13 = 42;
      cfg.pin_d14 = 2;
      cfg.pin_d15 = 1;

      cfg.pin_henable = PIN_LCD_DE;
      cfg.pin_vsync   = PIN_LCD_VSYNC;
      cfg.pin_hsync   = PIN_LCD_HSYNC;
      cfg.pin_pclk    = PIN_LCD_PCLK;

      bool pclkNeg;
      if (wide) {                       // SUB3: ST7262, 800x480
        cfg.freq_write        = 18000000;
        cfg.hsync_pulse_width = 40;
        cfg.hsync_back_porch  = 40;
        cfg.hsync_front_porch = 48;
        cfg.vsync_pulse_width = 23;
        cfg.vsync_back_porch  = 32;
        cfg.vsync_front_porch = 13;
        pclkNeg = true;
      } else {                          // SUB2: GC9503, 480x480
        cfg.freq_write        = 16000000;
        cfg.hsync_pulse_width = 10;
        cfg.hsync_back_porch  = 10;
        cfg.hsync_front_porch = 20;
        cfg.vsync_pulse_width = 10;
        cfg.vsync_back_porch  = 10;
        cfg.vsync_front_porch = 10;
        pclkNeg = false;
      }
      // ESP-IDF varsayılanı ile aynı: HSYNC/VSYNC boşta yüksek, DE boşta düşük
      cfg.hsync_polarity  = 1;
      cfg.vsync_polarity  = 1;
      cfg.de_idle_high    = 0;
      // LovyanGFX'te piksel saat kenarını "pclk_idle_high" belirliyor
      // (ESP-IDF'teki pclk_active_neg karşılığı). İkisini de aynı veriyoruz.
      cfg.pclk_active_neg = pclkNeg;
      cfg.pclk_idle_high  = pclkNeg;

      _bus.config(cfg);
    }
    _panel.setBus(&_bus);
    setPanel(&_panel);
  }
};

LGFX_EVBoard lcd;
LGFX_Sprite  radarCanvas(&lcd);

// ---------- I2C yardımcıları ----------
static bool i2cProbe(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

static bool i2cStart(int sda, int scl) {
  Wire.end();
  Wire.begin(sda, scl, 400000);
  delay(20);
  return i2cProbe(I2C_ADDR_TCA9554);
}

// Kart sürümünü (I2C pinleri) ve takılı ekran kartını (dokunmatik adresi) bul
static void detectBoard() {
  delay(300);                                   // dokunmatik entegresi açılsın

  if (FORCE_BOARD_REV == 14)      { i2cStart(8, 18);  boardRev = 14; }
  else if (FORCE_BOARD_REV == 15) { i2cStart(47, 48); boardRev = 15; }
  else if (i2cStart(47, 48))      { boardRev = 15; }
  else if (i2cStart(8, 18))       { boardRev = 14; }
  else {
    // IO genişletici yanıt vermedi: PSRAM boyutundan tahmin et (R16 = v1.5)
    boardRev = (ESP.getPsramSize() > 8u * 1024u * 1024u) ? 15 : 14;
    if (boardRev == 15) i2cStart(47, 48); else i2cStart(8, 18);
    Serial.println("UYARI: IO genisletici (0x20) bulunamadi, kart surumu tahmin edildi.");
  }

  if (FORCE_SUBBOARD != 0) {
    subBoard = FORCE_SUBBOARD;
  } else {
    for (int i = 0; i < 5 && subBoard == 0; i++) {
      if (i2cProbe(I2C_ADDR_FT5X06))      subBoard = 2;
      else if (i2cProbe(I2C_ADDR_GT1151)) subBoard = 3;
      else delay(100);
    }
    if (subBoard == 0) {
      subBoard = 2;
      Serial.println("UYARI: Dokunmatik bulunamadi, 480x480 (SUB2) varsayildi.");
    }
  }

  Serial.printf("Kart: v1.%d | Ekran: %s | PSRAM: %u MB\n",
                boardRev - 10, subBoard == 3 ? "SUB3 800x480" : "SUB2 480x480",
                (unsigned)(ESP.getPsramSize() / (1024 * 1024)));
}

// ---------- TCA9554 üzerinden 3 telli SPI (yalnızca SUB2 / GC9503) ----------
// 480x480 panelin sürücüsü (GC9503) RGB sinyali almadan önce SPI ile
// ayarlanmak zorunda; SPI hatları ESP32'ye değil IO genişleticiye bağlı.
static uint8_t expOut = 0xFF;

static void expWriteReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(I2C_ADDR_TCA9554);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

static uint8_t expReadReg(uint8_t reg) {
  Wire.beginTransmission(I2C_ADDR_TCA9554);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom((int)I2C_ADDR_TCA9554, 1);
  return Wire.available() ? (uint8_t)Wire.read() : 0xFF;
}

// 9 bit: önce D/C biti (0 = komut, 1 = veri), sonra 8 bit, MSB önce, SPI mod 0
static void lcdSpiWrite9(bool isData, uint8_t value) {
  const uint16_t word = (isData ? 0x100 : 0x000) | value;

  expOut &= ~EXP_LCD_CS;
  expWriteReg(0x01, expOut);
  for (int bit = 8; bit >= 0; bit--) {
    expOut &= ~EXP_LCD_SCK;                               // saat düşük + veri
    if (word & (1 << bit)) expOut |= EXP_LCD_SDA;
    else                   expOut &= ~EXP_LCD_SDA;
    expWriteReg(0x01, expOut);
    expOut |= EXP_LCD_SCK;                                // yükselen kenar
    expWriteReg(0x01, expOut);
  }
  expOut &= ~(EXP_LCD_SCK | EXP_LCD_SDA);
  expWriteReg(0x01, expOut);
  expOut |= EXP_LCD_CS;
  expWriteReg(0x01, expOut);
}

static void lcdCmd(uint8_t cmd, const uint8_t* data, size_t len) {
  lcdSpiWrite9(false, cmd);
  for (size_t i = 0; i < len; i++) lcdSpiWrite9(true, data[i]);
}

// Espressif esp_lcd_gc9503 sürücüsündeki varsayılan başlatma dizisi
// Biçim: komut, veri uzunluğu, veriler...
static const uint8_t GC9503_INIT[] = {
  0xF0, 5, 0x55, 0xAA, 0x52, 0x08, 0x00,
  0xF6, 2, 0x5A, 0x87,
  0xC1, 1, 0x3F,
  0xC2, 1, 0x0E,
  0xC6, 1, 0xF8,
  0xC9, 1, 0x10,
  0xCD, 1, 0x25,
  0xF8, 1, 0x8A,
  0xAC, 1, 0x45,
  0xA0, 1, 0xDD,
  0xA7, 1, 0x47,
  0xFA, 4, 0x00, 0x00, 0x00, 0x04,
  0x86, 4, 0x99, 0xA3, 0xA3, 0x51,
  0xA3, 1, 0xEE,
  0xFD, 3, 0x3C, 0x3C, 0x00,
  0x71, 1, 0x48,
  0x72, 1, 0x48,
  0x73, 2, 0x00, 0x44,
  0x97, 1, 0xEE,
  0x83, 1, 0x93,
  0x9A, 1, 0x72,
  0x9B, 1, 0x5A,
  0x82, 2, 0x2C, 0x2C,
  0x6D, 32, 0x00, 0x1F, 0x19, 0x1A, 0x10, 0x0E, 0x0C, 0x0A, 0x02, 0x07, 0x1E,
            0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E,
            0x08, 0x01, 0x09, 0x0B, 0x0D, 0x0F, 0x1A, 0x19, 0x1F, 0x00,
  0x64, 16, 0x38, 0x05, 0x01, 0xDB, 0x03, 0x03, 0x38, 0x04, 0x01, 0xDC, 0x03,
            0x03, 0x7A, 0x7A, 0x7A, 0x7A,
  0x65, 16, 0x38, 0x03, 0x01, 0xDD, 0x03, 0x03, 0x38, 0x02, 0x01, 0xDE, 0x03,
            0x03, 0x7A, 0x7A, 0x7A, 0x7A,
  0x66, 16, 0x38, 0x01, 0x01, 0xDF, 0x03, 0x03, 0x38, 0x00, 0x01, 0xE0, 0x03,
            0x03, 0x7A, 0x7A, 0x7A, 0x7A,
  0x67, 16, 0x30, 0x01, 0x01, 0xE1, 0x03, 0x03, 0x30, 0x02, 0x01, 0xE2, 0x03,
            0x03, 0x7A, 0x7A, 0x7A, 0x7A,
  0x68, 13, 0x00, 0x08, 0x15, 0x08, 0x15, 0x7A, 0x7A, 0x08, 0x15, 0x08, 0x15,
            0x7A, 0x7A,
  0x60, 8, 0x38, 0x08, 0x7A, 0x7A, 0x38, 0x09, 0x7A, 0x7A,
  0x63, 8, 0x31, 0xE4, 0x7A, 0x7A, 0x31, 0xE5, 0x7A, 0x7A,
  0x69, 7, 0x04, 0x22, 0x14, 0x22, 0x14, 0x22, 0x08,
  0x6B, 1, 0x07,
  0x7A, 2, 0x08, 0x13,
  0x7B, 2, 0x08, 0x13,
};

// Gama tablosu: 0xD1..0xD6 komutlarının altısına da aynı 52 bayt gönderilir
static const uint8_t GC9503_GAMMA[52] = {
  0x00, 0x00, 0x00, 0x04, 0x00, 0x12, 0x00, 0x18, 0x00, 0x21, 0x00, 0x2A, 0x00,
  0x35, 0x00, 0x47, 0x00, 0x56, 0x00, 0x90, 0x00, 0xE5, 0x01, 0x68, 0x01, 0xD5,
  0x01, 0xD7, 0x02, 0x36, 0x02, 0xA6, 0x02, 0xEE, 0x03, 0x48, 0x03, 0xA0, 0x03,
  0xBA, 0x03, 0xC5, 0x03, 0xD0, 0x03, 0xE0, 0x03, 0xEA, 0x03, 0xFA, 0x03, 0xFF,
};

// Yaklaşık 2-3 saniye sürer (her SPI biti iki I2C yazması demek)
static void initGC9503() {
  // Yeni SUB2 kartlarında panel başlatılmadan önce VSYNC yüksek olmalı
  pinMode(PIN_LCD_VSYNC, OUTPUT);
  digitalWrite(PIN_LCD_VSYNC, HIGH);

  // Genişleticinin yalnızca IO1..IO3 pinlerini çıkış yap, diğerlerine dokunma
  expOut = expReadReg(0x01);
  expOut = (expOut | EXP_LCD_CS) & ~(EXP_LCD_SCK | EXP_LCD_SDA);
  expWriteReg(0x01, expOut);
  expWriteReg(0x03, expReadReg(0x03) & ~(EXP_LCD_CS | EXP_LCD_SCK | EXP_LCD_SDA));

  lcdCmd(0x01, nullptr, 0);                       // yazılımsal reset
  delay(120);

  const uint8_t madctl = 0x10;                    // RGB sırası
  const uint8_t colmod = 0x60;                    // BSP ile aynı (RGB666 modu)
  lcdCmd(0xB1, &madctl, 1);
  lcdCmd(0x3A, &colmod, 1);

  for (size_t i = 0; i < sizeof(GC9503_INIT);) {
    const uint8_t cmd = GC9503_INIT[i++];
    const uint8_t len = GC9503_INIT[i++];
    lcdCmd(cmd, &GC9503_INIT[i], len);
    i += len;
  }
  for (uint8_t cmd = 0xD1; cmd <= 0xD6; cmd++) {
    lcdCmd(cmd, GC9503_GAMMA, sizeof(GC9503_GAMMA));
  }

  lcdCmd(0x11, nullptr, 0);                       // uykudan çık
  delay(120);
  lcdCmd(0x29, nullptr, 0);                       // ekranı aç
  delay(20);
}

// ---------- Dokunmatik (FT5x06, yalnızca SUB2) ----------
static void touchWriteReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(I2C_ADDR_FT5X06);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

// Espressif'in FT5x06 sürücüsünün açılışta yazdığı eşik ve süre değerleri
static void touchInit() {
  touchWriteReg(0x80, 70);    // geçerli dokunma eşiği
  touchWriteReg(0x81, 60);    // tepe algılama eşiği
  touchWriteReg(0x82, 16);    // odak eşiği
  touchWriteReg(0x83, 60);    // yüzeyde su varken eşik
  touchWriteReg(0x84, 10);    // sıcaklık telafisi eşiği
  touchWriteReg(0x85, 20);    // fark eşiği
  touchWriteReg(0x87, 2);     // "izleme" durumuna geçiş süresi (sn)
  touchWriteReg(0x88, 12);    // etkin durumda tarama aralığı (ms)
  touchWriteReg(0x89, 40);    // izleme durumunda tarama aralığı (ms)
}

// Ekrana dokunuluyorsa true döner ve ilk parmağın piksel konumunu verir.
// 0x02 yazmacı dokunma sayısı, 0x03-0x06 ilk noktanın X ve Y değerleridir.
static bool touchRead(int& x, int& y) {
  Wire.beginTransmission(I2C_ADDR_FT5X06);
  Wire.write(0x02);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)I2C_ADDR_FT5X06, 5) != 5) return false;
  uint8_t b[5];
  for (int i = 0; i < 5; i++) b[i] = (uint8_t)Wire.read();
  const uint8_t n = b[0] & 0x0F;
  if (n < 1 || n > 5) return false;
  x = ((b[1] & 0x0F) << 8) | b[2];
  y = ((b[3] & 0x0F) << 8) | b[4];
  return x < 480 && y < 480;
}

// ============================================================================
// [3] VERİ MODELİ ve COĞRAFİ HESAPLAR
// ============================================================================
const int NO_VALUE = -99999;      // sayısal alan veride yok

struct AircraftPoint {
  // Radar ve liste için
  float distanceKm;
  float bearingDeg;
  int   altitudeFt;       // -1: bilinmiyor
  bool  onGround;
  float speedKt;
  float trackDeg;         // < 0: bilinmiyor
  char  flight[10];       // gösterilen ad: çağrı adı, yoksa tescil, o da yoksa ICAO kodu
  char  typeCode[6];      // B738, A21N ...

  // Ayrıntı sayfası için (veride yoksa boş ya da NO_VALUE)
  char  hex[7];           // ICAO 24 bit adresi; uçağı güncellemeler arasında tanımak için de kullanılır
  char  callsign[9];      // çağrı adı (THY3KC)
  char  reg[10];          // tescil (TC-LSZ)
  char  desc[36];         // tip açıklaması (AIRBUS A-321neo)
  char  owner[26];        // sahibi / işletmecisi (her uçakta gelmez)
  char  squawk[5];        // transponder kodu
  char  category[3];      // A1..A7, B1.. : uçak sınıfı
  char  emergency[10];    // "none" dışında bir şeyse acil durum bildirimi
  int   vertRateFpm;      // dikey hız, ft/dk (+ tırmanış)
  int   selAltFt;         // otopilota girilen hedef irtifa
  int   iasKt;            // gösterge hava hızı
  float mach;             // < 0: yok
  int   windDir, windKt;  // uçağın ölçtüğü rüzgâr
  int   oatC;             // dış hava sıcaklığı
  float lat, lon;
  float posAgeS;          // konum, veri alındığında kaç saniyelikti
  float seenS;            // son mesajdan bu yana geçen süre (sn); < 0: yok
  float rssi;             // sinyal gücü (dB); 0: yok
  int   year;             // üretim yılı; 0: yok
  bool  military;

  // Zamanlama (veri uygulanırken doldurulur)
  uint32_t dataMs;        // bu kayıttaki konumun geçerli olduğu an (millis)
  uint32_t lastRealMs;    // uçaktan en son gerçek veri alınan an
  bool     coasting;      // veride artık yok; konumu hız ve rotadan tahmin ediliyor
};

const int MAX_PLANES = 120;     // Kalabalık bölgede en yakın 120 uçak tutulur

// Dahili RAM dar (tuval, WiFi ve TLS orada); büyük diziler PSRAM'de durur ve
// setup'ta allocPlaneBuffers() ile ayrılır.
AircraftPoint* planes = nullptr;
int  planeCount = 0;
bool apiOk  = false;
bool wifiOk = false;
bool haveResult = false;          // ilk cevap (iyi ya da kötü) geldi mi?
const int ERR_JSON = -1000;
int  apiError = 0;                // son hata: HTTP kodu, < 0 bağlantı hatası, ERR_JSON
const char* sourceName = "";      // verinin geldiği servis (ekranda gösterilir)
volatile bool fetchInProgress = false;

// ---------- Çalışma ayarları: menüden değişir, cihazda saklanır ----------
double homeLat = HOME_LAT;                // radarın merkezi
double homeLon = HOME_LON;
char   homeName[17] = "";

// Menzil basamakları: mesafe birimi km iken birincisi, NM iken ikincisi geçerli
const int RANGE_STEPS = 7;
const int RANGE_KM[RANGE_STEPS] = {25, 50, 100, 150, 200, 300, 400};
const int RANGE_NM[RANGE_STEPS] = {15, 25, 50, 75, 100, 150, 200};
int     rangeIdx = 2;
uint8_t unitDist = 0;                     // 0: km,  1: deniz mili (NM)
uint8_t unitAlt  = 0;                     // 0: ft,  1: m
uint8_t unitSpd  = 0;                     // 0: kt,  1: km/h
float   rangeKm  = 100.0f;                // radar yarıçapı (km); updateRangeKm() hesaplar

static int  rangeInUnit()   { return unitDist ? RANGE_NM[rangeIdx] : RANGE_KM[rangeIdx]; }
static void updateRangeKm() { rangeKm = unitDist ? RANGE_NM[rangeIdx] * 1.852f : (float)RANGE_KM[rangeIdx]; }

// Dosyanın başındaki sabitlerden başlangıç değerlerini kurar
static void initDefaultSettings() {
  snprintf(homeName, sizeof(homeName), "%s", HOME_NAME);
  rangeIdx = 0;
  for (int i = 1; i < RANGE_STEPS; i++) {               // RADAR_RANGE_KM'ye en yakın basamak
    if (fabsf(RANGE_KM[i] - RADAR_RANGE_KM) < fabsf(RANGE_KM[rangeIdx] - RADAR_RANGE_KM)) rangeIdx = i;
  }
  updateRangeKm();
}

// Değerleri seçili birimle yazıya çevirir
static void fmtDistance(char* buf, size_t n, float km) {
  snprintf(buf, n, "%d%s", (int)(unitDist ? km / 1.852f : km), unitDist ? "nm" : "km");
}
static void fmtAltitude(char* buf, size_t n, int altitudeFt) {
  if (unitAlt) snprintf(buf, n, "%dm", (int)lroundf(altitudeFt * 0.3048f));
  else         snprintf(buf, n, "%dft", altitudeFt);
}
static void fmtSpeed(char* buf, size_t n, float kt) {
  if (unitSpd) snprintf(buf, n, "%dkmh", (int)lroundf(kt * 1.852f));
  else         snprintf(buf, n, "%dkt", (int)kt);
}

// ---------- Radar görünümü ayarları (menüden değişir) ----------
// Etiketler: tarama çizgisi geçtikten sonra uçağın ve yazısının ne kadar kaldığı
enum { LABELS_SHORT = 0, LABELS_LONG, LABELS_ALWAYS };
uint8_t labelMode    = LABELS_LONG;
bool    showTrails   = true;              // uçakların arkasında iz noktaları
bool    smoothMotion = true;              // güncellemeler arasında konumu hız ve rotadan tahmin et

// ---------- İzler: önceki güncellemelerde bildirilen konumlar ----------
// Merkeze göre km cinsinden saklanır (x: doğu, y: kuzey); böylece menzil ya da
// ekran yönü değişse de geçerli kalır.
const int TRAIL_POINTS = 8;
struct Trail {
  uint8_t n;
  float   x[TRAIL_POINTS];
  float   y[TRAIL_POINTS];
};
Trail* trails     = nullptr;              // planes[] ile aynı sırada (PSRAM)
Trail* trailsNext = nullptr;              // veri uygulanırken kullanılan geçici dizi

char     trackHex[7] = "";                // radarda vurgulanan (izlenen) uçağın ICAO kodu
int      trackIdx = -1;                   // onun planes[] içindeki yeri; yoksa -1

// Verilerden düşen uçak bu süre boyunca tahmini konumuyla gösterilmeye devam eder.
// Gönüllü ağların kapsaması her yerde kesintisiz değildir; uçak alıcıların
// görüş alanından çıkınca veriden de kaybolur.
const uint32_t COAST_MS = 90000;

static void findTrackedPlane() {
  trackIdx = -1;
  if (!trackHex[0]) return;
  for (int i = 0; i < planeCount; i++) {
    if (strcmp(planes[i].hex, trackHex) == 0) { trackIdx = i; break; }
  }
}

// ---------- APRS: istasyon tablosu ve paket çözücü ----------
// APRS-IS'ten gelen her satır "KAYNAK>HEDEF,YOL:bilgi" biçimindedir. Konum;
// düz yazı (4903.50N/07201.75W), sıkıştırılmış (base-91) ya da Mic-E (enlem
// hedef adresine gizlenmiş) biçiminde gelebilir. Nesne (;) ve öğe ()) paketleri
// başka bir şeyin konumunu bildirir; } ile başlayanlar başka ağdan aktarılmış
// paketi sarar.
struct AprsStation {
  char     name[10];        // çağrı işareti ya da nesne adı
  char     from[10];        // nesneyse onu bildiren istasyon
  float    lat, lon;
  char     symTable, symCode;
  int16_t  course;          // derece; -1: yok
  float    speedKmh;        // < 0: yok
  int      altM;            // NO_VALUE: yok
  char     comment[48];
  char     status[48];
  uint32_t heardMs;         // en son duyulduğu an (millis)
  uint16_t packets;
  bool     isObject;
  bool     hasWx;           // hava istasyonu ölçümleri
  float    tempC, windKmh, gustKmh, pressureHpa, rainMm;
  int16_t  humidity, windDir;
  float    mx, my;          // haritadaki yeri: Web Mercator, 0..1
};

const int MAX_STATIONS = 200;
AprsStation* stations = nullptr;          // PSRAM'de; allocPlaneBuffers() ayırır
int stationCount = 0;

// Çözücünün son satırdan çıkardıkları
struct AprsParsed {
  char  name[10], from[10];
  bool  hasPos, isObject, killed, isStatus, hasWx;
  float lat, lon;
  char  symTable, symCode;
  int   course;
  float speedKmh;
  int   altM;
  char  text[48];           // yorum ya da durum yazısı
  float tempC, windKmh, gustKmh, pressureHpa, rainMm;
  int   humidity, windDir;
};
AprsParsed aprsP;

// APRS-IS giriş kodu: çağrı işaretinden (SSID hariç) hesaplanan, herkesçe bilinen
// bir sağlama toplamı. Bu kodla girilince sunucu bağlantıyı "verified" sayar.
// Cihaz yine de yalnızca dinler; ağa hiçbir paket göndermez.
static int aprsPasscode(const char* call) {
  uint16_t hash = 0x73e2;
  for (int i = 0; call[i] != '\0' && call[i] != '-'; i++) {
    const uint16_t c = (uint16_t)toupper((unsigned char)call[i]);
    hash ^= (i % 2 == 0) ? (uint16_t)(c << 8) : c;
  }
  return hash & 0x7fff;
}

// ---- Gönderilen paketler ----
// Hedef alanı yazılımı tanıtır; APZ ile başlayanlar deneysel yazılımlara ayrılmıştır.
#define APRS_TOCALL "APZEVB"

// Yazıyı pakete konabilecek hale getirir: yalnızca yazdırılabilir ASCII; | ve ~
// APRS'te özel anlam taşıdığı için atılır.
static void aprsCleanText(char* dst, size_t dstSize, const char* src) {
  size_t n = 0;
  for (; *src && n + 1 < dstSize; src++) {
    const unsigned char c = (unsigned char)*src;
    if (c >= 32 && c < 127 && c != '|' && c != '~') dst[n++] = (char)c;
  }
  while (n > 0 && dst[n - 1] == ' ') n--;
  dst[n] = '\0';
}

// Enlemi "DDMM.mmN", boylamı "DDDMM.mmE" biçiminde yazar. ambiguity: gizlenecek
// basamak sayısı (0: tam, 1: 0,1 dakika, 2: 1 dakika = yaklaşık 1-2 km). Gizlenen
// basamakların yerine boşluk konur ve değer yuvarlanmaz, aşağı kesilir; böylece
// gerçek konum bildirilen kutunun içinde kalır.
static void aprsFormatCoord(char* out, size_t outSize, double value, bool isLat, int ambiguity) {
  const char hemi = isLat ? (value < 0 ? 'S' : 'N') : (value < 0 ? 'W' : 'E');
  const double a = fabs(value);
  long t = (long)(ambiguity > 0 ? floor(a * 6000.0) : floor(a * 6000.0 + 0.5));   // yüzde bir dakika
  const long maxT = (isLat ? 90L : 180L) * 6000L;
  if (t > maxT) t = maxT;
  char digits[20];
  if (isLat) snprintf(digits, sizeof(digits), "%02d%02d.%02d", (int)(t / 6000), (int)((t % 6000) / 100), (int)(t % 100));
  else       snprintf(digits, sizeof(digits), "%03d%02d.%02d", (int)(t / 6000), (int)((t % 6000) / 100), (int)(t % 100));
  const size_t n = strlen(digits);
  for (int k = 0; k < ambiguity && k < 2; k++) digits[n - 1 - k] = ' ';
  snprintf(out, outSize, "%s%c", digits, hemi);
}

// Sabit istasyon konum paketi, ör. "TA1ABC>APZEVB,TCPIP*:!4101.  N/02858.  E-yorum"
static void aprsBuildPosition(char* out, size_t outSize, const char* call, double lat, double lon, char symTable, char symCode, const char* comment, int ambiguity) {
  char la[24], lo[24], text[44];
  aprsFormatCoord(la, sizeof(la), lat, true, ambiguity);
  aprsFormatCoord(lo, sizeof(lo), lon, false, ambiguity);
  aprsCleanText(text, sizeof(text), comment);
  snprintf(out, outSize, "%.9s>" APRS_TOCALL ",TCPIP*:!%s%c%s%c%s\r\n", call, la, symTable, lo, symCode, text);
}

// Durum yazısı paketi, ör. "TA1ABC>APZEVB,TCPIP*:>QRV 145.500"
static void aprsBuildStatus(char* out, size_t outSize, const char* call, const char* status) {
  char text[64];
  aprsCleanText(text, sizeof(text), status);
  snprintf(out, outSize, "%.9s>" APRS_TOCALL ",TCPIP*:>%s\r\n", call, text);
}

static bool aprsDigits(const char* s, int n) {
  for (int i = 0; i < n; i++) {
    if (s[i] < '0' || s[i] > '9') return false;
  }
  return true;
}

static int aprsInt(const char* s, int n) {
  int v = 0;
  for (int i = 0; i < n; i++) v = v * 10 + (s[i] - '0');
  return v;
}

// Yazıyı kırpar, yazdırılamayan karakterleri atar ve aprsP.text'e koyar
static void aprsSetText(const char* s) {
  while (*s == ' ') s++;
  size_t n = 0;
  for (; *s && *s != '\r' && *s != '\n' && n + 1 < sizeof(aprsP.text); s++) {
    const unsigned char c = (unsigned char)*s;
    if (c >= 32 && c < 127) aprsP.text[n++] = (char)c;
  }
  while (n > 0 && aprsP.text[n - 1] == ' ') n--;
  aprsP.text[n] = '\0';
}

// Hava durumu alanları: gGGG tTTT rRRR pPPP PPPP hHH bBBBBB (ve cCCC sSSS)
// Değerler İngiliz birimleriyle gelir; metrik birimlere çevrilir.
static const char* aprsParseWeather(const char* s) {
  for (;;) {
    const char k = *s;
    int len = 3;
    if (k == 'h') len = 2;
    else if (k == 'b') len = 5;
    else if (k != 'c' && k != 's' && k != 'g' && k != 't' && k != 'r' && k != 'p' && k != 'P') break;
    // Değer rakam olabilir, bilinmiyorsa nokta ya da boşlukla doldurulur; sıcaklık eksi olabilir
    bool known = true, valid = true;
    for (int i = 1; i <= len; i++) {
      const char c = s[i];
      if (c == '.' || c == ' ') known = false;
      else if (!((c >= '0' && c <= '9') || (c == '-' && i == 1 && k == 't'))) { valid = false; break; }
    }
    if (!valid) break;
    if (known) {
      const int v = (s[1] == '-') ? -aprsInt(s + 2, len - 1) : aprsInt(s + 1, len);
      aprsP.hasWx = true;
      if (k == 'c')      aprsP.windDir = v;
      else if (k == 's') aprsP.windKmh = v * 1.609344f;
      else if (k == 'g') aprsP.gustKmh = v * 1.609344f;
      else if (k == 't') aprsP.tempC = (v - 32) / 1.8f;
      else if (k == 'r') aprsP.rainMm = v * 0.254f;
      else if (k == 'h') aprsP.humidity = (v == 0) ? 100 : v;
      else if (k == 'b') aprsP.pressureHpa = v / 10.0f;
    }
    s += len + 1;
  }
  return s;
}

// Konumdan sonraki bölüm: yön/hız, irtifa (/A=), hava durumu ve yorum
static void aprsParseExtension(const char* s) {
  int a = -1, b = -1;                                   // "CCC/SSS": yön / hız
  bool pair = false;
  if (strlen(s) >= 7 && s[3] == '/') {
    pair = true;
    for (int i = 0; i < 7; i++) {                       // bilinmeyen değer nokta ya da boşlukla gelir
      if (i != 3 && !((s[i] >= '0' && s[i] <= '9') || s[i] == '.' || s[i] == ' ')) pair = false;
    }
    if (pair) {
      if (aprsDigits(s, 3))     a = aprsInt(s, 3);
      if (aprsDigits(s + 4, 3)) b = aprsInt(s + 4, 3);
      s += 7;
    }
  }
  if (!pair && (strncmp(s, "PHG", 3) == 0 || strncmp(s, "RNG", 3) == 0) && strlen(s) >= 7) {
    s += 7;                                             // anten gücü / menzil bilgisi: gösterilmiyor
  }
  if (aprsP.symCode == '_') s = aprsParseWeather(s);
  if (aprsP.hasWx) {                                    // hava istasyonu: rüzgâr yönü / hızı (mil/saat)
    if (a >= 0) aprsP.windDir = a;
    if (b >= 0) aprsP.windKmh = b * 1.609344f;
  } else if (a >= 0 && b >= 0) {                        // hareketli istasyon: yön / hız (knot)
    aprsP.course = a % 360;
    aprsP.speedKmh = b * 1.852f;
  }

  // İrtifa yorumun herhangi bir yerinde "/A=001234" (fit) olarak geçebilir
  char tmp[96];
  snprintf(tmp, sizeof(tmp), "%.95s", s);
  char* alt = strstr(tmp, "/A=");
  if (alt && (aprsDigits(alt + 3, 6) || (alt[3] == '-' && aprsDigits(alt + 4, 5)))) {
    const int feet = (alt[3] == '-') ? -aprsInt(alt + 4, 5) : aprsInt(alt + 3, 6);
    aprsP.altM = (int)lroundf(feet * 0.3048f);
    memmove(alt, alt + 9, strlen(alt + 9) + 1);
  }
  aprsSetText(tmp);
}

// Simge tablosu karakteri geçerli mi: / birincil, \\ ikincil, harf ya da rakam bindirme
static bool aprsValidTable(char c) {
  return c == '/' || c == '\\' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'j') || (c >= '0' && c <= '9');
}

// Düz ya da sıkıştırılmış konum. Başarılıysa true.
static bool aprsParsePosition(const char* p) {
  const size_t len = strlen(p);

  // Düz: DDMM.mmN + tablo + DDDMM.mmE + simge
  if (len >= 19 && p[4] == '.' && p[14] == '.' && (p[7] == 'N' || p[7] == 'S') && (p[17] == 'E' || p[17] == 'W')) {
    char b[20];
    memcpy(b, p, 19);
    b[19] = '\0';
    // Konum belirsizliği: sondaki basamaklar boşlukla gelir; aralığın ortası alınır
    bool first = true;
    for (int i = 2; i < 7; i++) {
      if (b[i] == ' ') { b[i] = first ? (i == 2 ? '3' : '5') : '0'; first = false; }
    }
    first = true;
    for (int i = 12; i < 17; i++) {
      if (b[i] == ' ') { b[i] = first ? (i == 12 ? '3' : '5') : '0'; first = false; }
    }
    if (!aprsDigits(b, 4) || !aprsDigits(b + 5, 2) || !aprsDigits(b + 9, 5) || !aprsDigits(b + 15, 2)) return false;
    if (!aprsValidTable(b[8])) return false;
    const float lat = aprsInt(b, 2) + (aprsInt(b + 2, 2) + aprsInt(b + 5, 2) / 100.0f) / 60.0f;
    const float lon = aprsInt(b + 9, 3) + (aprsInt(b + 12, 2) + aprsInt(b + 15, 2) / 100.0f) / 60.0f;
    if (lat > 90.0f || lon > 180.0f) return false;
    aprsP.lat = (b[7] == 'S') ? -lat : lat;
    aprsP.lon = (b[17] == 'W') ? -lon : lon;
    aprsP.symTable = b[8];
    aprsP.symCode  = b[18];
    aprsP.hasPos = true;
    aprsParseExtension(p + 19);
    return true;
  }

  // Sıkıştırılmış: tablo + 4 enlem + 4 boylam + simge + 2 (yön/hız ya da irtifa) + tür
  // (Sıkıştırılmış biçimde rakam bindirmeler a-j harfleriyle gönderilir; rakamla başlamaz.)
  if (len < 13 || !aprsValidTable(p[0]) || (p[0] >= '0' && p[0] <= '9')) return false;
  for (int i = 1; i <= 8; i++) {
    if (p[i] < '!' || p[i] > '{') return false;
  }
  if (p[9] < '!' || p[9] > '~') return false;
  const double latVal = ((p[1] - 33) * 91.0 + (p[2] - 33)) * 8281.0 + (p[3] - 33) * 91.0 + (p[4] - 33);
  const double lonVal = ((p[5] - 33) * 91.0 + (p[6] - 33)) * 8281.0 + (p[7] - 33) * 91.0 + (p[8] - 33);
  const double lat = 90.0 - latVal / 380926.0, lon = -180.0 + lonVal / 190463.0;
  if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0) return false;
  aprsP.lat = (float)lat;
  aprsP.lon = (float)lon;
  aprsP.symTable = p[0];
  aprsP.symCode  = p[9];
  aprsP.hasPos = true;
  if (p[10] != ' ') {
    const int c = p[10] - 33, sp = p[11] - 33, t = p[12] - 33;
    if (((t >> 3) & 3) == 2) {                          // GGA kaynaklı: iki bayt irtifadır (fit)
      aprsP.altM = (int)lround(pow(1.002, (double)(c * 91 + sp)) * 0.3048);
    } else if (c >= 0 && c <= 89) {
      aprsP.course = (c * 4) % 360;
      aprsP.speedKmh = (float)((pow(1.08, (double)sp) - 1.0) * 1.852);
    }
  }
  aprsParseExtension(p + 13);
  return true;
}

// Mic-E: enlem hedef adresinde (6 karakter), boylam / hız / yön bilgi alanında
static bool aprsParseMicE(const char* dest, const char* info) {
  if (strlen(dest) < 6 || strlen(info) < 9) return false;
  int digit[6];
  for (int i = 0; i < 6; i++) {
    const char c = dest[i];
    if (c >= '0' && c <= '9')      digit[i] = c - '0';
    else if (c >= 'A' && c <= 'J') digit[i] = c - 'A';
    else if (c >= 'P' && c <= 'Y') digit[i] = c - 'P';
    else if (c == 'K' || c == 'L' || c == 'Z') digit[i] = 0;        // belirsizlik: 0 say
    else return false;
  }
  const bool north = dest[3] >= 'P';
  const bool lonOffset = dest[4] >= 'P';
  const bool west = dest[5] >= 'P';
  float lat = digit[0] * 10 + digit[1] + (digit[2] * 10 + digit[3] + (digit[4] * 10 + digit[5]) / 100.0f) / 60.0f;

  for (int i = 1; i <= 6; i++) {
    if ((unsigned char)info[i] < 28) return false;
  }
  int d = (unsigned char)info[1] - 28;
  if (lonOffset) d += 100;
  if (d >= 180 && d <= 189)      d -= 80;
  else if (d >= 190 && d <= 199) d -= 190;
  int m = (unsigned char)info[2] - 28;
  if (m >= 60) m -= 60;
  const int h = (unsigned char)info[3] - 28;
  float lon = d + (m + h / 100.0f) / 60.0f;
  if (lat > 90.0f || lon > 180.0f || h > 99) return false;

  const int sp = (unsigned char)info[4] - 28, dc = (unsigned char)info[5] - 28, se = (unsigned char)info[6] - 28;
  int speedKt = sp * 10 + dc / 10;
  if (speedKt >= 800) speedKt -= 800;
  int course = (dc % 10) * 100 + se;
  if (course >= 400) course -= 400;

  aprsP.lat = north ? lat : -lat;
  aprsP.lon = west ? -lon : lon;
  aprsP.speedKmh = speedKt * 1.852f;
  aprsP.course = course % 360;
  aprsP.symCode  = info[7];
  aprsP.symTable = info[8];
  aprsP.hasPos = true;

  // Kalan bölüm: telsiz türü baytı, isteğe bağlı irtifa ("xxx}", base-91, -10000 m) ve yorum
  const char* s = info + 9;
  if (*s == '>' || *s == ']' || *s == '`' || *s == '\'') s++;
  if (strlen(s) >= 4 && s[3] == '}' && s[0] >= '!' && s[1] >= '!' && s[2] >= '!') {
    aprsP.altM = ((s[0] - 33) * 91 + (s[1] - 33)) * 91 + (s[2] - 33) - 10000;
    s += 4;
  }
  aprsSetText(s);
  return true;
}

// Bir APRS-IS satırını çözer. Konum ya da durum yazısı çıktıysa true döner ve
// sonuç aprsP içindedir.
static bool aprsParseLine(const char* line) {
  memset(&aprsP, 0, sizeof(aprsP));
  aprsP.course = -1;
  aprsP.speedKmh = -1;
  aprsP.altM = NO_VALUE;
  aprsP.windDir = -1;
  aprsP.humidity = -1;
  aprsP.tempC = aprsP.windKmh = aprsP.gustKmh = aprsP.pressureHpa = aprsP.rainMm = -999.0f;

  char src[10], dest[10];
  const char* payload = nullptr;
  for (int depth = 0; depth < 3; depth++) {
    const char* gt = strchr(line, '>');
    const char* colon = strchr(line, ':');
    if (!gt || !colon || gt > colon || gt == line || gt - line > 9) return false;
    snprintf(src, sizeof(src), "%.*s", (int)(gt - line), line);
    size_t dn = 0;
    for (const char* c = gt + 1; c < colon && *c != ',' && dn < sizeof(dest) - 1; c++) dest[dn++] = *c;
    dest[dn] = '\0';
    payload = colon + 1;
    if (payload[0] != '}') break;
    line = payload + 1;                                 // başka ağdan aktarılmış: içteki paketi çöz
    payload = nullptr;
  }
  if (!payload) return false;
  snprintf(aprsP.name, sizeof(aprsP.name), "%s", src);

  const char type = payload[0];
  const size_t plen = strlen(payload);
  if (type == '!' || type == '=') return aprsParsePosition(payload + 1);
  if ((type == '/' || type == '@') && plen > 8) return aprsParsePosition(payload + 8);
  if (type == '`' || type == '\'') return aprsParseMicE(dest, payload);

  if (type == ';' && plen > 18 && (payload[10] == '*' || payload[10] == '_')) {   // nesne: 9 karakter ad, * canlı / _ silindi, zaman
    snprintf(aprsP.from, sizeof(aprsP.from), "%s", src);
    size_t n = 9;
    while (n > 0 && payload[n] == ' ') n--;
    snprintf(aprsP.name, sizeof(aprsP.name), "%.*s", (int)n, payload + 1);
    aprsP.isObject = true;
    aprsP.killed = (payload[10] == '_');
    return aprsP.name[0] && aprsParsePosition(payload + 18);
  }
  if (type == ')') {                                    // öğe: 3-9 karakter ad, ! canlı / _ silindi
    size_t n = 1;
    while (n < plen && n <= 9 && payload[n] != '!' && payload[n] != '_') n++;
    if (n < 4 || n >= plen || (payload[n] != '!' && payload[n] != '_')) return false;
    snprintf(aprsP.from, sizeof(aprsP.from), "%s", src);
    snprintf(aprsP.name, sizeof(aprsP.name), "%.*s", (int)(n - 1), payload + 1);
    aprsP.isObject = true;
    aprsP.killed = (payload[n] == '_');
    return aprsParsePosition(payload + n + 1);
  }
  if (type == '>') {                                    // durum yazısı (başında zaman olabilir)
    const char* s = payload + 1;
    if (plen > 8 && aprsDigits(s, 6) && s[6] == 'z') s += 7;
    aprsSetText(s);
    aprsP.isStatus = true;
    return aprsP.text[0] != '\0';
  }
  return false;
}

static int aprsFindStation(const char* name) {
  for (int i = 0; i < stationCount; i++) {
    if (strcmp(stations[i].name, name) == 0) return i;
  }
  return -1;
}

// Son çözülen paketi (aprsP) istasyon tablosuna işler. Tablo değiştiyse true.
static bool aprsUpdateStations(uint32_t nowMs) {
  const AprsParsed& p = aprsP;
  int i = aprsFindStation(p.name);

  if (p.isStatus) {                                     // durum yazısı: yalnızca bilinen istasyona eklenir
    if (i < 0) return false;
    snprintf(stations[i].status, sizeof(stations[i].status), "%.47s", p.text);
    stations[i].heardMs = nowMs;
    stations[i].packets++;
    return true;
  }
  if (!p.hasPos) return false;
  if (p.lat == 0.0f && p.lon == 0.0f) return false;     // GPS'i kilitlenmemiş izleyiciler 0,0 yollar
  if (p.killed) {                                       // nesne silindi
    if (i < 0) return false;
    stations[i] = stations[--stationCount];
    return true;
  }
  if (i < 0) {
    if (stationCount < MAX_STATIONS) {
      i = stationCount++;
    } else {                                            // tablo dolu: en uzun süredir duyulmayanın yerine
      i = 0;
      for (int k = 1; k < stationCount; k++) {
        if ((uint32_t)(nowMs - stations[k].heardMs) > (uint32_t)(nowMs - stations[i].heardMs)) i = k;
      }
    }
    memset(&stations[i], 0, sizeof(AprsStation));
    snprintf(stations[i].name, sizeof(stations[i].name), "%.9s", p.name);
    stations[i].tempC = stations[i].windKmh = stations[i].gustKmh = stations[i].pressureHpa = stations[i].rainMm = -999.0f;
    stations[i].humidity = stations[i].windDir = -1;
  }
  AprsStation& st = stations[i];
  snprintf(st.from, sizeof(st.from), "%.9s", p.from);
  st.lat = p.lat;
  st.lon = p.lon;
  // Harita için Web Mercator karşılığı (0..1); her çizimde yeniden hesaplanmasın
  const double sn = sin((double)p.lat * M_PI / 180.0);
  st.mx = (float)(((double)p.lon + 180.0) / 360.0);
  st.my = (float)(0.5 - log((1.0 + sn) / (1.0 - sn)) / (4.0 * M_PI));
  st.symTable = p.symTable;
  st.symCode  = p.symCode;
  st.course   = (int16_t)p.course;
  st.speedKmh = p.speedKmh;
  st.altM     = p.altM;
  st.isObject = p.isObject;
  snprintf(st.comment, sizeof(st.comment), "%.47s", p.text);
  if (p.hasWx) {                                        // gelmeyen ölçüm eskisini silmez
    st.hasWx = true;
    if (p.tempC > -900)       st.tempC = p.tempC;
    if (p.windKmh > -900)     st.windKmh = p.windKmh;
    if (p.gustKmh > -900)     st.gustKmh = p.gustKmh;
    if (p.pressureHpa > -900) st.pressureHpa = p.pressureHpa;
    if (p.rainMm > -900)      st.rainMm = p.rainMm;
    if (p.humidity >= 0)      st.humidity = (int16_t)p.humidity;
    if (p.windDir >= 0)       st.windDir = (int16_t)p.windDir;
  }
  st.heardMs = nowMs;
  st.packets++;
  return true;
}

// Uzun süredir duyulmayan istasyonları tablodan atar. Atılan olduysa true.
static bool aprsExpireStations(uint32_t nowMs, uint32_t maxAgeMs) {
  bool removed = false;
  for (int i = stationCount - 1; i >= 0; i--) {
    if ((uint32_t)(nowMs - stations[i].heardMs) > maxAgeMs) {
      stations[i] = stations[--stationCount];
      removed = true;
    }
  }
  return removed;
}

static double deg2radD(double deg) { return deg * M_PI / 180.0; }
static double rad2degD(double rad) { return rad * 180.0 / M_PI; }

// İki nokta arası büyük daire mesafesi (haversine)
static float distanceKm(double lat1, double lon1, double lat2, double lon2) {
  const double Rearth = 6371.0;
  const double dLat = deg2radD(lat2 - lat1);
  const double dLon = deg2radD(lon2 - lon1);
  const double a = sin(dLat / 2) * sin(dLat / 2) +
                   cos(deg2radD(lat1)) * cos(deg2radD(lat2)) *
                   sin(dLon / 2) * sin(dLon / 2);
  return (float)(Rearth * 2 * atan2(sqrt(a), sqrt(1 - a)));
}

// Merkezden uçağa kerteriz: 0 = kuzey, saat yönünde artar
static float bearingDeg(double lat1, double lon1, double lat2, double lon2) {
  const double y = sin(deg2radD(lon2 - lon1)) * cos(deg2radD(lat2));
  const double x = cos(deg2radD(lat1)) * sin(deg2radD(lat2)) -
                   sin(deg2radD(lat1)) * cos(deg2radD(lat2)) * cos(deg2radD(lon2 - lon1));
  double brng = rad2degD(atan2(y, x));
  if (brng < 0) brng += 360.0;
  return (float)brng;
}

// İrtifa renk kodu: mavi = yüksek, yeşil = orta, sarı = alçak, kırmızı = bilinmiyor
static void altitudeRGB(int altitudeFt, uint8_t& r, uint8_t& g, uint8_t& b) {
  if (altitudeFt >= 30000)      { r = 0;   g = 180; b = 255; }
  else if (altitudeFt >= 10000) { r = 0;   g = 255; b = 35;  }
  else if (altitudeFt >= 0)     { r = 255; g = 220; b = 0;   }
  else                          { r = 255; g = 40;  b = 40;  }
}

// ============================================================================
// [4] AĞ: uçak verisini çekme (arka plan görevi, çekirdek 0)
// ============================================================================
// Veri kaynakları sırayla denenir ve çalışan kaynakta kalınır. Hepsi aynı
// (readsb / ADSBexchange v2) biçiminde cevap verir.
// urlFormat sırası: enlem, boylam, yarıçap (deniz mili, en çok 250)
struct DataSource {
  const char* name;
  const char* urlFormat;
};
static const DataSource SOURCES[] = {
  {"ADSB.FI",  "https://opendata.adsb.fi/api/v3/lat/%.4f/lon/%.4f/dist/%d"},
  {"ADSB.LOL", "https://api.adsb.lol/v2/lat/%.4f/lon/%.4f/dist/%d"},
};
static const int NUM_SOURCES = sizeof(SOURCES) / sizeof(SOURCES[0]);

// Her ağın alıcıları başka yerlerde olduğu için her turda ikisi de sorulur ve
// sonuçlar birleştirilir. Hangi ağların veri verdiği bit maskesiyle tutulur.
static const char* const SOURCE_MASK_NAME[4] = {"", "ADSB.FI", "ADSB.LOL", "ADSB.FI+LOL"};
static uint32_t sourceRetryMs[NUM_SOURCES] = {0};     // hata veren ağın yeniden deneneceği an
const uint32_t SOURCE_BACKOFF_MS = 5UL * 60UL * 1000UL;

const float FAIL_RETRY_S = 30.0f;         // hata sonrası yeniden deneme aralığı

// İki ara dizi PSRAM'de durur (setup'ta ayrılır); yalnızca veri geldiğinde
// kullanılırlar. Her karede okunan planes[] ise dahili RAM'dedir.
static AircraftPoint* fetchBuf      = nullptr;
static AircraftPoint* pendingPlanes = nullptr;
const size_t TILE_BUF_SIZE = 256 * 1024;
static uint8_t* tileBuf = nullptr;        // harita karosu: okunan / indirilen PNG (PSRAM)
static int  pendingCount  = 0;
static bool pendingOk     = false;
static int  pendingError  = 0;
static int  pendingMask   = 0;            // veriyi veren ağlar (bit maskesi)
static uint32_t pendingTimeMs = 0;        // cevabın alındığı an
static volatile bool pendingReady = false;

// Konum ve menzil, istek süresince değişmesin diye isteğin başında kopyalanır.
// cfgEpoch her ayar değişikliğinde artar; eski ayarla gelen cevap atılır.
static double fetchLat = 0, fetchLon = 0;
static float  fetchRangeKm = 100.0f;
static volatile uint32_t cfgEpoch = 0;
static bool   fetchWanted = false;        // loop() ilk fırsatta yeni istek başlatsın
static bool   dataDirty   = false;        // ayarlar değişti, çıkışta veri yenilenecek

static SemaphoreHandle_t dataMutex       = nullptr;
static TaskHandle_t      fetchTaskHandle = nullptr;

// Kaynağı kırpar (baş/son boşluk) ve hedefe sığdırarak kopyalar
#if ARDUINOJSON_VERSION_MAJOR >= 7
// JSON ayrıştırıcısı belleğini PSRAM'den alır: kalabalık bölgede yüzlerce
// uçağın verisi dahili RAM'i doldurmasın.
struct PsramAllocator : ArduinoJson::Allocator {
  void* allocate(size_t size) override { return heap_caps_malloc(size, MALLOC_CAP_SPIRAM); }
  void  deallocate(void* ptr) override { heap_caps_free(ptr); }
  void* reallocate(void* ptr, size_t newSize) override { return heap_caps_realloc(ptr, newSize, MALLOC_CAP_SPIRAM); }
};
static PsramAllocator psramAllocator;
#endif

static bool allocPlaneBuffers() {
  const size_t planeBytes = MAX_PLANES * sizeof(AircraftPoint);
  const size_t trailBytes = MAX_PLANES * sizeof(Trail);
  planes        = (AircraftPoint*)ps_malloc(planeBytes);
  fetchBuf      = (AircraftPoint*)ps_malloc(planeBytes);
  pendingPlanes = (AircraftPoint*)ps_malloc(planeBytes);
  trails        = (Trail*)ps_malloc(trailBytes);
  trailsNext    = (Trail*)ps_malloc(trailBytes);
  tileBuf       = (uint8_t*)ps_malloc(TILE_BUF_SIZE);
  stations      = (AprsStation*)ps_malloc(MAX_STATIONS * sizeof(AprsStation));
  if (!planes || !fetchBuf || !pendingPlanes || !trails || !trailsNext || !tileBuf || !stations) return false;
  memset(planes, 0, planeBytes);
  memset(trails, 0, trailBytes);
  return true;
}

static void copyTrimmed(char* dst, size_t dstSize, const char* src) {
  while (*src == ' ') src++;
  size_t n = strlen(src);
  while (n > 0 && src[n - 1] == ' ') n--;
  if (n > dstSize - 1) n = dstSize - 1;
  memcpy(dst, src, n);
  dst[n] = '\0';
}

// Tek bir kaynaktan veri çekip fetchBuf[0..outCount) içindeki listeye ekler;
// aynı uçak listede varsa konumu daha taze olan kalır. Başarılıysa 0, değilse
// hata kodu döner (HTTP durum kodu, HTTPClient'ın eksi değerli bağlantı
// hataları ya da ERR_JSON).
static int fetchFromSource(int idx, int& outCount) {

  const int radiusNm = min(250, (int)ceilf(fetchRangeKm / 1.852f));
  char url[128];
  snprintf(url, sizeof(url), SOURCES[idx].urlFormat, fetchLat, fetchLon, radiusNm);

  WiFiClientSecure client;
  client.setInsecure();                 // sertifika doğrulanmıyor (hobi projesi)

  HTTPClient http;
  http.setTimeout(12000);
  if (!http.begin(client, url)) return -1;
  http.setUserAgent(USER_AGENT);

  const int code = http.GET();
  if (code != HTTP_CODE_OK) {
    // Servisin açıklamasını da yaz: neden reddettiği çoğu zaman orada yazar
    String body;
    if (code > 0) body = http.getString();
    http.end();
    Serial.printf("%s HTTP hatasi: %d %.120s\n", SOURCES[idx].name, code, body.c_str());
    return code != 0 ? code : -1;
  }
  String payload = http.getString();
  http.end();

  // Yalnızca kullanılan alanları ayrıştır: bellek kullanımı ciddi biçimde düşer
  static const char* const KEYS[] = {
      "lat", "lon", "alt_baro", "alt_geom", "gs", "track", "calc_track", "true_heading",
      "flight", "r", "hex", "t", "category", "desc", "ownOp", "year", "squawk", "emergency",
      "baro_rate", "geom_rate", "nav_altitude_mcp", "ias", "mach", "wd", "ws", "oat",
      "seen", "seen_pos", "rssi", "dbFlags"};
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument filter;
  JsonDocument doc(&psramAllocator);
#else
  StaticJsonDocument<2048> filter;
  DynamicJsonDocument doc(262144);
#endif
  for (const char* key : KEYS) {
    filter["ac"][0][key] = true;
    filter["aircraft"][0][key] = true;  // bazı uç noktalar bu adı kullanıyor
  }

  const DeserializationError err =
      deserializeJson(doc, payload, DeserializationOption::Filter(filter));
  if (err) {
    Serial.printf("%s JSON hatasi: %s\n", SOURCES[idx].name, err.c_str());
    return ERR_JSON;
  }

  JsonArray list = doc["ac"].as<JsonArray>();
  if (list.isNull()) list = doc["aircraft"].as<JsonArray>();
  if (list.isNull()) {
    // Cevap geldi ama içinde uçak listesi yok (hata mesajı, HTML sayfası vb.)
    Serial.printf("%s: beklenmeyen cevap: %.120s\n", SOURCES[idx].name, payload.c_str());
    return ERR_JSON;
  }

  // Boş kalan alanı diğer ağın kaydından tamamlar
  auto fillMissing = [](AircraftPoint& dst, const AircraftPoint& src) {
    if (!dst.callsign[0] && src.callsign[0]) {
      memcpy(dst.callsign, src.callsign, sizeof(dst.callsign));
      snprintf(dst.flight, sizeof(dst.flight), "%s", src.callsign);
    }
    if (!dst.reg[0])    memcpy(dst.reg, src.reg, sizeof(dst.reg));
    if (!dst.desc[0])   { memcpy(dst.desc, src.desc, sizeof(dst.desc)); if (src.desc[0]) memcpy(dst.typeCode, src.typeCode, sizeof(dst.typeCode)); }
    if (!dst.owner[0])  { memcpy(dst.owner, src.owner, sizeof(dst.owner)); if (!dst.year) dst.year = src.year; }
    if (!dst.squawk[0]) memcpy(dst.squawk, src.squawk, sizeof(dst.squawk));
  };

  int n = outCount;
  for (JsonObject ac : list) {
    if (!ac["lat"].is<float>() || !ac["lon"].is<float>()) continue;

    // Uçak olmayan vericiler (kule, yer araçları, engeller) gösterilmez
    const char* typeCode = ac["t"] | "";
    const char* category = ac["category"] | "";
    if (strcmp(typeCode, "TWR") == 0 || category[0] == 'C') continue;

    const double lat = ac["lat"];
    const double lon = ac["lon"];
    const float  d   = distanceKm(fetchLat, fetchLon, lat, lon);
    if (d > fetchRangeKm) continue;

    AircraftPoint p = {};
    p.distanceKm = d;
    p.bearingDeg = bearingDeg(fetchLat, fetchLon, lat, lon);

    // alt_baro sayı ya da "ground" metni olabilir
    if (ac["alt_baro"].is<float>())            p.altitudeFt = ac["alt_baro"].as<int>();
    else if (ac["alt_baro"].is<const char*>()) { p.altitudeFt = 0; p.onGround = true; }
    else if (ac["alt_geom"].is<float>())       p.altitudeFt = ac["alt_geom"].as<int>();
    else                                       p.altitudeFt = -1;

    p.speedKt  = ac["gs"] | 0.0f;
    // Rota yoksa servisin hesapladığı rota, o da yoksa burnun baktığı yön
    p.trackDeg = ac["track"] | (ac["calc_track"] | (ac["true_heading"] | -1.0f));

    copyTrimmed(p.hex, sizeof(p.hex), ac["hex"] | "");
    for (char* c = p.hex; *c; c++) *c = (char)toupper((unsigned char)*c);
    copyTrimmed(p.callsign,  sizeof(p.callsign),  ac["flight"] | "");
    copyTrimmed(p.reg,       sizeof(p.reg),       ac["r"] | "");
    copyTrimmed(p.desc,      sizeof(p.desc),      ac["desc"] | "");
    copyTrimmed(p.owner,     sizeof(p.owner),     ac["ownOp"] | "");
    copyTrimmed(p.squawk,    sizeof(p.squawk),    ac["squawk"] | "");
    copyTrimmed(p.category,  sizeof(p.category),  category);
    copyTrimmed(p.emergency, sizeof(p.emergency), ac["emergency"] | "");
    p.vertRateFpm = ac["baro_rate"] | (ac["geom_rate"] | NO_VALUE);
    p.selAltFt    = ac["nav_altitude_mcp"] | NO_VALUE;
    p.iasKt       = ac["ias"] | NO_VALUE;
    p.mach        = ac["mach"] | -1.0f;
    p.windDir     = ac["wd"] | NO_VALUE;
    p.windKt      = ac["ws"] | NO_VALUE;
    p.oatC        = ac["oat"] | NO_VALUE;
    p.lat         = (float)lat;
    p.lon         = (float)lon;
    p.posAgeS     = ac["seen_pos"] | 0.0f;
    p.seenS       = ac["seen"] | -1.0f;
    p.rssi        = ac["rssi"] | 0.0f;
    p.year        = atoi(ac["year"] | "0");
    p.military    = ((ac["dbFlags"] | 0) & 1) != 0;

    copyTrimmed(p.flight, sizeof(p.flight), ac["flight"] | "");
    if (!p.flight[0]) copyTrimmed(p.flight, sizeof(p.flight), ac["r"] | "");
    if (!p.flight[0]) copyTrimmed(p.flight, sizeof(p.flight), ac["hex"] | "");
    copyTrimmed(p.typeCode, sizeof(p.typeCode), ac["t"] | "");
    if (!p.typeCode[0]) copyTrimmed(p.typeCode, sizeof(p.typeCode), ac["category"] | "");

    // Bu uçak başka ağdan zaten geldiyse konumu daha taze olan kayıt kalır
    int dup = -1;
    for (int i = 0; i < n; i++) {
      if (strcmp(fetchBuf[i].hex, p.hex) == 0) { dup = i; break; }
    }
    if (dup >= 0) {
      if (p.posAgeS < fetchBuf[dup].posAgeS) {
        fillMissing(p, fetchBuf[dup]);
        fetchBuf[dup] = p;
      } else {
        fillMissing(fetchBuf[dup], p);
      }
      continue;
    }

    if (n < MAX_PLANES) {
      fetchBuf[n++] = p;
    } else {
      // Dizi dolu: en uzaktaki uçak bundan daha uzaksa yerine bunu koy
      int far = 0;
      for (int i = 1; i < n; i++) {
        if (fetchBuf[i].distanceKm > fetchBuf[far].distanceKm) far = i;
      }
      if (d < fetchBuf[far].distanceKm) fetchBuf[far] = p;
    }
  }

  outCount = n;
  return 0;
}

// Bütün ağlardan veri çekip birleştirir. En az biri cevap verdiyse true döner;
// maskOut hangilerinin verdiğini söyler. Biri çalışırken hata veren ağ 5 dakika
// dinlendirilir (reddedilen istekleri üst üste yollamamak için).
static bool fetchAircraft(int& outCount, int& errorOut, int& maskOut) {
  outCount = 0;
  errorOut = 0;
  maskOut  = 0;
  if (WiFi.status() != WL_CONNECTED) return false;

  bool resting[NUM_SOURCES];
  for (int idx = 0; idx < NUM_SOURCES; idx++) {
    resting[idx] = sourceRetryMs[idx] != 0 && (int32_t)(millis() - sourceRetryMs[idx]) < 0;
  }
  // İlk turda dinlenen ağlar atlanır; hiçbiri veri vermediyse ikinci turda onlar denenir
  for (int pass = 0; pass < 2 && maskOut == 0; pass++) {
    for (int idx = 0; idx < NUM_SOURCES; idx++) {
      if (resting[idx] != (pass == 1)) continue;
      const int err = fetchFromSource(idx, outCount);
      if (err == 0) {
        maskOut |= (1 << idx);
        sourceRetryMs[idx] = 0;
      } else {
        errorOut = err;
        sourceRetryMs[idx] = (millis() + SOURCE_BACKOFF_MS) | 1;
      }
    }
  }
  return maskOut != 0;
}

// ---------- Güzergâh sorgusu (adsbdb.com) ----------
// Nereden nereye uçtuğu ADS-B verisinde yoktur; çağrı adından, gönüllülerin
// derlediği bir veritabanına sorulur. Yalnızca bir uçağın ayrıntı sayfası
// açıldığında, o uçak için tek bir istek gider. Kayıt her zaman doğru olmayabilir.
enum { ROUTE_NONE = 0, ROUTE_LOADING, ROUTE_OK, ROUTE_UNKNOWN, ROUTE_ERROR };
static char routeHex[7] = "";             // aşağıdaki sonucun ait olduğu uçak
static char routeCallsign[9] = "";        // ve çağrı adı
static int  routeState = ROUTE_NONE;
static char routeAirline[28] = "";
static char routeFrom[5] = "", routeTo[5] = "";             // havalimanı kodları
static char routeFromCity[14] = "", routeToCity[14] = "";
static float routeFromLat = 0, routeFromLon = 0, routeToLat = 0, routeToLon = 0;
// Aynı sorgu uçağın kendisini de döndürür; canlı veride tip yoksa bunlar kullanılır
static char routeAcType[6] = "", routeAcDesc[36] = "", routeOwner[26] = "";
static volatile bool routeReady = false;  // yeni sonuç geldi, sayfa yenilensin
static volatile bool routeJob   = false;  // arka plan görevi için bekleyen sorgu
static volatile bool dataJob    = false;  // bekleyen uçak verisi isteği

// UTF-8 yazıyı yerleşik fontun gösterebildiği ASCII'ye indirger (Malmö -> Malmo)
static void asciiFold(char* dst, size_t dstSize, const char* src) {
  static const char* const T_C3 = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
  static const char* const T_C4 = "AaAaAaCcCcCcCcDdDdEeEeEeEeEeGgGgGgGgHhHhIiIiIiIiIiIiJjKkkLlLlLlL";
  static const char* const T_C5 = "lLlNnNnNnnNnOoOoOoOoRrRrRrSsSsSsSsTtTtTtUuUuUuUuUuUuWwYyYZzZzZzs";
  size_t n = 0;
  const unsigned char* u = (const unsigned char*)src;
  while (*u && n + 1 < dstSize) {
    if (*u < 0x80) {
      dst[n++] = (char)*u++;
    } else if ((*u == 0xC3 || *u == 0xC4 || *u == 0xC5) && (u[1] & 0xC0) == 0x80) {
      const char* table = (*u == 0xC3) ? T_C3 : (*u == 0xC4) ? T_C4 : T_C5;
      dst[n++] = table[u[1] & 0x3F];
      u += 2;
    } else {
      dst[n++] = '?';                                   // tanınmayan harf
      u++;
      while ((*u & 0xC0) == 0x80) u++;                  // devam baytlarını atla
    }
  }
  dst[n] = '\0';
}

// Güzergâh satırı için şehir adı. Veritabanında belediye "Arnavutköy, Istanbul"
// gibi gelebiliyor; virgülden sonraki (büyük) yer adı alınır. Belediye yoksa
// havalimanının adı kullanılır.
static void routeCity(char* dst, size_t dstSize, const char* municipality, const char* airportName) {
  char tmp[48];
  asciiFold(tmp, sizeof(tmp), municipality[0] ? municipality : airportName);
  const char* city = tmp;
  const char* comma = strrchr(tmp, ',');
  if (comma && comma[1]) {
    city = comma + 1;
    while (*city == ' ') city++;
  }
  snprintf(dst, dstSize, "%.*s", (int)dstSize - 1, city);
}

// adsbdb'ye tek bir GET isteği yapar. 200 ise cevabı doc'a ayrıştırır.
// Dönen değer HTTP kodu (ya da eksi değerli bağlantı hatası).
static int routeHttpGet(const char* url, JsonDocument& doc) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(8000);
  if (!http.begin(client, url)) return -1;
  http.setUserAgent(USER_AGENT);
  int code = http.GET();
  if (code == HTTP_CODE_OK) {
    const String payload = http.getString();
    if (deserializeJson(doc, payload)) code = -2;       // cevap JSON değil
  }
  http.end();
  return code;
}

static void routeLookup() {
  char hex[7], cs[9];
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  snprintf(hex, sizeof(hex), "%s", routeHex);
  snprintf(cs, sizeof(cs), "%s", routeCallsign);
  xSemaphoreGive(dataMutex);

  int   state = ROUTE_ERROR;
  char  airline[28] = "", from[5] = "", to[5] = "", fromCity[14] = "", toCity[14] = "";
  char  acType[6] = "", acDesc[36] = "", owner[26] = "";
  float fromLat = 0, fromLon = 0, toLat = 0, toLon = 0;

  if (WiFi.status() == WL_CONNECTED) {
#if ARDUINOJSON_VERSION_MAJOR >= 7
    JsonDocument doc(&psramAllocator);
#else
    DynamicJsonDocument doc(8192);
#endif
    // Önce uçak + güzergâh birlikte; uçak tanınmıyorsa yalnızca çağrı adıyla
    char url[96];
    if (cs[0]) snprintf(url, sizeof(url), "https://api.adsbdb.com/v0/aircraft/%s?callsign=%s", hex, cs);
    else       snprintf(url, sizeof(url), "https://api.adsbdb.com/v0/aircraft/%s", hex);
    int code = routeHttpGet(url, doc);
    Serial.printf("adsbdb %s %s: HTTP %d\n", hex, cs, code);
    if (code != HTTP_CODE_OK && cs[0]) {
      snprintf(url, sizeof(url), "https://api.adsbdb.com/v0/callsign/%s", cs);
      code = routeHttpGet(url, doc);
      Serial.printf("adsbdb %s: HTTP %d\n", cs, code);
    }

    if (code == HTTP_CODE_OK) {
      state = ROUTE_UNKNOWN;
      JsonObject acft = doc["response"]["aircraft"];
      if (!acft.isNull()) {
        char maker[20], model[20];
        asciiFold(acType, sizeof(acType), acft["icao_type"] | "");
        asciiFold(maker, sizeof(maker), acft["manufacturer"] | "");
        asciiFold(model, sizeof(model), acft["type"] | "");
        snprintf(acDesc, sizeof(acDesc), "%.15s%s%.18s", maker, (maker[0] && model[0]) ? " " : "", model);
        asciiFold(owner, sizeof(owner), acft["registered_owner"] | "");
      }
      JsonObject fr = doc["response"]["flightroute"];
      if (!fr.isNull()) {
        // IATA kodu (IST) yoksa ICAO kodu (LTFM)
        const char* a = fr["origin"]["iata_code"] | "";
        asciiFold(from, sizeof(from), a[0] ? a : (fr["origin"]["icao_code"] | ""));
        a = fr["destination"]["iata_code"] | "";
        asciiFold(to, sizeof(to), a[0] ? a : (fr["destination"]["icao_code"] | ""));
        routeCity(fromCity, sizeof(fromCity), fr["origin"]["municipality"] | "", fr["origin"]["name"] | "");
        routeCity(toCity, sizeof(toCity), fr["destination"]["municipality"] | "", fr["destination"]["name"] | "");
        asciiFold(airline, sizeof(airline), fr["airline"]["name"] | "");
        fromLat = fr["origin"]["latitude"] | 0.0f;
        fromLon = fr["origin"]["longitude"] | 0.0f;
        toLat   = fr["destination"]["latitude"] | 0.0f;
        toLon   = fr["destination"]["longitude"] | 0.0f;
        if (from[0] && to[0]) state = ROUTE_OK;
      }
    } else if (code == 404) {
      state = ROUTE_UNKNOWN;                            // veritabanında yok
    }
  }

  xSemaphoreTake(dataMutex, portMAX_DELAY);
  if (strcmp(hex, routeHex) == 0 && strcmp(cs, routeCallsign) == 0) {   // bu arada başka uçak seçilmediyse
    routeState = state;
    snprintf(routeAirline,  sizeof(routeAirline),  "%s", airline);
    snprintf(routeFrom,     sizeof(routeFrom),     "%s", from);
    snprintf(routeTo,       sizeof(routeTo),       "%s", to);
    snprintf(routeFromCity, sizeof(routeFromCity), "%s", fromCity);
    snprintf(routeToCity,   sizeof(routeToCity),   "%s", toCity);
    snprintf(routeAcType,   sizeof(routeAcType),   "%s", acType);
    snprintf(routeAcDesc,   sizeof(routeAcDesc),   "%s", acDesc);
    snprintf(routeOwner,    sizeof(routeOwner),    "%s", owner);
    routeFromLat = fromLat;
    routeFromLon = fromLon;
    routeToLat   = toLat;
    routeToLon   = toLon;
    routeReady = true;
  }
  xSemaphoreGive(dataMutex);
}

// ---------- Harita karoları (OpenStreetMap) ----------
// Karolar bu arka plan görevinde indirilir (şifreli bağlantı geniş yığın ister)
// ve cihazın dosya sisteminde (FFat bölümü) saklanır: aynı karo ikinci kez
// indirilmez. OSM'nin kullanım kuralları bunu ve tanıtıcı bir User-Agent'ı şart koşar.
static volatile size_t tileLen = 0;
static volatile int  tileCode = 0;        // 0: tamam; değilse HTTP kodu ya da eksi hata
static volatile bool tileJob = false, tileDone = false;
static int  tileZ = 0, tileX = 0, tileY = 0;
static bool fsTried = false, fsReady = false;

// HTTPClient'ın indirdiğini doğrudan bir bellek alanına yazan akış
class MemStream : public Stream {
public:
  uint8_t* data = nullptr;
  size_t   len = 0, cap = 0;
  bool     overflow = false;
  size_t write(uint8_t b) override { return write(&b, 1); }
  size_t write(const uint8_t* buf, size_t n) override {
    if (len + n > cap) { overflow = true; return 0; }
    memcpy(data + len, buf, n);
    len += n;
    return n;
  }
  int  available() override { return 0; }
  int  read() override { return -1; }
  int  peek() override { return -1; }
  void flush() override {}
};

// Karo işi üç ayrı adımdır, çünkü dosya sistemi işlemleri sırasında ekran
// bozulur: flaş yazılır/okunurken işlemci PSRAM'e erişimi kısa süre durdurur ve
// LCD o an görüntüsünü (PSRAM'deki kare tamponunu) okuyamaz. Ana döngü bu yüzden
// TILE_CACHE ve TILE_SAVE adımlarını ekran tek renkken (bozulma görünmez) ister.
enum { TILE_CACHE = 0, TILE_NET, TILE_SAVE };
static int tileOp = TILE_CACHE;

static void tileRun() {
  char path[48];
  snprintf(path, sizeof(path), "/t/%d/%d/%d.png", tileZ, tileX, tileY);

  if (tileOp == TILE_CACHE) {                           // dosyadan oku; yoksa -110
    if (!fsTried) {                                     // ilk kullanım: gerekirse bölüm biçimlendirilir
      fsTried = true;
      fsReady = FFat.begin(true);
      if (!fsReady) Serial.println("UYARI: FFat baglanamadi; harita karolari saklanmayacak.");
    }
    tileLen = 0;
    tileCode = -110;
    if (fsReady && FFat.exists(path)) {
      File f = FFat.open(path, "r");
      if (f) {
        const size_t n = f.size();
        if (n > 0 && n <= TILE_BUF_SIZE && f.read(tileBuf, n) == n) {
          tileLen = n;
          tileCode = 0;
        }
        f.close();
      }
    }
    return;
  }

  if (tileOp == TILE_SAVE) {                            // tileBuf'taki karoyu sakla
    tileCode = 0;
    if (!fsReady || tileLen == 0) return;
    if (FFat.freeBytes() < tileLen + 64 * 1024) {       // yer kalmadı: önbelleği sıfırla
      FFat.end();
      FFat.format();
      fsReady = FFat.begin(false);
      if (!fsReady) return;
    }
    char dir[32];
    FFat.mkdir("/t");
    snprintf(dir, sizeof(dir), "/t/%d", tileZ);
    FFat.mkdir(dir);
    snprintf(dir, sizeof(dir), "/t/%d/%d", tileZ, tileX);
    FFat.mkdir(dir);
    File f = FFat.open(path, "w");
    if (f) {
      f.write(tileBuf, tileLen);
      f.close();
    }
    return;
  }

  // TILE_NET: internetten indir (dosya sistemine dokunmaz)
  tileLen = 0;
  if (WiFi.status() != WL_CONNECTED) { tileCode = -100; return; }
  char url[80];
  snprintf(url, sizeof(url), "https://tile.openstreetmap.org/%d/%d/%d.png", tileZ, tileX, tileY);
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(10000);
  if (!http.begin(client, url)) { tileCode = -1; return; }
  http.setUserAgent(USER_AGENT);
  int code = http.GET();
  if (code == HTTP_CODE_OK) {
    MemStream ms;
    ms.data = tileBuf;
    ms.cap  = TILE_BUF_SIZE;
    const int written = http.writeToStream(&ms);
    if (written > 0 && !ms.overflow) { tileLen = ms.len; code = 0; }
    else                             { code = -3; }
  }
  http.end();
  Serial.printf("Karo %d/%d/%d: %s\n", tileZ, tileX, tileY, code == 0 ? "indirildi" : "HATA");
  tileCode = code;
}

// ---------- APRS-IS bağlantısı ----------
// Bağlanma (birkaç saniye sürebilir) bu görevde yapılır; gelen satırları ana
// döngü okur. Giriş satırındaki "filter r/enlem/boylam/km" yalnızca o çevredeki
// istasyonların paketlerini ister. Cihaz ağa paket göndermez.
enum { APRS_OFF = 0, APRS_CONNECTING, APRS_ONLINE };
static WiFiClient aprsClient;
static volatile int  aprsState = APRS_OFF;
static volatile bool aprsJob = false;
static char aprsLogin[160] = "";

static void aprsConnect() {
  aprsClient.stop();
  bool ok = false;
  if (WiFi.status() == WL_CONNECTED && aprsClient.connect(APRS_SERVER, APRS_PORT, 6000)) {
    aprsClient.print(aprsLogin);
    ok = true;
  }
  Serial.printf("APRS-IS %s: %s\n", APRS_SERVER, ok ? "baglandi" : "baglanamadi");
  aprsState = ok ? APRS_ONLINE : APRS_OFF;
}

static void fetchTask(void*) {
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);    // loop() tetikleyene kadar uyu

    if (tileJob) {                              // harita karosu: ana döngü bunu bekliyor
      tileJob = false;
      tileRun();
      tileDone = true;
    }
    if (aprsJob) {
      aprsJob = false;
      aprsConnect();
    }

    if (routeJob) {                             // önce güzergâh: ekranda bekleyen var
      routeJob = false;
      routeLookup();
    }
    if (!dataJob) continue;
    dataJob = false;

    xSemaphoreTake(dataMutex, portMAX_DELAY);
    fetchLat     = homeLat;
    fetchLon     = homeLon;
    fetchRangeKm = rangeKm;
    const uint32_t epoch = cfgEpoch;
    xSemaphoreGive(dataMutex);

    int n = 0, err = 0, mask = 0;
    const bool ok = fetchAircraft(n, err, mask);

    xSemaphoreTake(dataMutex, portMAX_DELAY);
    if (epoch == cfgEpoch) {                    // ayar bu arada değişmediyse yayınla
      pendingOk     = ok;
      pendingError  = ok ? 0 : err;
      if (ok) pendingMask = mask;
      if (ok) {
        pendingCount  = n;
        pendingTimeMs = millis();
        memcpy(pendingPlanes, fetchBuf, n * sizeof(AircraftPoint));
      }
      pendingReady = true;
    }
    xSemaphoreGive(dataMutex);

    if (ok) Serial.printf("Veri (%s): tamam, %d ucak\n", SOURCE_MASK_NAME[mask & 3], n);
    else    Serial.printf("Veri: HATA (kod %d)\n", err);
    fetchInProgress = false;
  }
}

static void requestFetch() {
  if (fetchInProgress || fetchTaskHandle == nullptr) return;
  fetchInProgress = true;
  dataJob = true;
  xTaskNotifyGive(fetchTaskHandle);
}

// Bir karo adımını (TILE_CACHE / TILE_NET / TILE_SAVE) arka plan görevinden
// ister ve bitene kadar bekler. 0 dönerse başarılıdır; okuma ve indirmede karo
// tileBuf[0..tileLen) içindedir.
static int tileRequest(int op, int z, int x, int y) {
  if (fetchTaskHandle == nullptr || tileBuf == nullptr) return -102;
  // İlk kullanımda dosya sistemi biçimlendirilebilir; o zaman daha uzun beklenir
  const uint32_t limit = fsTried ? 30000 : 180000;
  tileOp = op;
  tileZ = z;
  tileX = x;
  tileY = y;
  tileDone = false;
  tileJob  = true;
  xTaskNotifyGive(fetchTaskHandle);
  const uint32_t start = millis();
  while (!tileDone && millis() - start < limit) delay(5);
  return tileDone ? (int)tileCode : -101;
}

// Uçağın tipini ve çağrı adının güzergâhını arka planda sorar; sonuç gelince
// routeReady olur. Aynı uçak ve çağrı adı için sonuç zaten varsa yeniden sormaz.
static void requestRoute(const char* hex, const char* callsign) {
  if (fetchTaskHandle == nullptr || !hex[0]) return;
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  const bool known = strcmp(routeHex, hex) == 0 && strcmp(routeCallsign, callsign) == 0 &&
                     (routeState == ROUTE_OK || routeState == ROUTE_UNKNOWN || routeState == ROUTE_LOADING);
  if (!known) {
    snprintf(routeHex, sizeof(routeHex), "%s", hex);
    snprintf(routeCallsign, sizeof(routeCallsign), "%s", callsign);
    routeState = ROUTE_LOADING;
    routeAirline[0] = routeAcType[0] = routeAcDesc[0] = routeOwner[0] = '\0';
  }
  xSemaphoreGive(dataMutex);
  if (known) return;
  routeJob = true;
  xTaskNotifyGive(fetchTaskHandle);
}

// Veritabanındaki güzergâh, uçağın gerçek konumu ve gidiş yönüyle bağdaşıyor mu?
// Çağrı adları yeniden kullanıldığı için kayıtlar eski kalabiliyor (ör. Ankara-Ordu
// uçuşu için "Ankara-Viyana" yazması). İki sınama: uçak güzergâhın çok dışında mı,
// ve iki havalimanından da uzaktayken varış yerinden uzaklaşıyor mu.
static bool routePlausible(float lat, float lon, float trackDeg, float speedKt, bool onGround, float fromLat, float fromLon, float toLat, float toLon) {
  const float total = distanceKm(fromLat, fromLon, toLat, toLon);
  const float done  = distanceKm(fromLat, fromLon, lat, lon);
  const float left  = distanceKm(lat, lon, toLat, toLon);
  if (done + left > 1.12f * total + 120.0f) return false;
  if (!onGround && trackDeg >= 0 && speedKt > 100 && done > 60 && left > 60) {
    float diff = fabsf(bearingDeg(lat, lon, toLat, toLon) - trackDeg);
    if (diff > 180) diff = 360 - diff;
    if (diff > 100) return false;
  }
  return true;
}

// Çağrı adının ilk üç harfi havayolunun ICAO kodudur. Sık görülenler burada
// durur; veritabanındaki ad bazen eski kalıyor (TKJ için eski bir şirket adı gibi).
struct AirlineCode {
  char        code[4];
  const char* name;
};
static const AirlineCode AIRLINES[] = {
  {"THY", "Turkish Airlines"}, {"TKJ", "AJet"}, {"PGT", "Pegasus Airlines"}, {"SXS", "SunExpress"},
  {"CAI", "Corendon Airlines"}, {"FHY", "Freebird Airlines"}, {"TWI", "Tailwind Airlines"}, {"MNB", "MNG Airlines"},
  {"DLH", "Lufthansa"}, {"EWG", "Eurowings"}, {"BAW", "British Airways"}, {"AFR", "Air France"}, {"KLM", "KLM"},
  {"SWR", "Swiss"}, {"AUA", "Austrian Airlines"}, {"SAS", "SAS"}, {"FIN", "Finnair"}, {"LOT", "LOT Polish Airlines"},
  {"TAP", "TAP Air Portugal"}, {"IBE", "Iberia"}, {"VLG", "Vueling"}, {"AEE", "Aegean Airlines"}, {"RYR", "Ryanair"},
  {"EZY", "easyJet"}, {"WZZ", "Wizz Air"}, {"BTI", "airBaltic"}, {"ROT", "TAROM"}, {"ASL", "Air Serbia"},
  {"AFL", "Aeroflot"}, {"QTR", "Qatar Airways"}, {"UAE", "Emirates"}, {"ETD", "Etihad Airways"}, {"FDB", "flydubai"},
  {"SVA", "Saudia"}, {"KAC", "Kuwait Airways"}, {"GFA", "Gulf Air"}, {"OMA", "Oman Air"}, {"MEA", "Middle East Airlines"},
  {"RJA", "Royal Jordanian"}, {"ELY", "El Al"}, {"MSR", "EgyptAir"}, {"IRA", "Iran Air"}, {"IAW", "Iraqi Airways"},
  {"AHY", "Azerbaijan Airlines"}, {"KZR", "Air Astana"}, {"UZB", "Uzbekistan Airways"}, {"UAL", "United Airlines"},
  {"AAL", "American Airlines"}, {"DAL", "Delta Air Lines"}, {"ACA", "Air Canada"}, {"ANA", "All Nippon Airways"},
  {"JAL", "Japan Airlines"}, {"KAL", "Korean Air"}, {"SIA", "Singapore Airlines"}, {"CPA", "Cathay Pacific"},
  {"CCA", "Air China"}, {"CES", "China Eastern"}, {"CSN", "China Southern"}, {"THA", "Thai Airways"},
  {"AIC", "Air India"}, {"IGO", "IndiGo"}, {"ETH", "Ethiopian Airlines"}, {"UPS", "UPS"}, {"FDX", "FedEx"},
  {"CLX", "Cargolux"}, {"BOX", "AeroLogic"}, {"GTI", "Atlas Air"},
};

// Çağrı adı "üç harf + rakam" biçimindeyse ve kod tabloda varsa havayolunun adı; yoksa ""
static const char* airlineFromCallsign(const char* callsign) {
  if (strlen(callsign) < 4 || !isdigit((unsigned char)callsign[3])) return "";
  for (size_t i = 0; i < sizeof(AIRLINES) / sizeof(AIRLINES[0]); i++) {
    if (strncmp(callsign, AIRLINES[i].code, 3) == 0) return AIRLINES[i].name;
  }
  return "";
}

// Konum ya da menzil değişti: eldeki uçaklar geçersiz. Ayar ekranından
// çıkılınca (dataDirty) yeni veri istenir.
static void invalidateData() {
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  cfgEpoch = cfgEpoch + 1;
  pendingReady = false;
  xSemaphoreGive(dataMutex);
  planeCount = 0;
  trackIdx   = -1;
  apiOk      = false;
  haveResult = false;
  dataDirty  = true;
}

static void applyLocation(double lat, double lon) {
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  homeLat = lat;
  homeLon = lon;
  xSemaphoreGive(dataMutex);
  invalidateData();
}

static void applyRange(int idx, int distUnit) {
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  rangeIdx = idx;
  unitDist = (uint8_t)distUnit;
  updateRangeKm();
  xSemaphoreGive(dataMutex);
  invalidateData();
}

// Yeni veri uygulanmadan hemen önce çağrılır: her yeni kaydın izi, aynı ICAO
// kodlu eski kayıttan devralınır ve eski konum ize eklenir.
static void carryTrails() {
  const AircraftPoint* fresh = pendingPlanes;
  const int freshCount = pendingCount;
  Trail* next = trailsNext;
  for (int j = 0; j < freshCount; j++) {
    Trail& t = next[j];
    t.n = 0;
    for (int i = 0; i < planeCount; i++) {
      if (strcmp(planes[i].hex, fresh[j].hex) != 0) continue;
      t = trails[i];
      const float b = planes[i].bearingDeg * DEG_TO_RAD;
      const float x = planes[i].distanceKm * sinf(b);
      const float y = planes[i].distanceKm * cosf(b);
      // Yerinde duran uçak için aynı noktayı tekrar tekrar ekleme
      if (t.n == 0 || fabsf(x - t.x[t.n - 1]) + fabsf(y - t.y[t.n - 1]) > 0.15f) {
        if (t.n == TRAIL_POINTS) {                      // dolu: en eskiyi at
          memmove(t.x, t.x + 1, (TRAIL_POINTS - 1) * sizeof(float));
          memmove(t.y, t.y + 1, (TRAIL_POINTS - 1) * sizeof(float));
          t.n--;
        }
        t.x[t.n] = x;
        t.y[t.n] = y;
        t.n++;
      }
      break;
    }
  }
  memcpy(trails, next, freshCount * sizeof(Trail));
}

// Arka planda hazırlanan veriyi ekrana çizilen diziye aktarır
static bool applyPendingData() {
  static int failCount = 0;
  if (!pendingReady) return false;

  xSemaphoreTake(dataMutex, portMAX_DELAY);
  apiOk      = pendingOk;
  apiError   = pendingError;
  sourceName = SOURCE_MASK_NAME[pendingMask & 3];
  haveResult = true;
  if (pendingOk) {
    failCount = 0;
    const int freshCount = pendingCount;
    for (int j = 0; j < freshCount; j++) {
      pendingPlanes[j].dataMs     = pendingTimeMs;
      pendingPlanes[j].lastRealMs = pendingTimeMs;
      pendingPlanes[j].coasting   = false;
    }

    // Yeni veride olmayan ama kısa süre önce görülen uçaklar: tahmini konumla sürdür
    for (int i = 0; i < planeCount && pendingCount < MAX_PLANES; i++) {
      const AircraftPoint& old = planes[i];
      if (old.onGround || old.trackDeg < 0 || old.speedKt < 50) continue;
      if (pendingTimeMs - old.lastRealMs > COAST_MS) continue;
      bool present = false;
      for (int j = 0; j < freshCount; j++) {
        if (strcmp(pendingPlanes[j].hex, old.hex) == 0) { present = true; break; }
      }
      if (present) continue;

      // Eski kayıttan bu ana kadar gidilen yolu ekleyip kaydı güncelle
      const float t  = (pendingTimeMs - old.dataMs) / 1000.0f + old.posAgeS;
      const float km = old.speedKt * 0.000514444f * t;
      const float b  = old.bearingDeg * DEG_TO_RAD, tr = old.trackDeg * DEG_TO_RAD;
      const float x  = old.distanceKm * sinf(b) + km * sinf(tr);
      const float y  = old.distanceKm * cosf(b) + km * cosf(tr);
      const float d  = sqrtf(x * x + y * y);
      if (d > rangeKm) continue;                        // menzilden çıktı

      AircraftPoint& c = pendingPlanes[pendingCount++];
      c = old;
      c.distanceKm = d;
      c.bearingDeg = atan2f(x, y) / DEG_TO_RAD;
      if (c.bearingDeg < 0) c.bearingDeg += 360.0f;
      c.posAgeS  = 0;
      c.dataMs   = pendingTimeMs;
      c.coasting = true;
    }

    carryTrails();                                      // izleri yeni sıraya taşı
    planeCount = pendingCount;
    memcpy(planes, pendingPlanes, planeCount * sizeof(AircraftPoint));
  } else if (++failCount >= 3) {
    planeCount = 0;                     // üst üste 3 hata: eski veriyi sil
  }
  pendingReady = false;
  xSemaphoreGive(dataMutex);
  findTrackedPlane();
  return true;
}

// ============================================================================
// [5] YERLEŞİM ve ÇİZİM
// ============================================================================
// Radar tuvali her iki ekranda da 480x480'dir.
const int MARGIN  = 5;
const int RADAR_X = MARGIN;
const int RADAR_Y = MARGIN;
const int RADAR_W = 470;
const int RADAR_H = 470;
const int CX = 240;
const int CY = 240;
const int R  = 212;                   // dış halka = seçili menzil

// Pikseller tam kare değilse dairenin yuvarlak görünmesi için düzeltme
// (= piksel yüksekliği / piksel genişliği). Daire yatık/dik görünürse oynayın.
//   SUB2 3.95" 480x480 (~71.9 x 70.2 mm) -> ~0.977
//   SUB3 4.3"  800x480 (~95.0 x 53.9 mm) -> ~0.944
const float PIXEL_ASPECT_SQUARE = 0.977f;
const float PIXEL_ASPECT_WIDE   = 0.944f;
float X_CORR = 1.0f;                  // yatay yarıçap çarpanı
float Y_CORR = 1.0f;                  // dikey yarıçap çarpanı (ekran 90/270 dönükken)

// Ekran yönü: 0, 1, 2, 3 = 0, 90, 180, 270 derece (saat yönünde)
int  displayRotation = 0;
bool ringReady = false;               // dış çerçeve tablosu güncel mi?

const float TRAIL_WIDTH_DEG   = 60.0f;  // tarama izinin açısal genişliği

// Bilgi paneli: 800x480'de sağda sabit, 480x480'de ayrı bir sayfa
struct InfoLayout {
  int x, y, w, h;         // dış çerçeve
  int rows;               // listelenecek uçak sayısı
  int rowH;               // satır yüksekliği
  int textSize;           // liste yazı boyutu
  int lineDy;             // satır altı çizgisinin satır başına uzaklığı
  int colCall, colDist, colAlt, colSpd, colType, colDot;   // sütun x'leri
  int dotR;
  int listTop;            // ilk satırın y'si (çerçeveye göre)
  int locY;               // konum bloğunun y'si
  int timeY;              // saat bloğunun y'si
};
InfoLayout info;

bool splitScreen = false;             // true: radar + liste aynı anda (800x480)

// 480x480'de o an gösterilen ekran
enum { SCR_RADAR = 0, SCR_LIST, SCR_MENU, SCR_WIFI_LIST, SCR_KEYBOARD, SCR_WIFI_RESULT, SCR_TOUCH_TEST,
       SCR_SETTINGS, SCR_LOCATION, SCR_DETAIL, SCR_APRS, SCR_STATION, SCR_BEACON };
int screen = SCR_RADAR;

float sweepAngle = 0;

uint16_t greenBright, green, greenDim, greenDark;   // bilgi paneli (doğrudan ekrana) renkleri

// Piksel oranı düzeltmesini ekran yönüne göre kurar: ekran yan çevrildiğinde
// geniş olan piksel kenarı dikeye geçer
static void applyAspect() {
  if (splitScreen)              { X_CORR = PIXEL_ASPECT_WIDE;   Y_CORR = 1.0f; }
  else if (displayRotation & 1) { X_CORR = 1.0f;                Y_CORR = PIXEL_ASPECT_SQUARE; }
  else                          { X_CORR = PIXEL_ASPECT_SQUARE; Y_CORR = 1.0f; }
  ringReady = false;
}

static void setupLayout(bool wide) {
  splitScreen = wide;
  if (wide) {
    info = {485, MARGIN, 310, 470, 10, 26, 1, 17, 2, 76, 118, 188, 235, 272, 4, 44, 305, 392};
  } else {
    info = {MARGIN, MARGIN, 470, 470, 10, 26, 2, 20, 2, 106, 180, 278, 362, 438, 6, 46, 313, 392};
  }
  applyAspect();
}

static void setupColors() {
  greenBright = lcd.color565(0, 255, 35);
  green       = lcd.color565(0, 180, 25);
  greenDim    = lcd.color565(0, 90, 18);
  greenDark   = lcd.color565(0, 45, 10);
}

static int rxCorr(float radius) { return (int)lroundf(radius * X_CORR); }
static int ryCorr(float radius) { return (int)lroundf(radius * Y_CORR); }

// Hedefin tarama çizgisinin kaç derece gerisinde kaldığı (0..360)
static float angleBehindSweep(float sweep, float targetBearing) {
  float d = fmodf(sweep - targetBearing, 360.0f);
  if (d < 0) d += 360.0f;
  return d;
}

// ---------- Radar tuvali ----------
// Kare tamponu PSRAM'dedir ve LCD onu saniyede 60 kez baştan sona okur. Aynı
// anda PSRAM'e yoğun biçimde yazıp okumak her şeyi yavaşlatır (tuval de
// PSRAM'deyken saniyede ancak ~4 kare çizilebiliyordu). Bu yüzden:
//   * Tuval 16 renklidir (4 bit) ve DAHİLİ RAM'de durur (115 KB).
//   * Her karede tuval baştan çizilir (hızlıdır, PSRAM'e dokunmaz),
//     ama ekrana yalnızca değişen bölgeler kopyalanır.
// Tuvale çizerken renk yerine aşağıdaki palet numaraları verilir.
enum {
  C_BLACK = 0,
  C_GRID,                 // koyu yeşil (ızgara)
  C_DIM,
  C_GREEN,
  C_BRIGHT,
  C_TRAIL,                // C_TRAIL .. C_TRAIL+6: tarama izi, koyudan açığa
  C_WHITE = 12,
  C_YELLOW,
  C_BLUE,
  C_RED
};
const int TRAIL_SHADES = 7;

static uint16_t pal565[16];     // palet renklerinin ekran belleğindeki (RGB565) karşılığı

static void setPaletteEntry(int index, uint8_t r, uint8_t g, uint8_t b) {
  radarCanvas.setPaletteColor(index, r, g, b);
  pal565[index] = lcd.swap565(r, g, b);
}

static void setupPalette() {
  radarCanvas.createPalette();
  setPaletteEntry(C_BLACK,  0,   0,   0);
  setPaletteEntry(C_GRID,   0,   45,  10);
  setPaletteEntry(C_DIM,    0,   90,  18);
  setPaletteEntry(C_GREEN,  0,   180, 25);
  setPaletteEntry(C_BRIGHT, 0,   255, 35);
  for (int i = 0; i < TRAIL_SHADES; i++) {
    setPaletteEntry(C_TRAIL + i, 0, 18 + i * 18, 0);
  }
  setPaletteEntry(C_WHITE,  255, 255, 255);
  setPaletteEntry(C_YELLOW, 255, 220, 0);
  setPaletteEntry(C_BLUE,   0,   180, 255);
  setPaletteEntry(C_RED,    255, 60,  60);
}

static void radialLine(float angleDeg, float r1, float r2, int col) {
  const float rad = (angleDeg - 90) * DEG_TO_RAD;
  const float c = cosf(rad) * X_CORR, s = sinf(rad) * Y_CORR;
  radarCanvas.drawLine(CX + (int)lroundf(c * r1), CY + (int)lroundf(s * r1),
                       CX + (int)lroundf(c * r2), CY + (int)lroundf(s * r2), col);
}

static void drawGrid() {
  radarCanvas.fillSprite(C_BLACK);
  for (int d = -240; d <= 240; d += 40) {
    const int x = CX + rxCorr(d);
    if (x >= RADAR_X && x <= RADAR_X + RADAR_W) {
      radarCanvas.drawFastVLine(x, RADAR_Y, RADAR_H, C_GRID);
    }
    const int y = CY + ryCorr(d);
    if (y >= RADAR_Y && y <= RADAR_Y + RADAR_H) {
      radarCanvas.drawFastHLine(RADAR_X, y, RADAR_W, C_GRID);
    }
  }
  radarCanvas.drawRect(RADAR_X, RADAR_Y, RADAR_W, RADAR_H, C_GREEN);
}

static void drawSweep() {
  // Sönümlenen iz: merkezden çıkan ince üçgenler, eskiden yeniye parlaklaşır.
  // (fillEllipseArc kullanılmıyor: o, dilim başına on binlerce pikseli tek tek
  // sınadığı için ESP32'de kareyi çok yavaşlatıyor.)
  const int   N = TRAIL_SHADES * 2;                     // ton başına iki üçgen
  const float w = TRAIL_WIDTH_DEG / N;
  int px[N + 1], py[N + 1];
  for (int k = 0; k <= N; k++) {
    const float a = (sweepAngle - 90.0f - k * w) * DEG_TO_RAD;
    px[k] = CX + (int)lroundf(cosf(a) * R * X_CORR);
    py[k] = CY + (int)lroundf(sinf(a) * R * Y_CORR);
  }
  for (int k = N - 1; k >= 0; k--) {
    radarCanvas.fillTriangle(CX, CY, px[k], py[k], px[k + 1], py[k + 1],
                             C_TRAIL + (TRAIL_SHADES - 1 - k / 2));
  }
  const float rad = (sweepAngle - 90) * DEG_TO_RAD;
  const int sx = CX + (int)lroundf(cosf(rad) * R * X_CORR);
  const int sy = CY + (int)lroundf(sinf(rad) * R * Y_CORR);
  radarCanvas.drawLine(CX, CY, sx, sy, C_BRIGHT);
  radarCanvas.drawLine(CX + 1, CY, sx + 1, sy, C_BRIGHT);
}

// Kalın dış çerçeve (yarıçap R+4 .. R+7): satır satır doldurulur. Her satırın
// uç noktaları bir kez hesaplanır; ekran yönü değişince (ringReady) yenilenir.
static void drawOuterRing() {
  const int rIn = R + 4, rOut = R + 7;
  static int16_t outerX[R + 8], innerX[R + 8];          // satır |y| = 0 .. rOut
  const float ryOut = rOut * Y_CORR, ryIn = rIn * Y_CORR;
  const int rows = (int)ryOut;                          // çizilecek son satır
  if (!ringReady) {
    for (int y = 0; y <= rOut; y++) {
      const float fo = 1.0f - (y * y) / (ryOut * ryOut);
      outerX[y] = (int16_t)lroundf(X_CORR * rOut * sqrtf(fo > 0 ? fo : 0));
      if (y < ryIn) {
        const float fi = 1.0f - (y * y) / (ryIn * ryIn);
        innerX[y] = (int16_t)lroundf(X_CORR * rIn * sqrtf(fi > 0 ? fi : 0));
      } else {
        innerX[y] = -1;                                 // bu satırda iç boşluk yok
      }
    }
    ringReady = true;
  }
  for (int y = 0; y <= rows; y++) {
    const int xo = outerX[y], xi = innerX[y];
    for (int side = 0; side < 2; side++) {              // üst ve alt yarı
      const int yy = side ? CY + y : CY - y;
      if (xi < 0) {
        radarCanvas.drawFastHLine(CX - xo, yy, 2 * xo + 1, C_BRIGHT);
      } else {
        radarCanvas.drawFastHLine(CX - xo, yy, xo - xi + 1, C_BRIGHT);
        radarCanvas.drawFastHLine(CX + xi, yy, xo - xi + 1, C_BRIGHT);
      }
      if (y == 0) break;
    }
  }
}

static void drawRings() {
  for (int k = 1; k <= 4; k++) {                        // %20, 40, 60, 80
    const int r = R * k / 5;
    radarCanvas.drawEllipse(CX, CY, rxCorr(r), ryCorr(r), C_GREEN);
  }
  radarCanvas.drawEllipse(CX, CY, rxCorr(R), ryCorr(R), C_BRIGHT);
  drawOuterRing();
}

static void drawCrossLines() {
  radarCanvas.drawFastHLine(CX - rxCorr(R), CY, rxCorr(R) * 2, C_BRIGHT);
  radarCanvas.drawFastVLine(CX, CY - ryCorr(R), ryCorr(R) * 2, C_BRIGHT);

  for (int k = 0; k < 5; k++) {                         // halkaların ortası
    const int d = R * (2 * k + 1) / 10;
    radarCanvas.drawFastVLine(CX + rxCorr(d), CY - 7, 14, C_BRIGHT);
    radarCanvas.drawFastVLine(CX - rxCorr(d), CY - 7, 14, C_BRIGHT);
    radarCanvas.drawFastHLine(CX - 7, CY + ryCorr(d), 14, C_BRIGHT);
    radarCanvas.drawFastHLine(CX - 7, CY - ryCorr(d), 14, C_BRIGHT);
  }
  for (int a = 30; a < 360; a += 30) {
    if (a % 90 == 0) continue;
    radialLine(a, 0, R, C_DIM);
  }
}

static void drawDistanceLabels() {
  char buf[12];
  radarCanvas.setTextDatum(middle_center);
  radarCanvas.setTextSize(1);
  radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
  for (int k = 1; k <= 4; k++) {
    const int r = ryCorr(R * k / 5);
    // En dıştaki etiket açı rakamlarıyla çakışmasın diye halkanın içine yazılır
    const int off = (k == 4) ? r - 9 : r + 9;
    snprintf(buf, sizeof(buf), "%d%s", (int)lroundf(rangeInUnit() * k / 5.0f), unitDist ? "nm" : "km");
    radarCanvas.drawString(buf, CX + 20, CY - off);
    radarCanvas.drawString(buf, CX + 20, CY + off);
  }
  radarCanvas.drawString("0", CX + 15, CY + 12);
}

static void drawAngleScale() {
  for (int a = 0; a < 360; a++) {
    int len = 4;
    if (a % 10 == 0)     len = 13;
    else if (a % 5 == 0) len = 8;
    radialLine(a, R - len, R, C_BRIGHT);
  }
  radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
  radarCanvas.setTextSize(2);
  radarCanvas.setTextDatum(middle_center);
  for (int a = 0; a < 360; a += 30) {
    const float rad = (a - 90) * DEG_TO_RAD;
    radarCanvas.drawNumber(a, CX + (int)lroundf(cosf(rad) * (R - 28) * X_CORR),
                              CY + (int)lroundf(sinf(rad) * (R - 28) * Y_CORR));
  }
}

// ----- Hedefler -----
static int altitudeColorIndex(int altitudeFt) {
  if (altitudeFt >= 30000) return C_BLUE;
  if (altitudeFt >= 10000) return C_BRIGHT;
  if (altitudeFt >= 0)     return C_YELLOW;
  return C_RED;
}

// Hedefin görünümü. "Tarama açığa çıkarma" efekti: hedef, çizgi üzerinden
// geçince etiketiyle belirir; bir süre sonra etiketi kalkar, solar (içi boş
// çizilir) ve çizgi yeniden gelene kadar kaybolur. Süreler etiket ayarına bağlı.
enum { T_HIDDEN = 0, T_LABELED, T_PLAIN, T_FADED };

uint32_t frameMs = 0;                     // çizilen karenin zamanı (millis)
const float MAX_PREDICT_S = 45.0f;        // konum en çok bu kadar ileri tahmin edilir

// Uçakların o karedeki durumu; updateLive() doldurur
int16_t liveX[MAX_PLANES], liveY[MAX_PLANES];   // tuvaldeki yeri
uint8_t liveState[MAX_PLANES];                  // T_...

static void updateLive() {
  // Tarama çizgisinin kaç derece gerisine kadar: etiketli / parlak / görünür
  // LONG: turun büyük bölümünde etiketli; çizgi gelmeden hemen önce kısa bir an kaybolur
  float labelDeg = 320.0f, fadeDeg = 320.0f, hideDeg = 345.0f;
  if (labelMode == LABELS_SHORT) { labelDeg = 60.0f; fadeDeg = 200.0f; hideDeg = 260.0f; }

  const float kx = R * X_CORR / rangeKm, ky = R * Y_CORR / rangeKm;

  for (int i = 0; i < planeCount; i++) {
    const AircraftPoint& p = planes[i];
    const float b = p.bearingDeg * DEG_TO_RAD;
    float x = p.distanceKm * sinf(b);                   // km, doğuya
    float y = p.distanceKm * cosf(b);                   // km, kuzeye

    // Akıcı hareket: bildirilen konumdan bu yana hız ve rota ile gidilen yol
    if (smoothMotion && !p.onGround && p.trackDeg >= 0 && p.speedKt > 30) {
      float t = (frameMs - p.dataMs) / 1000.0f + p.posAgeS;
      if (t > MAX_PREDICT_S) t = MAX_PREDICT_S;
      if (t > 0) {
        const float km = p.speedKt * 0.000514444f * t;  // knot -> km/sn
        const float tr = p.trackDeg * DEG_TO_RAD;
        x += km * sinf(tr);
        y += km * cosf(tr);
      }
    }

    liveX[i] = (int16_t)(CX + (int)lroundf(x * kx));
    liveY[i] = (int16_t)(CY - (int)lroundf(y * ky));

    int state;
    if (x * x + y * y > rangeKm * rangeKm) {
      state = T_HIDDEN;                                 // menzilin dışına çıktı
    } else if (i == trackIdx || labelMode == LABELS_ALWAYS) {
      state = T_LABELED;                                // izlenen uçak hiç kaybolmaz
    } else {
      float bearing = atan2f(x, y) / DEG_TO_RAD;
      if (bearing < 0) bearing += 360.0f;
      const float age = angleBehindSweep(sweepAngle, bearing);
      if (age > hideDeg)        state = T_HIDDEN;
      else if (age < labelDeg)  state = T_LABELED;
      else if (age <= fadeDeg)  state = T_PLAIN;
      else                      state = T_FADED;
    }
    liveState[i] = (uint8_t)state;
  }
}

// İz noktaları: tarama efektinden bağımsız, hep görünür. Veri güncellemeleri
// arasında değişmedikleri için ekrana kopyalama mantığını etkilemezler.
static void drawAircraftTrails() {
  if (!showTrails) return;
  const float kx = R * X_CORR / rangeKm, ky = R * Y_CORR / rangeKm;
  const float r2 = rangeKm * rangeKm;
  for (int i = 0; i < planeCount; i++) {
    const Trail& t = trails[i];
    for (int k = 0; k < t.n; k++) {
      if (t.x[k] * t.x[k] + t.y[k] * t.y[k] > r2) continue;
      radarCanvas.fillRect(CX + (int)lroundf(t.x[k] * kx) - 1, CY - (int)lroundf(t.y[k] * ky) - 1, 2, 2, C_GREEN);
    }
  }
}

static void drawTargets() {
  char buf[16];
  for (int i = 0; i < planeCount; i++) {
    const int state = liveState[i];
    if (state == T_HIDDEN) continue;

    const AircraftPoint& p = planes[i];
    const int col = altitudeColorIndex(p.altitudeFt);
    const int x = liveX[i], y = liveY[i];

    int size = 4;
    if (p.altitudeFt > 30000)          size = 5;
    if (p.distanceKm < rangeKm * 0.2f) size = 6;

    if (state == T_FADED) {
      radarCanvas.drawCircle(x, y, size, col);
      continue;
    }
    if (p.coasting) {                                   // tahmini konum: içi boş çift halka
      radarCanvas.drawCircle(x, y, size, col);
      radarCanvas.drawCircle(x, y, size - 2, col);
    } else {
      radarCanvas.fillCircle(x, y, size, col);
    }
    radarCanvas.drawCircle(x, y, size + 2, C_DIM);
    if (i == trackIdx) {                                // izlenen uçak: beyaz çift halka
      radarCanvas.drawCircle(x, y, size + 5, C_WHITE);
      radarCanvas.drawCircle(x, y, size + 6, C_WHITE);
    }

    if (p.trackDeg >= 0) {                              // uçuş yönü çizgisi
      const float tr = (p.trackDeg - 90) * DEG_TO_RAD;
      radarCanvas.drawLine(x, y, x + (int)lroundf(cosf(tr) * 13 * X_CORR),
                                 y + (int)lroundf(sinf(tr) * 13 * Y_CORR), col);
    }

    if (state == T_LABELED) {
      radarCanvas.setTextDatum(top_left);
      radarCanvas.setTextSize(1);
      radarCanvas.setTextColor(C_WHITE, C_BLACK);
      radarCanvas.drawString(p.flight[0] ? p.flight : "UNKNOWN", x + 9, y - 12);
      if (!splitScreen && p.altitudeFt >= 0) {          // liste görünmüyorsa irtifa da
        if (p.onGround) snprintf(buf, sizeof(buf), "GND");
        else            fmtAltitude(buf, sizeof(buf), p.altitudeFt);
        radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
        radarCanvas.drawString(buf, x + 9, y - 2);
      }
    }
  }
}

// Radarda (x, y) noktasına en yakın görünür uçak; 26 piksel içinde yoksa -1
static int planeAt(int x, int y) {
  int best = -1, bestD2 = 26 * 26;
  for (int i = 0; i < planeCount; i++) {
    if (liveState[i] == T_HIDDEN) continue;
    const int dx = liveX[i] - x, dy = liveY[i] - y;
    const int d2 = dx * dx + dy * dy;
    if (d2 <= bestD2) { bestD2 = d2; best = i; }
  }
  return best;
}

// ----- Köşelerdeki göstergeler -----
static bool statusFetching = false;     // bu karede "UPDATING" gösteriliyor mu?

static void drawStatus() {                              // sol üst köşe
  char buf[16];
  radarCanvas.setTextDatum(top_left);
  radarCanvas.setTextSize(2);
  if (apiOk) {
    radarCanvas.setTextColor(C_GREEN, C_BLACK);
    radarCanvas.drawString(sourceName, 12, 10);         // veri kaynağı
    snprintf(buf, sizeof(buf), "AC: %d", planeCount);
    radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
    radarCanvas.drawString(buf, 12, 32);
  } else if (!wifiOk) {
    radarCanvas.setTextColor(C_RED, C_BLACK);
    radarCanvas.drawString("NO WIFI", 12, 10);
  } else if (!haveResult) {                             // ilk cevap bekleniyor
    radarCanvas.setTextColor(C_DIM, C_BLACK);
    radarCanvas.drawString("CONNECTING", 12, 10);
  } else {
    radarCanvas.setTextColor(C_RED, C_BLACK);
    radarCanvas.drawString("NO API", 12, 10);
    if (apiError == ERR_JSON)  snprintf(buf, sizeof(buf), "BAD DATA");
    else if (apiError > 0)     snprintf(buf, sizeof(buf), "HTTP %d", apiError);
    else                       snprintf(buf, sizeof(buf), "NET ERR");
    radarCanvas.drawString(buf, 12, 32);                // hatanın nedeni
  }
  if (statusFetching) {
    radarCanvas.setTextColor(C_DIM, C_BLACK);
    radarCanvas.drawString("UPDATING", 12, 54);
  }
}

static void drawCompass() {                             // sol alt köşe
  const int ccx = 50, ccy = 427;
  radarCanvas.drawCircle(ccx, ccy, 17, C_DIM);
  radarCanvas.drawCircle(ccx, ccy, 18, C_GRID);

  radarCanvas.fillTriangle(ccx, ccy - 16, ccx - 5, ccy - 4, ccx + 5, ccy - 4, C_BRIGHT);
  radarCanvas.drawTriangle(ccx, ccy - 16, ccx - 5, ccy - 4, ccx + 5, ccy - 4, C_WHITE);
  radarCanvas.fillTriangle(ccx, ccy + 16, ccx - 5, ccy + 4, ccx + 5, ccy + 4, C_DIM);
  radarCanvas.fillTriangle(ccx - 16, ccy, ccx - 4, ccy - 5, ccx - 4, ccy + 5, C_DIM);
  radarCanvas.fillTriangle(ccx + 16, ccy, ccx + 4, ccy - 5, ccx + 4, ccy + 5, C_DIM);
  radarCanvas.fillCircle(ccx, ccy, 2, C_BRIGHT);
  radarCanvas.drawCircle(ccx, ccy, 4, C_DIM);

  radarCanvas.setTextDatum(middle_center);
  radarCanvas.setTextSize(1);
  radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
  radarCanvas.drawString("N", ccx, ccy - 29);
  radarCanvas.setTextColor(C_DIM, C_BLACK);
  radarCanvas.drawString("S", ccx, ccy + 29);
  radarCanvas.drawString("W", ccx - 29, ccy);
  radarCanvas.drawString("E", ccx + 29, ccy);
}

static void drawRangeBars() {                           // sağ üst: mesafe dağılımı
  const int bins = 5;
  int counts[bins] = {0};
  for (int i = 0; i < planeCount; i++) {
    int bin = (int)(planes[i].distanceKm / (rangeKm / bins));
    if (bin < 0) bin = 0;
    if (bin >= bins) bin = bins - 1;
    counts[bin]++;
  }

  const int startX = 395, baseY = 62, barW = 10, barGap = 14;
  const int tickH = 3, tickGap = 2, maxTicks = 8;
  char buf[8];

  radarCanvas.setTextDatum(top_left);
  radarCanvas.setTextSize(1);
  radarCanvas.setTextColor(C_GREEN, C_BLACK);
  radarCanvas.drawString("RANGE AC", startX, 12);

  for (int b = 0; b < bins; b++) {
    const int x = startX + b * barGap;
    const int c = counts[b] > maxTicks ? maxTicks : counts[b];
    for (int t = 0; t < c; t++) {
      radarCanvas.fillRect(x, baseY - t * (tickH + tickGap), barW, tickH, C_BRIGHT);
    }
    radarCanvas.drawFastHLine(x, baseY + 7, barW, C_GRID);
  }

  radarCanvas.setTextDatum(top_center);                 // 1., 3. ve 5. dilim
  for (int b = 0; b < bins; b += 2) {
    snprintf(buf, sizeof(buf), "%d", (int)lroundf(rangeInUnit() * (b + 1) / (float)bins));
    radarCanvas.drawString(buf, startX + b * barGap + barW / 2, baseY + 14);
  }
}

static void drawSweepIndicator() {                      // sağ alt: tarama açısı
  const int hx = 430, hy = 420;
  char buf[8];

  radarCanvas.drawCircle(hx, hy, 28, C_GRID);
  radarCanvas.drawCircle(hx, hy, 29, C_DIM);

  const float a = (sweepAngle - 90) * DEG_TO_RAD;
  const int tipX = hx + (int)lroundf(cosf(a) * 23);
  const int tipY = hy + (int)lroundf(sinf(a) * 23);
  radarCanvas.fillTriangle(tipX, tipY,
                           hx + (int)lroundf(cosf(a + 2.45f) * 10), hy + (int)lroundf(sinf(a + 2.45f) * 10),
                           hx + (int)lroundf(cosf(a - 2.45f) * 10), hy + (int)lroundf(sinf(a - 2.45f) * 10),
                           C_BRIGHT);
  radarCanvas.drawLine(hx, hy, tipX, tipY, C_WHITE);
  radarCanvas.fillCircle(hx, hy, 3, C_BRIGHT);

  radarCanvas.setTextDatum(middle_center);
  radarCanvas.setTextSize(2);
  radarCanvas.setTextColor(C_BRIGHT, C_BLACK);
  snprintf(buf, sizeof(buf), "%03d", ((int)sweepAngle) % 360);
  radarCanvas.drawString(buf, hx, hy + 42);

  radarCanvas.setTextSize(1);
  radarCanvas.setTextColor(C_GREEN, C_BLACK);
  radarCanvas.drawString("SWEEP", hx, hy - 38);
}

static void drawRadarFrame() {
  statusFetching = fetchInProgress;
  updateLive();
  drawGrid();
  drawSweep();
  drawRings();
  drawCrossLines();
  drawDistanceLabels();
  drawAngleScale();
  drawAircraftTrails();
  drawTargets();
  drawStatus();
  drawCompass();
  drawRangeBars();
  drawSweepIndicator();
}

// ----- Tuvalden ekrana: yalnızca değişen bölgeler -----
static bool     needFullPush = true;        // bir sonraki karede tüm tuval kopyalansın
static float    shownSweep = 0;             // ekrandaki tarama açısı
static uint8_t  shownState[MAX_PLANES];     // hedeflerin ekrandaki durumu
static int16_t  shownX[MAX_PLANES], shownY[MAX_PLANES];   // ve yeri
static uint32_t shownStatus = 0;            // sol üst köşenin ekrandaki hâli

// Tuvalin yalnızca verilen dikdörtgenini ekrana kopyalar. 4 bitlik pikseller
// küçük bir şerit tamponunda palet tablosuyla RGB565'e çevrilip ekrana yazılır
// (kütüphanenin genel amaçlı palet kopyasından birkaç kat hızlıdır).
//
// Ekran yönü burada elle uygulanır: şeritler her zaman ekranın fiziksel
// satırları boyunca yazılır, tuval ise dönük sırayla okunur. Böylece ekran yan
// dönükken de PSRAM'e yazma satır satır kalır. Çağrılırken lcd döndürülmemiş
// (rotation 0) olmalıdır; bunu presentRadar() ayarlar.
static void pushRect(int x, int y, int w, int h) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > 480) w = 480 - x;
  if (y + h > 480) h = 480 - y;
  if (w <= 0 || h <= 0) return;

  int px0, py0, pw, ph;       // dikdörtgenin ekrandaki (fiziksel) karşılığı
  int ax, ay;                 // fiziksel sol üst köşeye denk gelen tuval pikseli
  int ux, uy, vx, vy;         // fiziksel x / y bir artınca tuvalde gidilen yön
  switch (displayRotation) {
    case 1:  px0 = 480 - y - h; py0 = x;           pw = h; ph = w;
             ax = x;         ay = y + h - 1; ux = 0;  uy = -1; vx = 1;  vy = 0;  break;
    case 2:  px0 = 480 - x - w; py0 = 480 - y - h; pw = w; ph = h;
             ax = x + w - 1; ay = y + h - 1; ux = -1; uy = 0;  vx = 0;  vy = -1; break;
    case 3:  px0 = y;           py0 = 480 - x - w; pw = h; ph = w;
             ax = x + w - 1; ay = y;         ux = 0;  uy = 1;  vx = -1; vy = 0;  break;
    default: px0 = x;           py0 = y;           pw = w; ph = h;
             ax = x;         ay = y;         ux = 1;  uy = 0;  vx = 0;  vy = 1;  break;
  }

  const int STRIP_ROWS = 8;
  static uint16_t strip[480 * STRIP_ROWS];
  const uint8_t* canvas = (const uint8_t*)radarCanvas.getBuffer();
  const int stride = 480 / 2;                           // satır başına bayt (4 bit/piksel)

  for (int row = 0; row < ph; row += STRIP_ROWS) {
    const int n = (ph - row < STRIP_ROWS) ? ph - row : STRIP_ROWS;
    uint16_t* dst = strip;
    for (int r = 0; r < n; r++) {
      int cx = ax + (row + r) * vx;                     // bu fiziksel satırın ilk tuval pikseli
      int cy = ay + (row + r) * vy;
      for (int i = 0; i < pw; i++) {
        const uint8_t b = canvas[cy * stride + (cx >> 1)];        // çift x: üst 4 bit
        *dst++ = pal565[(cx & 1) ? (b & 0x0F) : (b >> 4)];
        cx += ux;
        cy += uy;
      }
    }
    lcd.pushImage(px0, py0 + row, pw, n, strip);
  }
}

// a0..a1 derece (a1 >= a0) arasındaki daire diliminin sınır kutusunu kopyalar
static void pushSector(float a0, float a1) {
  if (a1 - a0 >= 360.0f) {
    pushRect(0, 0, 480, 480);
    return;
  }
  const float rr = R + 2;
  float minX = 0, maxX = 0, minY = 0, maxY = 0;         // merkez her zaman içinde
  // Dilimin iki ucu ve aradaki eksen yönleri (0, 90, 180, 270 ...)
  float a = a0;
  for (;;) {
    const float rad = a * DEG_TO_RAD;
    const float px = sinf(rad) * rr * X_CORR;
    const float py = -cosf(rad) * rr * Y_CORR;
    if (px < minX) minX = px;
    if (px > maxX) maxX = px;
    if (py < minY) minY = py;
    if (py > maxY) maxY = py;
    if (a >= a1) break;
    float next = floorf(a / 90.0f) * 90.0f + 90.0f;     // sıradaki eksen
    a = (next < a1) ? next : a1;
  }
  const int pad = 3;
  const int x0 = CX + (int)floorf(minX) - pad, x1 = CX + (int)ceilf(maxX) + pad;
  const int y0 = CY + (int)floorf(minY) - pad, y1 = CY + (int)ceilf(maxY) + pad;
  pushRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

static uint32_t statusSignature() {
  uint32_t s = (uint32_t)planeCount << 8;
  if (apiOk)          s |= 1;
  if (wifiOk)         s |= 2;
  if (haveResult)     s |= 4;
  if (statusFetching) s |= 8;
  return s ^ ((uint32_t)apiError << 20) ^ (uint32_t)(uintptr_t)sourceName;
}

// Bir hedefin kapladığı alanı kopyalar: nokta, halkalar ve yön çizgisi; etiketliyse yazısı da
static void pushTarget(int x, int y, int state) {
  if (state == T_HIDDEN) return;
  pushRect(x - 15, y - 15, state == T_LABELED ? 82 : 31, 31);
}

// drawRadarFrame() ile çizilen tuvali ekrana yansıtır
static void presentRadar() {
  lcd.setRotation(0);                     // pushRect yönü kendisi uygular
  if (needFullPush) {
    pushRect(0, 0, 480, 480);
    needFullPush = false;
  } else {
    // 1) Tarama izi: eski izin kuyruğundan yeni çizginin ucuna kadar olan dilim
    const float advance = fmodf(sweepAngle - shownSweep + 360.0f, 360.0f);
    pushSector(shownSweep - TRAIL_WIDTH_DEG - 1.0f, shownSweep + advance + 1.0f);

    // 2) Sağ alttaki tarama göstergesi
    pushRect(396, 374, 70, 100);

    // 3) Görünümü ya da yeri değişen hedefler: eski yeri temizlenir, yenisi yazılır
    for (int i = 0; i < planeCount; i++) {
      const int state = liveState[i];
      if (state == shownState[i] && (state == T_HIDDEN || (liveX[i] == shownX[i] && liveY[i] == shownY[i]))) continue;
      pushTarget(shownX[i], shownY[i], shownState[i]);
      pushTarget(liveX[i], liveY[i], state);
    }

    // 4) Sol üstteki durum yazıları
    if (statusSignature() != shownStatus) pushRect(8, 6, 140, 68);
  }

  lcd.setRotation(displayRotation);       // diğer sayfalar kütüphanenin döndürmesini kullanır

  shownSweep = sweepAngle;
  for (int i = 0; i < planeCount; i++) {
    shownState[i] = liveState[i];
    shownX[i] = liveX[i];
    shownY[i] = liveY[i];
  }
  shownStatus = statusSignature();
}

// ---------- Doğrudan ekrana çizilen sayfalar için yardımcılar ----------
static bool inRect(int px, int py, int x, int y, int w, int h) {
  return px >= x && px < x + w && py >= y && py < y + h;
}

// Çerçeveli düğme; "active" ise içi dolu çizilir
static void uiButton(int x, int y, int w, int h, const char* label, bool active) {
  lcd.fillRect(x, y, w, h, active ? green : (uint16_t)TFT_BLACK);
  lcd.drawRect(x, y, w, h, greenBright);
  lcd.setTextDatum(middle_center);
  lcd.setTextSize(2);
  lcd.setTextColor(active ? (uint16_t)TFT_BLACK : greenBright, active ? green : (uint16_t)TFT_BLACK);
  lcd.drawString(label, x + w / 2, y + h / 2);
}

// ---------- Bilgi paneli: yalnızca 800x480'de, radarın sağında ----------
static void drawAircraftList() {
  const int boxX = info.x + 10;
  const int boxW = info.w - 20;
  const int topY = info.y + 10;
  const int botY = info.y + info.locY - 10;
  char buf[16];

  lcd.fillRect(boxX, topY, boxW, botY - topY, TFT_BLACK);

  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString("DETECTED AIRCRAFT", info.x + info.w / 2, topY + 2);

  if (planeCount == 0) {
    lcd.setTextSize(info.textSize);
    lcd.setTextColor(greenDim, TFT_BLACK);
    lcd.drawString("NO AIRCRAFT IN RANGE", info.x + info.w / 2, info.y + info.listTop + 16);
    return;
  }

  // En yakın "rows" uçağı mesafeye göre sıralı seç (küçük ekleme sıralaması)
  int idx[16];
  int n = 0;
  const int maxRows = info.rows < 16 ? info.rows : 16;
  for (int i = 0; i < planeCount; i++) {
    int j = n;
    while (j > 0 && planes[i].distanceKm < planes[idx[j - 1]].distanceKm) j--;
    if (j >= maxRows) continue;
    if (n < maxRows) n++;
    for (int k = n - 1; k > j; k--) idx[k] = idx[k - 1];
    idx[j] = i;
  }

  lcd.setTextDatum(top_left);
  lcd.setTextSize(info.textSize);

  int y = info.y + info.listTop;
  for (int row = 0; row < n; row++, y += info.rowH) {
    const AircraftPoint& p = planes[idx[row]];

    lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%.8s", p.flight[0] ? p.flight : "UNKNOWN");
    lcd.drawString(buf, boxX + info.colCall, y);

    lcd.setTextColor(TFT_WHITE, TFT_BLACK);
    fmtDistance(buf, sizeof(buf), p.distanceKm);
    lcd.drawString(buf, boxX + info.colDist, y);

    if (p.onGround)             snprintf(buf, sizeof(buf), "GND");
    else if (p.altitudeFt >= 0) fmtAltitude(buf, sizeof(buf), p.altitudeFt);
    else                        snprintf(buf, sizeof(buf), "---ft");
    lcd.drawString(buf, boxX + info.colAlt, y);

    fmtSpeed(buf, sizeof(buf), p.speedKt);
    lcd.drawString(buf, boxX + info.colSpd, y);

    lcd.setTextColor(green, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%.5s", p.typeCode);
    lcd.drawString(buf, boxX + info.colType, y);

    uint8_t r, g, b;
    altitudeRGB(p.altitudeFt, r, g, b);
    lcd.fillCircle(boxX + info.colDot, y + 4 * info.textSize, info.dotR, lcd.color565(r, g, b));

    lcd.drawFastHLine(boxX, y + info.lineDy, boxW, greenDark);
  }
}

static void drawLocationPanel() {
  const int boxY = info.y + info.locY;
  const int midX = info.x + info.w / 2;
  char buf[32];

  lcd.fillRect(info.x + 10, boxY, info.w - 20, 60, TFT_BLACK);
  lcd.drawFastHLine(info.x + 10, boxY - 10, info.w - 20, greenDark);

  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(homeName, midX, boxY);

  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  snprintf(buf, sizeof(buf), "%.4f / %.4f", homeLat, homeLon);
  lcd.drawString(buf, midX, boxY + 32);
}

static void drawTimePanel() {
  const int boxY = info.y + info.timeY;
  const int midX = info.x + info.w / 2;
  char buf[12];

  lcd.fillRect(info.x + 18, boxY + 14, info.w - 36, 54, TFT_BLACK);
  lcd.drawFastHLine(info.x + 10, boxY - 17, info.w - 20, greenDark);

  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString("TIME:", midX, boxY - 7);

  // getLocalTime() saat henüz alınmadıysa saniyelerce bekletir; time() bekletmez
  const time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  if (t.tm_year > 120) snprintf(buf, sizeof(buf), "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  else                 snprintf(buf, sizeof(buf), "--:--:--");

  lcd.setTextSize(5);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(buf, midX, boxY + 22);
}

static void drawInfoPanel() {
  lcd.fillRect(info.x, info.y, info.w, info.h, TFT_BLACK);
  lcd.drawRect(info.x, info.y, info.w, info.h, green);
  drawAircraftList();
  drawLocationPanel();
  drawTimePanel();
}

// ---------- Uçak listesi sayfası (480x480) ----------
// Satırlar parmakla seçilebilecek yükseklikte; satıra dokununca o uçağın
// ayrıntı sayfası açılır. Uçaklar yakından uzağa sıralıdır, < > sayfa değiştirir.
const int LIST_ROWS = 10, LIST_ROW_Y0 = 56, LIST_ROW_H = 32;
const int LB_Y = 8, LB_H = 40;                          // üst çubuktaki düğmeler
const int LB_RADAR_X = 8,   LB_RADAR_W = 92;
const int LB_PREV_X  = 108, LB_PREV_W  = 52;
const int LB_NEXT_X  = 320, LB_NEXT_W  = 52;
const int LB_MENU_X  = 380, LB_MENU_W  = 92;
const int LIST_FOOT_Y = 382;                            // konum ve saat

uint8_t listOrder[MAX_PLANES];        // uçak numaraları, yakından uzağa
int     listPage = 0;

static void sortPlanesByDistance() {
  for (int i = 0; i < planeCount; i++) {                // küçük dizi: ekleme sıralaması
    int j = i;
    while (j > 0 && planes[listOrder[j - 1]].distanceKm > planes[i].distanceKm) {
      listOrder[j] = listOrder[j - 1];
      j--;
    }
    listOrder[j] = (uint8_t)i;
  }
}

static int listPageCount() { return planeCount > 0 ? (planeCount + LIST_ROWS - 1) / LIST_ROWS : 1; }

static void drawListRows() {
  char buf[40];
  sortPlanesByDistance();
  if (listPage >= listPageCount()) listPage = listPageCount() - 1;
  if (listPage < 0) listPage = 0;
  const int first = listPage * LIST_ROWS;
  const int last  = (first + LIST_ROWS < planeCount) ? first + LIST_ROWS : planeCount;

  // Üst çubuğun ortası: hangi uçakların göründüğü ("1-10/38")
  const int midX = LB_PREV_X + LB_PREV_W + 2;
  lcd.fillRect(midX, LB_Y, LB_NEXT_X - midX - 2, LB_H, TFT_BLACK);
  if (planeCount > 0) snprintf(buf, sizeof(buf), "%d-%d/%d", first + 1, last, planeCount);
  else                snprintf(buf, sizeof(buf), "NO AIRCRAFT");
  lcd.setTextDatum(middle_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(buf, 240, LB_Y + LB_H / 2);

  lcd.fillRect(MARGIN + 1, LIST_ROW_Y0 - 2, 468, LIST_ROWS * LIST_ROW_H + 2, TFT_BLACK);
  lcd.setTextDatum(top_left);
  for (int k = first; k < last; k++) {
    const AircraftPoint& p = planes[listOrder[k]];
    const int y = LIST_ROW_Y0 + (k - first) * LIST_ROW_H + 7;

    lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%.8s", p.flight[0] ? p.flight : "UNKNOWN");
    lcd.drawString(buf, 14, y);

    lcd.setTextColor(TFT_WHITE, TFT_BLACK);
    fmtDistance(buf, sizeof(buf), p.distanceKm);
    lcd.drawString(buf, 118, y);

    if (p.onGround)             snprintf(buf, sizeof(buf), "GND");
    else if (p.altitudeFt >= 0) fmtAltitude(buf, sizeof(buf), p.altitudeFt);
    else                        snprintf(buf, sizeof(buf), "---");
    lcd.drawString(buf, 192, y);

    fmtSpeed(buf, sizeof(buf), p.speedKt);
    lcd.drawString(buf, 290, y);

    lcd.setTextColor(green, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%.4s", p.typeCode);
    lcd.drawString(buf, 376, y);

    uint8_t r, g, b;
    altitudeRGB(p.altitudeFt, r, g, b);
    lcd.fillCircle(454, y + 8, 6, lcd.color565(r, g, b));

    lcd.drawFastHLine(12, y + LIST_ROW_H - 9, 456, greenDark);
  }
}

static void drawListFooter() {
  char buf[48];
  lcd.fillRect(MARGIN + 1, LIST_FOOT_Y, 468, 20, TFT_BLACK);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  snprintf(buf, sizeof(buf), "%.16s  %.3f / %.3f", homeName, homeLat, homeLon);
  lcd.drawString(buf, 240, LIST_FOOT_Y + 2);

  // getLocalTime() saat henüz alınmadıysa saniyelerce bekletir; time() bekletmez
  const time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  if (t.tm_year > 120) snprintf(buf, sizeof(buf), "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  else                 snprintf(buf, sizeof(buf), "--:--:--");
  lcd.setTextSize(4);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(buf, 240, LIST_FOOT_Y + 32);
}

static void drawListPage() {
  lcd.fillScreen(TFT_BLACK);
  lcd.drawRect(MARGIN, MARGIN, 470, 470, green);
  uiButton(LB_RADAR_X, LB_Y, LB_RADAR_W, LB_H, "RADAR", false);
  uiButton(LB_PREV_X,  LB_Y, LB_PREV_W,  LB_H, "<", false);
  uiButton(LB_NEXT_X,  LB_Y, LB_NEXT_W,  LB_H, ">", false);
  uiButton(LB_MENU_X,  LB_Y, LB_MENU_W,  LB_H, "MENU", false);
  drawListRows();
  drawListFooter();
}

// ============================================================================
// [6] DOKUNMATİK ARAYÜZ: menü, WiFi kurulumu, ekran klavyesi  (480x480 ekran)
// ============================================================================
#define FW_VERSION "2.2"

// ---------- Çalışma modu ve harita ayarları ----------
// Cihaz iki moddan birinde çalışır: uçak radarı ya da APRS haritası. Hangisi
// açıksa veriyi yalnızca o çeker (dahili bellek ikisine birden yetmez).
enum { MODE_RADAR = 0, MODE_APRS };
static uint8_t appMode = MODE_RADAR;

const int MAP_ZOOM_MIN = 6, MAP_ZOOM_MAX = 13;
static int     mapZoom   = 9;                         // OSM yakınlık düzeyi
static uint8_t mapDimIdx = 2;                         // MAP_DIM içindeki sıra
static const uint8_t MAP_DIM[4] = {100, 70, 50, 35};  // harita parlaklığı (%)
static bool    aprsLabels  = true;                    // haritada çağrı işareti yazıları
static uint8_t aprsKeepIdx = 1;                       // APRS_KEEP_H içindeki sıra
static const uint8_t APRS_KEEP_H[4] = {1, 3, 6, 12};  // duyulmayan istasyon kaç saat tutulur

// Kendi konumumuzu ağa bildirme (beacon). Varsayılan kapalıdır; açılmadan cihaz
// hiçbir şey göndermez. Konum, LOCATION ayarındaki noktadır.
static bool    beaconOn     = false;
static bool    beaconExact  = false;                  // false: 1 dakikalık belirsizlik (yaklaşık 1-2 km)
static uint8_t beaconSymIdx = 0;                      // BEACON_SYM içindeki sıra
static uint8_t beaconIntIdx = 1;                      // BEACON_MIN içindeki sıra
static char    beaconComment[37] = "EV-Board APRS display";
static char    beaconStatus[41]  = "";                // boşsa durum paketi gönderilmez
static const uint8_t BEACON_MIN[3] = {15, 30, 60};    // gönderim aralığı (dakika)
static const char* const BEACON_SYM[4]      = {"/-", "/y", "/I", "/L"};      // APRS simge tablosu + kodu
static const char* const BEACON_SYM_NAME[4] = {"HOUSE", "HOUSE + YAGI", "TCP-IP", "PC USER"};

// ---------- Kalıcı ayarlar: cihazın kendi belleğinde (NVS) saklanır ----------
// Yeni yazılım yüklendiğinde silinmez; bu yüzden WiFi bilgisini bir kez
// ekrandan girmek yeterlidir.
static Preferences prefs;
static char cfgSsid[33] = "";
static char cfgPass[65] = "";
static char cfgCall[10] = "";             // APRS-IS girişinde kullanılan çağrı işareti

static void loadSettings() {
  initDefaultSettings();                  // kayıt yoksa dosyadaki başlangıç değerleri geçerli
  prefs.begin("airradar", false);
  if (prefs.isKey("ssid")) prefs.getString("ssid", cfgSsid, sizeof(cfgSsid));
  if (prefs.isKey("pass")) prefs.getString("pass", cfgPass, sizeof(cfgPass));
  if (prefs.isKey("name")) prefs.getString("name", homeName, sizeof(homeName));
  if (prefs.isKey("call")) prefs.getString("call", cfgCall, sizeof(cfgCall));
  homeLat         = prefs.getDouble("lat", homeLat);
  homeLon         = prefs.getDouble("lon", homeLon);
  rangeIdx        = prefs.getUChar("range", (uint8_t)rangeIdx);
  unitDist        = prefs.getUChar("udist", 0);
  unitAlt         = prefs.getUChar("ualt", 0);
  unitSpd         = prefs.getUChar("uspd", 0);
  displayRotation = prefs.getUChar("rot", 0) & 3;
  labelMode       = prefs.getUChar("labels", LABELS_LONG);
  showTrails      = prefs.getUChar("trails", 1) != 0;
  smoothMotion    = prefs.getUChar("smooth", 1) != 0;
  appMode         = prefs.getUChar("mode", MODE_RADAR) ? MODE_APRS : MODE_RADAR;
  mapZoom         = prefs.getUChar("mzoom", 9);
  mapDimIdx       = prefs.getUChar("mdim", 2) & 3;
  aprsLabels      = prefs.getUChar("alabel", 1) != 0;
  aprsKeepIdx     = prefs.getUChar("akeep", 1) & 3;
  beaconOn        = prefs.getUChar("bcn", 0) != 0;
  beaconExact     = prefs.getUChar("bexact", 0) != 0;
  beaconSymIdx    = prefs.getUChar("bsym", 0) & 3;
  beaconIntIdx    = prefs.getUChar("bint", 1) % 3;
  if (prefs.isKey("bcmt"))  prefs.getString("bcmt", beaconComment, sizeof(beaconComment));
  if (prefs.isKey("bstat")) prefs.getString("bstat", beaconStatus, sizeof(beaconStatus));
  prefs.end();
  if (mapZoom < MAP_ZOOM_MIN || mapZoom > MAP_ZOOM_MAX) mapZoom = 9;
  if (labelMode > LABELS_ALWAYS) labelMode = LABELS_LONG;

  // Bozuk ya da eski bir kayıt ekranı kilitlemesin
  if (rangeIdx < 0 || rangeIdx >= RANGE_STEPS) rangeIdx = 2;
  if (!(homeLat >= -90.0 && homeLat <= 90.0) || !(homeLon >= -180.0 && homeLon <= 180.0)) {
    homeLat = HOME_LAT;
    homeLon = HOME_LON;
  }
  unitDist &= 1;
  unitAlt  &= 1;
  unitSpd  &= 1;
  updateRangeKm();

  if (!cfgSsid[0] && WIFI_SSID[0]) {      // ekrandan ayar yapılmadıysa dosyadaki değerler
    snprintf(cfgSsid, sizeof(cfgSsid), "%s", WIFI_SSID);
    snprintf(cfgPass, sizeof(cfgPass), "%s", WIFI_PASS);
  }
}

// WiFi dışındaki ayarları kaydeder (her değişiklikte çağrılır)
static void saveSettings() {
  prefs.begin("airradar", false);
  prefs.putString("name", homeName);
  prefs.putString("call", cfgCall);
  prefs.putDouble("lat", homeLat);
  prefs.putDouble("lon", homeLon);
  prefs.putUChar("range", (uint8_t)rangeIdx);
  prefs.putUChar("udist", unitDist);
  prefs.putUChar("ualt", unitAlt);
  prefs.putUChar("uspd", unitSpd);
  prefs.putUChar("rot", (uint8_t)displayRotation);
  prefs.putUChar("labels", labelMode);
  prefs.putUChar("trails", showTrails ? 1 : 0);
  prefs.putUChar("smooth", smoothMotion ? 1 : 0);
  prefs.putUChar("mode", appMode);
  prefs.putUChar("mzoom", (uint8_t)mapZoom);
  prefs.putUChar("mdim", mapDimIdx);
  prefs.putUChar("alabel", aprsLabels ? 1 : 0);
  prefs.putUChar("akeep", aprsKeepIdx);
  prefs.putUChar("bcn", beaconOn ? 1 : 0);
  prefs.putUChar("bexact", beaconExact ? 1 : 0);
  prefs.putUChar("bsym", beaconSymIdx);
  prefs.putUChar("bint", beaconIntIdx);
  prefs.putString("bcmt", beaconComment);
  prefs.putString("bstat", beaconStatus);
  prefs.end();
}

static void saveWifiSettings() {
  prefs.begin("airradar", false);
  prefs.putString("ssid", cfgSsid);
  prefs.putString("pass", cfgPass);
  prefs.end();
}

// ---------- Ortak çizim yardımcıları ----------
static void showMessage(const char* line1, const char* line2) {
  lcd.fillScreen(TFT_BLACK);
  lcd.setTextDatum(middle_center);
  lcd.setTextSize(2);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.drawString(line1, lcd.width() / 2, lcd.height() / 2 - 14);
  if (line2) lcd.drawString(line2, lcd.width() / 2, lcd.height() / 2 + 14);
}

static void uiTitle(const char* title) {
  lcd.fillScreen(TFT_BLACK);
  lcd.drawRect(MARGIN, MARGIN, 470, 470, green);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(title, 240, 17);
  lcd.drawFastHLine(15, 44, 450, greenDark);
}

static void uiCenterText(const char* text, int y, uint16_t color) {
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(color, TFT_BLACK);
  lcd.drawString(text, 240, y);
}

// ---------- Menü ----------
const int MENU_X = 90, MENU_W = 300, MENU_H = 52, MENU_Y0 = 142, MENU_DY = 62;
enum { MENU_MODE = 0, MENU_SETTINGS, MENU_WIFI, MENU_TOUCH, MENU_BACK, MENU_ITEMS };

static void drawMenuStatus() {            // WiFi durumu; saniyede bir yenilenir
  char buf[48];
  lcd.fillRect(15, 58, 450, 78, TFT_BLACK);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  if (WiFi.status() == WL_CONNECTED) {
    snprintf(buf, sizeof(buf), "WiFi: %.26s", WiFi.SSID().c_str());
    lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
    lcd.drawString(buf, 240, 62);
    snprintf(buf, sizeof(buf), "%s  %d dBm", WiFi.localIP().toString().c_str(), (int)WiFi.RSSI());
    lcd.setTextColor(TFT_WHITE, TFT_BLACK);
    lcd.drawString(buf, 240, 88);
  } else {
    lcd.setTextColor(lcd.color565(255, 80, 80), TFT_BLACK);
    lcd.drawString("WiFi: NOT CONNECTED", 240, 62);
    if (cfgSsid[0]) {
      snprintf(buf, sizeof(buf), "(%.28s)", cfgSsid);
      lcd.setTextColor(greenDim, TFT_BLACK);
      lcd.drawString(buf, 240, 88);
    }
  }
  if (appMode == MODE_RADAR && apiOk) {
    snprintf(buf, sizeof(buf), "Data: %s, %d aircraft", sourceName, planeCount);
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(buf, 240, 114);
  }
}

static void drawMenu() {
  uiTitle("MENU");
  drawMenuStatus();
  uiButton(MENU_X, MENU_Y0 + MENU_MODE     * MENU_DY, MENU_W, MENU_H, appMode == MODE_APRS ? "AIRCRAFT RADAR" : "APRS MAP", false);
  uiButton(MENU_X, MENU_Y0 + MENU_SETTINGS * MENU_DY, MENU_W, MENU_H, "SETTINGS", false);
  uiButton(MENU_X, MENU_Y0 + MENU_WIFI     * MENU_DY, MENU_W, MENU_H, "WIFI SETUP", false);
  uiButton(MENU_X, MENU_Y0 + MENU_TOUCH    * MENU_DY, MENU_W, MENU_H, "TOUCH TEST", false);
  uiButton(MENU_X, MENU_Y0 + MENU_BACK     * MENU_DY, MENU_W, MENU_H, "BACK", false);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(1);
  lcd.setTextColor(greenDim, TFT_BLACK);
  lcd.drawString("EV-Board Air Radar v" FW_VERSION, 240, 456);
}

// ---------- Ayarlar ve konum sayfaları ----------
// İkisi de aynı satır düzenini kullanır: solda ad, sağda değer; satıra dokununca
// değer değişir ya da düzenleme ekranı açılır.
const int SET_X = 20, SET_W = 440, SET_Y0 = 54, SET_H = 44, SET_DY = 49;
const int SET_BACK_X = 150, SET_BACK_Y = 404, SET_BACK_W = 180, SET_BACK_H = 60;
// Ayarlar sayfası hangi moddaysa onun ayarlarını gösterir (ikisinde de 7 satır)
enum { SET_LOCATION = 0, SET_RANGE, SET_ROTATION, SET_UNITS, SET_LABELS, SET_TRAILS, SET_MOTION, SET_ROWS };                    // uçak radarı
enum { ASET_LOCATION = 0, ASET_CALLSIGN, ASET_BEACON, ASET_ROTATION, ASET_BRIGHT, ASET_LABELS, ASET_KEEP, ASET_ROWS };          // APRS

// Birim takımları: (mesafe, irtifa, hız). Tek tek seçmek yerine üç hazır takım.
const int UNIT_PRESETS = 3;
static const uint8_t UNIT_PRESET[UNIT_PRESETS][3] = {{0, 0, 0}, {1, 0, 0}, {0, 1, 1}};
static const char* const UNIT_PRESET_NAME[UNIT_PRESETS] = {"km / ft / kt", "NM / ft / kt", "km / m / km/h"};

static int unitPreset() {
  for (int i = 0; i < UNIT_PRESETS; i++) {
    if (UNIT_PRESET[i][0] == unitDist && UNIT_PRESET[i][1] == unitAlt && UNIT_PRESET[i][2] == unitSpd) return i;
  }
  return -1;                              // eski sürümden kalan başka bir birleşim
}
enum { LOC_NAME = 0, LOC_LAT, LOC_LON, LOC_ROWS };

static void drawValueRow(int row, const char* label, const char* value) {
  const int y = SET_Y0 + row * SET_DY;
  lcd.fillRect(SET_X, y, SET_W, SET_H, TFT_BLACK);
  lcd.drawRect(SET_X, y, SET_W, SET_H, greenDim);
  lcd.setTextSize(2);
  lcd.setTextDatum(middle_left);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(label, SET_X + 12, y + SET_H / 2);
  lcd.setTextDatum(middle_right);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(value, SET_X + SET_W - 12, y + SET_H / 2);
}

static void drawSettingRow(int row) {
  char v[24];
  if (appMode == MODE_APRS) {
    switch (row) {
      case ASET_LOCATION: snprintf(v, sizeof(v), "%.16s >", homeName);                       drawValueRow(row, "LOCATION", v);       break;
      case ASET_CALLSIGN: snprintf(v, sizeof(v), "%s >", cfgCall[0] ? cfgCall : "(not set)"); drawValueRow(row, "CALLSIGN", v);       break;
      case ASET_ROTATION: snprintf(v, sizeof(v), "%d deg", displayRotation * 90);            drawValueRow(row, "ROTATION", v);       break;
      case ASET_BRIGHT:   snprintf(v, sizeof(v), "%d %%", MAP_DIM[mapDimIdx]);                drawValueRow(row, "MAP BRIGHTNESS", v); break;
      case ASET_LABELS:   drawValueRow(row, "CALLSIGN LABELS", aprsLabels ? "ON" : "OFF");    break;
      case ASET_BEACON:   drawValueRow(row, "BEACON", beaconOn ? "ON >" : "OFF >");            break;
      default:            snprintf(v, sizeof(v), "%d h", APRS_KEEP_H[aprsKeepIdx]);           drawValueRow(row, "KEEP STATIONS", v);  break;
    }
    return;
  }
  switch (row) {
    case SET_LOCATION: snprintf(v, sizeof(v), "%.16s >", homeName);                              drawValueRow(row, "LOCATION", v); break;
    case SET_RANGE:    snprintf(v, sizeof(v), "%d %s", rangeInUnit(), unitDist ? "NM" : "km");   drawValueRow(row, "RANGE", v);    break;
    case SET_ROTATION: snprintf(v, sizeof(v), "%d deg", displayRotation * 90);                   drawValueRow(row, "ROTATION", v); break;
    case SET_UNITS:    drawValueRow(row, "UNITS", unitPreset() >= 0 ? UNIT_PRESET_NAME[unitPreset()] : "custom");  break;
    case SET_LABELS:   drawValueRow(row, "LABELS", labelMode == LABELS_SHORT ? "SHORT" : labelMode == LABELS_LONG ? "LONG" : "ALWAYS"); break;
    case SET_TRAILS:   drawValueRow(row, "TRAILS", showTrails ? "ON" : "OFF");            break;
    default:           drawValueRow(row, "MOTION", smoothMotion ? "SMOOTH" : "STEPS");    break;
  }
}

static void drawSettings() {
  uiTitle(appMode == MODE_APRS ? "APRS SETTINGS" : "RADAR SETTINGS");
  for (int i = 0; i < SET_ROWS; i++) drawSettingRow(i);
  uiButton(SET_BACK_X, SET_BACK_Y, SET_BACK_W, SET_BACK_H, "BACK", false);
}

static void drawLocationRow(int row) {
  char v[24];
  if (row == LOC_NAME)      { snprintf(v, sizeof(v), "%.16s", homeName); drawValueRow(row, "NAME", v); }
  else if (row == LOC_LAT)  { snprintf(v, sizeof(v), "%.4f", homeLat);   drawValueRow(row, "LATITUDE", v); }
  else                      { snprintf(v, sizeof(v), "%.4f", homeLon);   drawValueRow(row, "LONGITUDE", v); }
}

static void drawLocation() {
  uiTitle("LOCATION");
  for (int i = 0; i < LOC_ROWS; i++) drawLocationRow(i);
  uiCenterText("Decimal degrees, e.g. 41.0082", 222, green);
  uiCenterText("South and West are negative.", 248, green);
  uiCenterText("This is the centre of the radar", 300, greenDim);
  uiCenterText("and of the APRS map.", 324, greenDim);
  uiButton(SET_BACK_X, SET_BACK_Y, SET_BACK_W, SET_BACK_H, "BACK", false);
}

// "41.0082" ya da "41,0082" gibi bir yazıyı sayıya çevirir; sınır dışıysa false
static bool parseCoordinate(const char* text, double limit, double& out) {
  char tmp[24];
  snprintf(tmp, sizeof(tmp), "%.23s", text);
  for (char* c = tmp; *c; c++) {
    if (*c == ',') *c = '.';
  }
  if (!tmp[0]) return false;
  char* end = nullptr;
  const double v = strtod(tmp, &end);
  if (end == tmp || *end != '\0') return false;
  if (!(v >= -limit && v <= limit)) return false;
  out = v;
  return true;
}

// Ekran yönünü uygular (kütüphanenin döndürmesi + radarın piksel oranı)
static void applyRotation() {
  lcd.setRotation(displayRotation);
  applyAspect();
}

// Fiziksel dokunma konumunu döndürülmüş ekranın koordinatına çevirir
static void touchToScreen(int& x, int& y) {
  const int px = x, py = y;
  switch (displayRotation) {
    case 1: x = py;       y = 479 - px; break;
    case 2: x = 479 - px; y = 479 - py; break;
    case 3: x = 479 - py; y = px;       break;
    default: break;
  }
}

// ---------- Uçak ayrıntı sayfası ----------
// Listede bir satıra dokununca açılır. Seçili uçak ICAO koduyla izlenir ve
// her veri güncellemesinde sayfa yenilenir.
const int DET_ROW_Y0 = 136, DET_ROW_H = 27, DET_ROWS = 9, DET_VALUE_X = 168;
const int DET_BTN_Y = 398, DET_BTN_H = 62;
const int DET_BACK_X = 20, DET_BACK_W = 210, DET_TRACK_X = 250, DET_TRACK_W = 210;

static AircraftPoint selPlane;            // seçili uçağın son bilinen verisi
static bool selLost = false;              // son güncellemede artık yoktu
static bool detailFromRadar = false;      // BACK nereye dönecek

// buf'taki yazının sonuna biçimli yazı ekler (taşırmadan)
static void appendf(char* buf, size_t size, const char* fmt, ...) {
  const size_t len = strlen(buf);
  if (len + 1 >= size) return;
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf + len, size - len, fmt, args);
  va_end(args);
}

// ADS-B "emitter category" kodunun anlamı
static const char* categoryName(const char* code) {
  static const char* const A[8] = {"", "LIGHT", "SMALL", "LARGE", "HIGH VORTEX", "HEAVY", "HIGH PERF", "HELICOPTER"};
  static const char* const B[8] = {"", "GLIDER", "BALLOON", "PARACHUTE", "ULTRALIGHT", "", "DRONE", "SPACE"};
  const int n = (code[0] && code[1] >= '0' && code[1] <= '7') ? code[1] - '0' : 0;
  if (code[0] == 'A') return A[n];
  if (code[0] == 'B') return B[n];
  return "";
}

static void detailRow(int row, const char* label, const char* value, uint16_t color) {
  const int y = DET_ROW_Y0 + row * DET_ROW_H;
  lcd.fillRect(12, y, 456, DET_ROW_H - 2, TFT_BLACK);
  lcd.setTextDatum(top_left);
  lcd.setTextSize(2);
  lcd.setTextColor(green, TFT_BLACK);
  lcd.drawString(label, 18, y + 4);
  lcd.setTextColor(color, TFT_BLACK);
  lcd.drawString(value, DET_VALUE_X, y + 4);
}

// Üst bölüm: kim olduğu (çağrı adı, tescil, tip, havayolu) ve güzergâhı
static void drawDetailHeader() {
  const AircraftPoint& p = selPlane;
  const uint16_t red = lcd.color565(255, 80, 80);
  char buf[64];

  // Sorgu sonucu arka plan göreviyle paylaşılıyor: kilit altında kopyala
  int   rState = ROUTE_NONE;
  char  airline[28] = "", from[5] = "", to[5] = "", fromCity[14] = "", toCity[14] = "";
  char  acType[6] = "", acDesc[36] = "", owner[26] = "";
  float fromLat = 0, fromLon = 0, toLat = 0, toLon = 0;
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  if (strcmp(routeHex, p.hex) == 0 && strcmp(routeCallsign, p.callsign) == 0) {
    rState = routeState;
    snprintf(airline,  sizeof(airline),  "%s", routeAirline);
    snprintf(from,     sizeof(from),     "%s", routeFrom);
    snprintf(to,       sizeof(to),       "%s", routeTo);
    snprintf(fromCity, sizeof(fromCity), "%s", routeFromCity);
    snprintf(toCity,   sizeof(toCity),   "%s", routeToCity);
    snprintf(acType,   sizeof(acType),   "%s", routeAcType);
    snprintf(acDesc,   sizeof(acDesc),   "%s", routeAcDesc);
    snprintf(owner,    sizeof(owner),    "%s", routeOwner);
    fromLat = routeFromLat;
    fromLon = routeFromLon;
    toLat   = routeToLat;
    toLon   = routeToLon;
  }
  xSemaphoreGive(dataMutex);

  // Canlı veride tip yoksa veritabanındaki kullanılır
  const bool liveType = p.desc[0] != '\0';
  const char* typeCode = liveType ? p.typeCode : acType;
  const char* typeDesc = liveType ? p.desc : acDesc;

  lcd.fillRect(12, 8, 456, 120, TFT_BLACK);
  lcd.setTextDatum(top_center);

  lcd.setTextSize(3);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(p.flight[0] ? p.flight : "UNKNOWN", 240, 10);

  lcd.setTextSize(2);
  // Tescil, tip ve ICAO kodu; çağrı adı yerine zaten yazılmış olan tekrar edilmez
  buf[0] = '\0';
  if (p.reg[0] && strcmp(p.reg, p.flight) != 0) appendf(buf, sizeof(buf), "%s  ", p.reg);
  if (typeCode[0])                              appendf(buf, sizeof(buf), "%s  ", typeCode);
  if (p.hex[0] && strcmp(p.hex, p.flight) != 0) appendf(buf, sizeof(buf), "%s", p.hex);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.drawString(buf, 240, 42);

  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(typeDesc[0] ? typeDesc : "(type unknown)", 240, 64);

  // Havayolu: çağrı adının ön ekinden; yoksa veritabanından; o da yoksa sahibi
  const char* known = airlineFromCallsign(p.callsign);
  if (p.military) {
    lcd.setTextColor(red, TFT_BLACK);
    lcd.drawString("MILITARY", 240, 86);
  } else if (known[0]) {
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(known, 240, 86);
  } else if (rState == ROUTE_OK && airline[0]) {
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(airline, 240, 86);
  } else if (p.owner[0]) {
    if (p.year > 0) snprintf(buf, sizeof(buf), "%.25s (%d)", p.owner, p.year);
    else            snprintf(buf, sizeof(buf), "%.25s", p.owner);
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(buf, 240, 86);
  } else if (owner[0]) {
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(owner, 240, 86);
  }

  // Güzergâh: "IST Istanbul > LHR London". Kayıt uçağın gerçek konumu ve
  // yönüyle bağdaşmıyorsa yanlış bilgi göstermektense gösterilmez.
  lcd.setTextColor(greenDim, TFT_BLACK);
  if (rState == ROUTE_OK) {
    if (routePlausible(p.lat, p.lon, p.trackDeg, p.speedKt, p.onGround, fromLat, fromLon, toLat, toLon)) {
      snprintf(buf, sizeof(buf), "%.4s %.13s > %.4s %.13s", from, fromCity, to, toCity);
      lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
      lcd.drawString(buf, 240, 108);
    } else {
      lcd.drawString("no reliable route data", 240, 108);
    }
  } else if (rState == ROUTE_LOADING) {
    lcd.drawString("looking up route...", 240, 108);
  } else if (rState == ROUTE_UNKNOWN) {
    lcd.drawString(p.callsign[0] ? "route not in database" : "no callsign, no route", 240, 108);
  } else if (rState == ROUTE_ERROR) {
    lcd.drawString("route lookup failed", 240, 108);
  }
  lcd.drawFastHLine(15, 130, 450, greenDark);
}

// Alt bölüm: uçuş verileri (her güncellemede yeniden yazılır)
static void drawDetailRows() {
  const AircraftPoint& p = selPlane;
  const uint16_t red = lcd.color565(255, 80, 80);
  char v[56], a[16];

  // İrtifa ve dikey hız
  if (p.onGround)             snprintf(v, sizeof(v), "ON GROUND");
  else if (p.altitudeFt < 0)  snprintf(v, sizeof(v), "---");
  else {
    fmtAltitude(a, sizeof(a), p.altitudeFt);
    if (p.vertRateFpm == NO_VALUE || abs(p.vertRateFpm) < 100) snprintf(v, sizeof(v), "%.15s  level", a);
    else if (unitAlt) snprintf(v, sizeof(v), "%.15s  %+.1fm/s", a, p.vertRateFpm * 0.00508f);
    else              snprintf(v, sizeof(v), "%.15s  %+dfpm", a, p.vertRateFpm);
  }
  detailRow(0, "ALTITUDE", v, TFT_WHITE);

  if (p.selAltFt != NO_VALUE) fmtAltitude(v, sizeof(v), p.selAltFt);
  else                        snprintf(v, sizeof(v), "---");
  detailRow(1, "SEL ALT", v, TFT_WHITE);

  fmtSpeed(v, sizeof(v), p.speedKt);
  if (p.iasKt != NO_VALUE) appendf(v, sizeof(v), "  IAS %d", p.iasKt);
  if (p.mach >= 0)         appendf(v, sizeof(v), "  M%.2f", p.mach);
  detailRow(2, "SPEED", v, TFT_WHITE);

  if (p.trackDeg >= 0) snprintf(v, sizeof(v), "%03d deg", ((int)lroundf(p.trackDeg)) % 360);
  else                 snprintf(v, sizeof(v), "---");
  detailRow(3, "TRACK", v, TFT_WHITE);

  // Transponder kodu; acil durum kodları kırmızı yazılır
  const bool emergency = (p.emergency[0] && strcmp(p.emergency, "none") != 0) ||
                         strcmp(p.squawk, "7500") == 0 || strcmp(p.squawk, "7600") == 0 || strcmp(p.squawk, "7700") == 0;
  if (!p.squawk[0])   snprintf(v, sizeof(v), "---");
  else if (emergency) snprintf(v, sizeof(v), "%.4s  EMERGENCY", p.squawk);
  else                snprintf(v, sizeof(v), "%.4s", p.squawk);
  detailRow(4, "SQUAWK", v, emergency ? red : (uint16_t)TFT_WHITE);

  fmtDistance(a, sizeof(a), p.distanceKm);
  snprintf(v, sizeof(v), "%.15s  BRG %03d", a, ((int)lroundf(p.bearingDeg)) % 360);
  detailRow(5, "DISTANCE", v, TFT_WHITE);

  snprintf(v, sizeof(v), "%.4f / %.4f", p.lat, p.lon);
  detailRow(6, "POSITION", v, TFT_WHITE);

  // Uçağın kendi ölçtüğü rüzgâr ve dış sıcaklık (her uçak göndermez)
  v[0] = '\0';
  if (p.windDir != NO_VALUE && p.windKt != NO_VALUE) snprintf(v, sizeof(v), "%03d/%dkt", p.windDir, p.windKt);
  if (p.oatC != NO_VALUE) appendf(v, sizeof(v), "%s%dC", v[0] ? "  " : "", p.oatC);
  if (!v[0]) snprintf(v, sizeof(v), "---");
  detailRow(7, "WIND/OAT", v, TFT_WHITE);

  const char* cat = categoryName(p.category);
  if (cat[0])             snprintf(v, sizeof(v), "%.12s (%.2s)", cat, p.category);
  else if (p.category[0]) snprintf(v, sizeof(v), "%.2s", p.category);
  else                    snprintf(v, sizeof(v), "---");
  detailRow(8, "CATEGORY", v, TFT_WHITE);

  // Dip not: veri ne kadar taze
  lcd.fillRect(12, DET_ROW_Y0 + DET_ROWS * DET_ROW_H, 456, 14, TFT_BLACK);
  lcd.setTextDatum(top_center);
  if (selLost) {
    lcd.setTextSize(1);
    lcd.setTextColor(red, TFT_BLACK);
    lcd.drawString("NO LONGER IN RANGE - showing the last known data", 240, DET_ROW_Y0 + DET_ROWS * DET_ROW_H + 3);
  } else if (p.coasting) {
    snprintf(v, sizeof(v), "no signal for %d s - position is estimated", (int)((p.dataMs - p.lastRealMs) / 1000));
    lcd.setTextSize(1);
    lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
    lcd.drawString(v, 240, DET_ROW_Y0 + DET_ROWS * DET_ROW_H + 3);
  } else if (p.seenS >= 0) {
    snprintf(v, sizeof(v), "last message %.1f s ago", p.seenS);
    if (p.rssi != 0) appendf(v, sizeof(v), ", %.1f dB", p.rssi);
    lcd.setTextSize(1);
    lcd.setTextColor(greenDim, TFT_BLACK);
    lcd.drawString(v, 240, DET_ROW_Y0 + DET_ROWS * DET_ROW_H + 3);
  }
}

// Alttaki düğmeler. TRACK açıkken uçak radarda beyaz halkayla işaretlenir ve
// tarama efektiyle kaybolmaz.
static void drawDetailButtons() {
  const bool tracking = strcmp(trackHex, selPlane.hex) == 0;
  uiButton(DET_BACK_X,  DET_BTN_Y, DET_BACK_W,  DET_BTN_H, "BACK", false);
  uiButton(DET_TRACK_X, DET_BTN_Y, DET_TRACK_W, DET_BTN_H, tracking ? "TRACK: ON" : "TRACK: OFF", tracking);
}

static void drawDetail() {
  lcd.fillScreen(TFT_BLACK);
  lcd.drawRect(MARGIN, MARGIN, 470, 470, green);
  drawDetailHeader();
  drawDetailRows();
  drawDetailButtons();
}

// planes[idx] için ayrıntı sayfasını açar; uçak radarda işaretlenir ve
// güzergâhı sorulur
static void openDetail(int idx, bool fromRadar) {
  selPlane = planes[idx];
  selLost = false;
  detailFromRadar = fromRadar;
  snprintf(trackHex, sizeof(trackHex), "%s", selPlane.hex);
  findTrackedPlane();
  requestRoute(selPlane.hex, selPlane.callsign);
  screen = SCR_DETAIL;
  drawDetail();
}

// Yeni veri geldi: seçili uçağı ICAO koduyla bul ve sayfayı yenile
static void updateDetail() {
  selLost = true;
  for (int i = 0; i < planeCount; i++) {
    if (strcmp(planes[i].hex, selPlane.hex) == 0) {
      selPlane = planes[i];
      selLost = false;
      break;
    }
  }
  drawDetailHeader();
  drawDetailRows();
}

// ---------- Dokunmatik testi ----------
static void drawTouchTest() {
  uiTitle("TOUCH TEST");
  uiCenterText("Touch the screen: a dot should", 60, greenBright);
  uiCenterText("appear right under your finger.", 84, greenBright);
  const int mx[5] = {40, 440, 40, 440, 240}, my[5] = {150, 150, 380, 380, 265};
  for (int i = 0; i < 5; i++) {           // hedef artıları
    lcd.drawFastHLine(mx[i] - 12, my[i], 25, green);
    lcd.drawFastVLine(mx[i], my[i] - 12, 25, green);
  }
  uiButton(170, 408, 140, 56, "BACK", false);
}

static void touchTestPoint(int x, int y) {
  char buf[24];
  if (inRect(x, y, 170, 408, 140, 56)) return;          // BACK düğmesinin üstü
  lcd.fillCircle(x, y, 4, TFT_YELLOW);
  snprintf(buf, sizeof(buf), " X=%3d  Y=%3d ", x, y);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.drawString(buf, 240, 112);
}

// ---------- WiFi ağ listesi ----------
const int WL_MAX = 24, WL_ROWS = 6, WL_ROW_Y0 = 54, WL_ROW_H = 56;
const int WL_BTN_Y = 400, WL_BTN_H = 60;
static char   scanSsid[WL_MAX][33];
static int8_t scanRssi[WL_MAX];
static bool   scanOpen[WL_MAX];
static int    scanCount = 0, scanPage = 0;

static char selSsid[33] = "";             // listeden seçilen ağ
static bool selOpen = false;
static bool wifiSetupActive = false;      // kurulum ekranlarındayken veri çekilmez
static bool wifiSetupFromBoot = false;

// Çevredeki ağları tarar (2-4 saniye sürer)
static void wifiScan() {
  uiTitle("WIFI SETUP");
  uiCenterText("SCANNING...", 220, greenBright);

  // Yanlış şifreyle sürekli bağlanmayı denemek taramayı engeller
  if (WiFi.status() != WL_CONNECTED) WiFi.disconnect();
  const int n = WiFi.scanNetworks();

  scanCount = 0;
  for (int i = 0; i < n && scanCount < WL_MAX; i++) {
    const String ssid = WiFi.SSID(i);
    if (ssid.length() == 0 || ssid.length() > 32) continue;   // gizli ağ
    bool seen = false;                                        // aynı ağın diğer vericileri
    for (int k = 0; k < scanCount; k++) {
      if (strcmp(scanSsid[k], ssid.c_str()) == 0) seen = true;
    }
    if (seen) continue;
    snprintf(scanSsid[scanCount], sizeof(scanSsid[0]), "%s", ssid.c_str());
    scanRssi[scanCount] = (int8_t)WiFi.RSSI(i);
    scanOpen[scanCount] = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN);
    scanCount++;
  }
  WiFi.scanDelete();
  scanPage = 0;
  Serial.printf("WiFi taramasi: %d ag bulundu\n", scanCount);
}

static void drawWifiList() {
  char buf[40];
  uiTitle("SELECT NETWORK");
  if (scanCount == 0) uiCenterText("NO NETWORKS FOUND", 200, greenDim);

  for (int r = 0; r < WL_ROWS; r++) {
    const int i = scanPage * WL_ROWS + r;
    if (i >= scanCount) break;
    const int y = WL_ROW_Y0 + r * WL_ROW_H;
    lcd.drawRect(12, y, 456, WL_ROW_H - 6, greenDim);

    lcd.setTextDatum(top_left);
    lcd.setTextSize(2);
    lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%.30s", scanSsid[i]);
    lcd.drawString(buf, 22, y + 8);

    lcd.setTextSize(1);
    lcd.setTextColor(green, TFT_BLACK);
    snprintf(buf, sizeof(buf), "%d dBm   %s", scanRssi[i], scanOpen[i] ? "OPEN" : "SECURED");
    lcd.drawString(buf, 22, y + 34);

    for (int b = 0; b < 4; b++) {                       // sinyal çubukları
      const int bh = 8 + b * 6;
      const bool on = scanRssi[i] > -90 + b * 10;
      lcd.fillRect(420 + b * 10, y + 40 - bh, 7, bh, on ? greenBright : greenDark);
    }
  }

  if (scanCount > WL_ROWS) {
    snprintf(buf, sizeof(buf), "%d/%d", scanPage + 1, (scanCount + WL_ROWS - 1) / WL_ROWS);
    lcd.setTextDatum(top_center);
    lcd.setTextSize(1);
    lcd.setTextColor(green, TFT_BLACK);
    lcd.drawString(buf, 240, WL_BTN_Y - 11);
  }
  uiButton(12,  WL_BTN_Y, 132, WL_BTN_H, "RESCAN", false);
  uiButton(152, WL_BTN_Y, 84,  WL_BTN_H, "<", false);
  uiButton(244, WL_BTN_Y, 84,  WL_BTN_H, ">", false);
  uiButton(336, WL_BTN_Y, 132, WL_BTN_H, "BACK", false);
}

// ---------- Ekran klavyesi ----------
// Tuş numaraları: 0-9 üst sıra, 10-18 orta sıra, 19 SHIFT, 20-26 alt sıra,
// 27 DEL, 28 harf/rakam geçişi, 29 boşluk, 30 CANCEL, 31 OK
const int KB_KEYS = 32;
enum { KEY_NONE = 0, KEY_SHIFT = -1, KEY_DEL = -2, KEY_MODE = -3, KEY_CANCEL = -4, KEY_OK = -5 };
enum { KB_WIFI_PASS = 1, KB_LOC_NAME, KB_LOC_LAT, KB_LOC_LON, KB_CALLSIGN, KB_BCN_COMMENT, KB_BCN_STATUS };   // klavyenin ne için açıldığı

static const char* const KB_ROWS[4][3] = {
  {"qwertyuiop", "asdfghjkl", "zxcvbnm"},               // 0: küçük harf
  {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"},               // 1: büyük harf
  {"1234567890", "-/:;()$&@", ".,?!'\"_"},              // 2: rakam ve işaretler
  {"[]{}#%^*+=", "\\|~<>`   ", ".,?!'\"_"},             // 3: diğer işaretler
};

static char kbText[65] = "";
static int  kbMaxLen   = 63;
static int  kbMode     = 0;
static int  kbPurpose  = 0;
static char kbPrompt[28] = "";            // üst satır: ne istendiği
static char kbTitle[40] = "";             // ikinci satır: ağ adı, ipucu vb.
static int  kbFlashKey = -1;              // basıldığı için parlak çizilen tuş
static uint32_t kbFlashUntil = 0;

static void kbKeyRect(int k, int& x, int& y, int& w, int& h) {
  const int pitch = 48, kw = 44, y0 = 126, dy = 64;
  h = 58;
  if (k < 10)       { x = 2 + k * pitch;          y = y0;          w = kw; }
  else if (k < 19)  { x = 26 + (k - 10) * pitch;  y = y0 + dy;     w = kw; }
  else if (k == 19) { x = 2;                      y = y0 + 2 * dy; w = 66; }
  else if (k < 27)  { x = 74 + (k - 20) * pitch;  y = y0 + 2 * dy; w = kw; }
  else if (k == 27) { x = 412;                    y = y0 + 2 * dy; w = 66; }
  else if (k == 28) { x = 2;                      y = y0 + 3 * dy; w = 92; }
  else if (k == 29) { x = 98;                     y = y0 + 3 * dy; w = 380; }
  else if (k == 30) { x = 2;                      y = y0 + 4 * dy + 6; w = 234; h = 70; }
  else              { x = 244;                    y = y0 + 4 * dy + 6; w = 234; h = 70; }
}

// Tuşun o anki sayfadaki anlamı: > 0 ise karakter, < 0 ise özel tuş
static int kbKeyCode(int k) {
  if (k < 10)  return KB_ROWS[kbMode][0][k];
  if (k < 19)  { const char c = KB_ROWS[kbMode][1][k - 10]; return c == ' ' ? 0 : c; }   // boşluk: tuş yok
  if (k == 19) return KEY_SHIFT;
  if (k < 27)  return KB_ROWS[kbMode][2][k - 20];
  if (k == 27) return KEY_DEL;
  if (k == 28) return KEY_MODE;
  if (k == 29) return ' ';
  if (k == 30) return KEY_CANCEL;
  return KEY_OK;
}

static void kbDrawKey(int k, bool pressed) {
  int x, y, w, h;
  char label[8];
  kbKeyRect(k, x, y, w, h);
  const int code = kbKeyCode(k);
  if (code == KEY_NONE) {                               // bu sayfada kullanılmayan tuş
    lcd.fillRect(x, y, w, h, TFT_BLACK);
    return;
  }
  // Büyük harf kilidi açıkken SHIFT tuşu dolu görünür
  const bool active = pressed || (k == 19 && kbMode == 1);

  if (code > ' ') {                                     // tek karakter: iri yazılır
    label[0] = (char)code;
    label[1] = '\0';
    uiButton(x, y, w, h, "", active);
    lcd.setTextSize(3);
    lcd.drawString(label, x + w / 2, y + h / 2);
    return;
  }
  if (code == KEY_SHIFT)       snprintf(label, sizeof(label), "%s", kbMode < 2 ? "SHIFT" : (kbMode == 2 ? "#+=" : "123"));
  else if (code == KEY_DEL)    snprintf(label, sizeof(label), "DEL");
  else if (code == KEY_MODE)   snprintf(label, sizeof(label), "%s", kbMode < 2 ? "123" : "ABC");
  else if (code == KEY_CANCEL) snprintf(label, sizeof(label), "CANCEL");
  else if (code == KEY_OK)     snprintf(label, sizeof(label), "OK");
  else                         snprintf(label, sizeof(label), "SPACE");
  uiButton(x, y, w, h, label, active);
}

static void kbDrawText() {
  char buf[40];
  const int len = (int)strlen(kbText);
  const int visible = 34;                               // kutuya sığan karakter sayısı
  snprintf(buf, sizeof(buf), "%.34s_", len > visible ? kbText + (len - visible) : kbText);
  lcd.fillRect(8, 70, 464, 44, TFT_BLACK);
  lcd.drawRect(8, 70, 464, 44, greenBright);
  lcd.setTextDatum(middle_left);
  lcd.setTextSize(2);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.drawString(buf, 18, 92);
}

static void drawKeyboard() {
  lcd.fillScreen(TFT_BLACK);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(kbPrompt, 240, 8);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(kbTitle, 240, 36);
  kbDrawText();
  for (int k = 0; k < KB_KEYS; k++) kbDrawKey(k, false);
  kbFlashKey = -1;
}

static void drawAllKeys() {
  for (int k = 0; k < 30; k++) kbDrawKey(k, false);     // CANCEL ve OK değişmez
  kbFlashKey = -1;
}

static int kbKeyAt(int px, int py) {
  for (int k = 0; k < KB_KEYS; k++) {
    int x, y, w, h;
    kbKeyRect(k, x, y, w, h);
    if (inRect(px, py, x, y, w, h)) return k;
  }
  return -1;
}

// İkinci satırı kırmızı bir uyarıyla değiştirir (geçersiz giriş)
static void kbShowError(const char* message) {
  lcd.fillRect(0, 34, 480, 22, TFT_BLACK);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(lcd.color565(255, 80, 80), TFT_BLACK);
  lcd.drawString(message, 240, 36);
}

// startMode: 0 küçük harf, 1 büyük harf, 2 rakam sayfasıyla açılır
static void openKeyboard(int purpose, const char* prompt, const char* title, const char* initial, int maxLen, int startMode) {
  kbPurpose = purpose;
  kbMaxLen  = maxLen < (int)sizeof(kbText) - 1 ? maxLen : (int)sizeof(kbText) - 1;
  kbMode    = startMode;
  snprintf(kbPrompt, sizeof(kbPrompt), "%.26s", prompt);
  snprintf(kbTitle, sizeof(kbTitle), "%.38s", title);
  snprintf(kbText, sizeof(kbText), "%.*s", kbMaxLen, initial);
  screen = SCR_KEYBOARD;
  drawKeyboard();
}

// ---------- WiFi bağlantı denemesi ve sonucu ----------
const int RES_BTN_Y = 330, RES_BTN_H = 64;
static bool wifiResultOk = false;

static void drawWifiResult(bool ok) {
  char buf[48];
  wifiResultOk = ok;
  screen = SCR_WIFI_RESULT;
  uiTitle("WIFI SETUP");
  lcd.setTextDatum(top_center);
  lcd.setTextSize(2);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  snprintf(buf, sizeof(buf), "%.32s", selSsid);
  lcd.drawString(buf, 240, 110);
  if (ok) {
    uiCenterText("CONNECTED", 160, greenBright);
    uiCenterText(WiFi.localIP().toString().c_str(), 196, TFT_WHITE);
    uiCenterText("Settings saved.", 232, green);
    uiButton(150, RES_BTN_Y, 180, RES_BTN_H, "OK", false);
  } else {
    uiCenterText("CONNECTION FAILED", 160, lcd.color565(255, 80, 80));
    uiCenterText("Check the password and", 208, green);
    uiCenterText("the signal strength.", 232, green);
    uiButton(40,  RES_BTN_Y, 180, RES_BTN_H, "RETRY", false);
    uiButton(260, RES_BTN_Y, 180, RES_BTN_H, "BACK", false);
  }
}

// Seçilen ağa bağlanmayı dener (en çok 15 sn bekler); olursa ayarı kaydeder
static void wifiConnectSelected(const char* pass) {
  char buf[48];
  screen = SCR_WIFI_RESULT;
  uiTitle("WIFI SETUP");
  uiCenterText("CONNECTING TO", 160, greenBright);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  snprintf(buf, sizeof(buf), "%.32s", selSsid);
  lcd.drawString(buf, 240, 196);

  WiFi.disconnect();
  delay(100);
  WiFi.begin(selSsid, pass);

  const uint32_t start = millis();
  int dots = 0;
  bool ok = false;
  while (millis() - start < 15000) {
    if (WiFi.status() == WL_CONNECTED) { ok = true; break; }
    if ((int)((millis() - start) / 500) > dots) {       // ilerleme noktaları
      lcd.fillCircle(96 + (dots % 25) * 12, 250, 3, greenBright);
      dots++;
    }
    delay(50);
  }

  if (ok) {
    snprintf(cfgSsid, sizeof(cfgSsid), "%s", selSsid);
    snprintf(cfgPass, sizeof(cfgPass), "%s", pass);
    saveWifiSettings();
    Serial.printf("WiFi baglandi ve kaydedildi: %s\n", cfgSsid);
  } else {
    Serial.printf("WiFi baglanamadi: %s (durum %d)\n", selSsid, (int)WiFi.status());
  }
  drawWifiResult(ok);
}

static void enterWifiSetup(bool fromBoot) {
  wifiSetupActive   = true;
  wifiSetupFromBoot = fromBoot;
  wifiScan();
  screen = SCR_WIFI_LIST;
  drawWifiList();
}

// ---------- APRS modu: harita ekranı ----------

// İki tam ekran 16 bit resim, ikisi de PSRAM'de ve ekranın fiziksel yönünde:
// taban harita ve onun üstüne çizilmiş hali (ekrana kopyalanan budur).
static LGFX_Sprite mapSprite;
static LGFX_Sprite aprsFrame;
static bool   mapSpritesOk = false;
static double mapBuiltLat = 0, mapBuiltLon = 0;       // mapSprite'ın kurulduğu ayarlar
static int    mapBuiltZoom = -1, mapBuiltRot = -1, mapBuiltDim = -1;
static long   mapOriginX = 0, mapOriginY = 0;         // ekranın sol üst köşesi (dünya pikseli)
static char   mapError[28] = "";

// Web Mercator: enlem/boylamın o yakınlık düzeyindeki "dünya pikseli" karşılığı
static double mapWorldX(double lon, int zoom) {
  return (lon + 180.0) / 360.0 * 256.0 * (double)(1L << zoom);
}
static double mapWorldY(double lat, int zoom) {
  const double sn = sin(lat * M_PI / 180.0);
  return (0.5 - log((1.0 + sn) / (1.0 - sn)) / (4.0 * M_PI)) * 256.0 * (double)(1L << zoom);
}
static long floorDiv256(long v) { return v >= 0 ? v / 256 : -((255 - v) / 256); }

static int homeScreen() { return appMode == MODE_APRS ? SCR_APRS : SCR_RADAR; }

// Taban haritayı karartır (üstüne çizilenler öne çıksın diye)
static void mapDim(int percent) {
  if (percent >= 100) return;
  const uint32_t k = (uint32_t)percent * 256 / 100;
  uint16_t* px = (uint16_t*)mapSprite.getBuffer();
  for (int i = 0; i < 480 * 480; i++) {
    uint16_t v = (uint16_t)((px[i] << 8) | (px[i] >> 8));           // bellekte bayt sırası ters
    const uint32_t r = (((v >> 11) & 31) * k) >> 8;
    const uint32_t g = (((v >> 5) & 63) * k) >> 8;
    const uint32_t b = ((v & 31) * k) >> 8;
    v = (uint16_t)((r << 11) | (g << 5) | b);
    px[i] = (uint16_t)((v << 8) | (v >> 8));
  }
}

// Ekrandaki alanın karolarını getirip taban haritayı kurar (karolar önbellekte
// değilse birkaç saniye sürer). Hata olsa da eldeki kadarını gösterir.
static void mapBuild() {
  char msg[32];
  mapError[0] = '\0';

  if (!mapSpritesOk) {
    mapSprite.setPsram(true);
    mapSprite.setColorDepth(16);
    aprsFrame.setPsram(true);
    aprsFrame.setColorDepth(16);
    mapSpritesOk = mapSprite.createSprite(480, 480) && aprsFrame.createSprite(480, 480);
    if (!mapSpritesOk) {
      snprintf(mapError, sizeof(mapError), "NO MEMORY FOR MAP");
      return;
    }
  }

  const long tiles = 1L << mapZoom;
  mapOriginX = (long)floor(mapWorldX(homeLon, mapZoom)) - 240;
  mapOriginY = (long)floor(mapWorldY(homeLat, mapZoom)) - 240;
  const long tx0 = floorDiv256(mapOriginX), tx1 = floorDiv256(mapOriginX + 479);
  const long ty0 = floorDiv256(mapOriginY), ty1 = floorDiv256(mapOriginY + 479);
  const int total = (int)((tx1 - tx0 + 1) * (ty1 - ty0 + 1));

  mapSprite.setRotation(displayRotation);
  mapSprite.fillSprite(mapSprite.color565(60, 60, 60));

  // Dosya sistemi işlemleri sırasında görüntü bozulduğu için (bkz. tileRun)
  // ekran o adımlarda düz siyah tutulur; yazı yalnızca indirme sırasında görünür.
  if (!fsTried) {
    showMessage("PREPARING STORAGE", "screen stays dark, up to 1 min");
    delay(2500);
  }
  bool dark = false;
  int done = 0;
  for (long ty = ty0; ty <= ty1; ty++) {
    for (long tx = tx0; tx <= tx1; tx++) {
      done++;
      if (ty < 0 || ty >= tiles) continue;              // kutupların ötesi
      const long wx = ((tx % tiles) + tiles) % tiles;   // 180. boylamdan sarma
      if (!dark) { lcd.fillScreen(TFT_BLACK); dark = true; }
      int code = tileRequest(TILE_CACHE, mapZoom, (int)wx, (int)ty);
      if (code != 0) {                                  // saklanmamış: indir, sonra sakla
        snprintf(msg, sizeof(msg), "%d / %d", done, total);
        showMessage("DOWNLOADING MAP", msg);
        dark = false;
        code = tileRequest(TILE_NET, mapZoom, (int)wx, (int)ty);
        if (code == 0) {
          lcd.fillScreen(TFT_BLACK);
          dark = true;
          tileRequest(TILE_SAVE, mapZoom, (int)wx, (int)ty);
        }
      }
      if (code != 0) {
        if (code == -100)   snprintf(mapError, sizeof(mapError), "MAP: NO WIFI");
        else if (code > 0)  snprintf(mapError, sizeof(mapError), "MAP TILE: HTTP %d", code);
        else                snprintf(mapError, sizeof(mapError), "MAP TILE: ERROR %d", code);
        continue;
      }
      if (!mapSprite.drawPng(tileBuf, tileLen, (int)(tx * 256 - mapOriginX), (int)(ty * 256 - mapOriginY))) {
        snprintf(mapError, sizeof(mapError), "MAP TILE: BAD PNG");
      }
    }
  }

  mapDim(MAP_DIM[mapDimIdx]);
  mapBuiltLat  = homeLat;
  mapBuiltLon  = homeLon;
  mapBuiltZoom = mapZoom;
  mapBuiltRot  = displayRotation;
  mapBuiltDim  = mapDimIdx;
}

// ---------- APRS: istasyonların haritada gösterimi ----------
// APRS'in iki yüze yakın simgesi yerine tür başına sade bir işaret çizilir.
enum { GL_DOT = 0, GL_CAR, GL_HOUSE, GL_DIGI, GL_IGATE, GL_WX, GL_PERSON, GL_AIR, GL_BOAT, GL_TOWER };

static int aprsGlyph(char table, char code) {
  if (code == '_') return GL_WX;
  if (code == '#') return GL_DIGI;
  if (code == '&') return GL_IGATE;
  if (table == '/') {                                   // birincil simge tablosu
    if (strchr(">kuvjUR<=abfPF*", code)) return GL_CAR;
    if (strchr("-yz", code))             return GL_HOUSE;
    if (code == '[')                     return GL_PERSON;
    if (strchr("'^XOg", code))           return GL_AIR;
    if (strchr("sYC", code))             return GL_BOAT;
    if (strchr("rnmI`", code))           return GL_TOWER;
  } else {                                              // ikincil tablo ya da bindirmeli simge
    if (strchr(">kuvj", code))           return GL_CAR;
    if (code == '-')                     return GL_HOUSE;
    if (code == '^')                     return GL_AIR;
    if (code == 's')                     return GL_BOAT;
    if (strchr("0nmr8", code))           return GL_TOWER;
  }
  return GL_DOT;
}

static const char* aprsGlyphName(int glyph) {
  static const char* const NAMES[] = {"Station", "Vehicle", "Home station", "Digipeater", "Gateway (iGate)",
                                      "Weather station", "Person", "Aircraft / balloon", "Boat", "Repeater / node"};
  return NAMES[glyph];
}

const uint32_t APRS_OLD_MS = 30UL * 60UL * 1000UL;           // bundan eski istasyon soluk çizilir

static int16_t staX[MAX_STATIONS], staY[MAX_STATIONS];       // ekrandaki yerleri (dokunma için)

// Siyah bir daire üstüne türün işareti; hareketli olanlar gittikleri yöne bakar
static void aprsDrawGlyph(int x, int y, int glyph, int course, bool old) {
  const uint16_t grey = aprsFrame.color565(150, 150, 150);
  uint16_t c = grey;
  aprsFrame.fillCircle(x, y, 10, TFT_BLACK);
  switch (glyph) {
    case GL_CAR: {
      if (!old) c = aprsFrame.color565(255, 80, 80);
      const float a = (course >= 0 ? course : 0) * DEG_TO_RAD;
      aprsFrame.fillTriangle(x + (int)lroundf(sinf(a) * 9),        y - (int)lroundf(cosf(a) * 9),
                             x + (int)lroundf(sinf(a + 2.5f) * 8), y - (int)lroundf(cosf(a + 2.5f) * 8),
                             x + (int)lroundf(sinf(a - 2.5f) * 8), y - (int)lroundf(cosf(a - 2.5f) * 8), c);
      break;
    }
    case GL_HOUSE:
      if (!old) c = TFT_YELLOW;
      aprsFrame.fillRect(x - 5, y - 1, 11, 7, c);
      aprsFrame.fillTriangle(x - 7, y - 1, x + 7, y - 1, x, y - 8, c);
      break;
    case GL_DIGI:                                       // altı köşeli yıldız
      if (!old) c = aprsFrame.color565(0, 255, 35);
      aprsFrame.fillTriangle(x, y - 8, x - 7, y + 4, x + 7, y + 4, c);
      aprsFrame.fillTriangle(x, y + 8, x - 7, y - 4, x + 7, y - 4, c);
      break;
    case GL_IGATE:                                      // baklava
      if (!old) c = aprsFrame.color565(0, 220, 255);
      aprsFrame.fillTriangle(x - 8, y, x + 8, y, x, y - 8, c);
      aprsFrame.fillTriangle(x - 8, y, x + 8, y, x, y + 8, c);
      break;
    case GL_WX:
      if (!old) c = aprsFrame.color565(60, 130, 255);
      aprsFrame.fillCircle(x, y, 7, c);
      aprsFrame.drawCircle(x, y, 7, TFT_WHITE);
      aprsFrame.fillCircle(x, y, 2, TFT_WHITE);
      break;
    case GL_PERSON:
      if (!old) c = aprsFrame.color565(255, 90, 255);
      aprsFrame.fillCircle(x, y - 5, 3, c);
      aprsFrame.fillRect(x - 1, y - 2, 3, 6, c);
      aprsFrame.drawLine(x, y + 3, x - 4, y + 8, c);
      aprsFrame.drawLine(x, y + 3, x + 4, y + 8, c);
      aprsFrame.drawFastHLine(x - 5, y - 1, 11, c);
      break;
    case GL_AIR:
      if (!old) c = TFT_WHITE;
      aprsFrame.fillTriangle(x, y - 9, x - 2, y + 7, x + 2, y + 7, c);
      aprsFrame.fillTriangle(x - 9, y + 2, x + 9, y + 2, x, y - 3, c);
      break;
    case GL_BOAT:
      if (!old) c = aprsFrame.color565(0, 220, 255);
      aprsFrame.fillTriangle(x - 8, y + 1, x + 8, y + 1, x, y + 7, c);
      aprsFrame.drawFastVLine(x, y - 8, 9, c);
      aprsFrame.fillTriangle(x + 1, y - 8, x + 1, y - 1, x + 6, y - 1, c);
      break;
    case GL_TOWER:
      if (!old) c = aprsFrame.color565(255, 150, 0);
      aprsFrame.drawTriangle(x, y - 8, x - 6, y + 7, x + 6, y + 7, c);
      aprsFrame.drawFastVLine(x, y - 8, 15, c);
      aprsFrame.drawFastHLine(x - 3, y, 7, c);
      break;
    default:
      if (!old) c = TFT_WHITE;
      aprsFrame.fillCircle(x, y, 4, c);
      break;
  }
}

// Ekranın içinde kalan istasyonları çerçeveye çizer
static void aprsDrawStations() {
  const uint32_t now = millis();
  const double world = 256.0 * (double)(1L << mapZoom);
  aprsFrame.setTextDatum(middle_left);
  aprsFrame.setTextSize(1);
  for (int i = 0; i < stationCount; i++) {
    const AprsStation& st = stations[i];
    const int x = (int)lround((double)st.mx * world - (double)mapOriginX);
    const int y = (int)lround((double)st.my * world - (double)mapOriginY);
    if (x < 4 || x > 475 || y < LB_Y + LB_H + 14 || y > 470) {
      staX[i] = staY[i] = -1000;                        // ekranın dışında
      continue;
    }
    staX[i] = (int16_t)x;
    staY[i] = (int16_t)y;
    const bool old = (uint32_t)(now - st.heardMs) > APRS_OLD_MS;
    aprsDrawGlyph(x, y, aprsGlyph(st.symTable, st.symCode), st.course, old);
    if (aprsLabels) {
      aprsFrame.setTextColor(old ? aprsFrame.color565(150, 150, 150) : (uint16_t)TFT_WHITE, TFT_BLACK);
      aprsFrame.drawString(st.name, x + 12, y);
    }
  }
}

// Dokunulan noktaya en yakın istasyon; 24 piksel içinde yoksa -1
static int aprsStationAt(int x, int y) {
  int best = -1, bestD2 = 24 * 24;
  for (int i = 0; i < stationCount; i++) {
    const int dx = staX[i] - x, dy = staY[i] - y;
    const int d2 = dx * dx + dy * dy;
    if (d2 <= bestD2) { bestD2 = d2; best = i; }
  }
  return best;
}

// Ekranın köşelerini de kapsayan süzgeç yarıçapı (km)
static int aprsViewRadiusKm() {
  const double metersPerPixel = 156543.03392 * cos(homeLat * M_PI / 180.0) / (double)(1L << mapZoom);
  const int km = (int)ceil(metersPerPixel * 340.0 * 1.1 / 1000.0);
  return km < 10 ? 10 : km;
}

static uint32_t aprsLastRxMs = 0, aprsNextTryMs = 0, aprsLastDrawMs = 0, aprsPackets = 0;
static bool     aprsDirty = false;
static bool     aprsVerified = false;                   // sunucu girişi doğruladı mı (göndermek için şart)
static uint32_t aprsOnlineMs = 0;                       // bağlantının kurulduğu an
static bool     beaconSent = false;                     // açılıştan beri gönderildi mi
static bool     beaconNow = false;                      // SEND NOW ile istendi
static uint32_t beaconLastMs = 0, beaconNotBeforeMs = 0;
static float    aprsFilterLat = 0, aprsFilterLon = 0;
static int      aprsFilterKm = 0;                       // bağlantıda geçerli olan süzgeç

// Üst çubuğun altındaki tek satırlık durum yazısı
static void aprsDrawStatus() {
  char buf[88];
  uint16_t color = TFT_WHITE;
  if (!cfgCall[0]) {
    snprintf(buf, sizeof(buf), " SET YOUR CALLSIGN: MENU > SETTINGS > CALLSIGN ");
    color = TFT_YELLOW;
  } else if (WiFi.status() != WL_CONNECTED) {
    snprintf(buf, sizeof(buf), " APRS-IS: no WiFi ");
    color = aprsFrame.color565(255, 80, 80);
  } else if (aprsState == APRS_ONLINE) {
    snprintf(buf, sizeof(buf), " APRS-IS online: %d stations, %lu packets", stationCount, (unsigned long)aprsPackets);
    color = aprsFrame.color565(0, 255, 35);
    if (beaconOn) {                                     // kendi gönderimimizin durumu
      if (!aprsVerified)   { appendf(buf, sizeof(buf), ", NOT VERIFIED"); color = TFT_YELLOW; }
      else if (beaconSent) appendf(buf, sizeof(buf), ", beacon %lum ago", (unsigned long)((millis() - beaconLastMs) / 60000));
      else                 appendf(buf, sizeof(buf), ", beacon soon");
    }
    appendf(buf, sizeof(buf), " ");
  } else if (aprsState == APRS_CONNECTING) {
    snprintf(buf, sizeof(buf), " APRS-IS: connecting... ");
  } else {
    snprintf(buf, sizeof(buf), " APRS-IS: offline, retrying (%d stations kept) ", stationCount);
    color = aprsFrame.color565(255, 80, 80);
  }
  aprsFrame.setTextDatum(top_center);
  aprsFrame.setTextSize(1);
  aprsFrame.setTextColor(color, TFT_BLACK);
  aprsFrame.drawString(buf, 240, LB_Y + LB_H + 3);
}

// Çerçeveye (haritanın üstüne) çizilen düğme
static void frameButton(int x, int y, int w, int h, const char* label) {
  aprsFrame.fillRect(x, y, w, h, TFT_BLACK);
  aprsFrame.drawRect(x, y, w, h, greenBright);
  aprsFrame.setTextDatum(middle_center);
  aprsFrame.setTextSize(2);
  aprsFrame.setTextColor(greenBright, TFT_BLACK);
  aprsFrame.drawString(label, x + w / 2, y + h / 2);
}

// APRS ekranını çizer. retry: daha önce hata alınmışsa haritayı yeniden dene.
static void drawAprsScreen(bool retry) {
  char buf[40];
  const bool stale = mapBuiltZoom != mapZoom || mapBuiltRot != displayRotation || mapBuiltDim != mapDimIdx ||
                     mapBuiltLat != homeLat || mapBuiltLon != homeLon;
  if (!mapSpritesOk || stale || (retry && mapError[0])) mapBuild();
  if (!mapSpritesOk) {
    showMessage("MAP UNAVAILABLE", mapError);
    return;
  }

  // Taban haritanın üstüne: iki resim de aynı (fiziksel) yönde olduğundan düz kopya
  memcpy(aprsFrame.getBuffer(), mapSprite.getBuffer(), 480 * 480 * 2);
  aprsFrame.setRotation(displayRotation);

  // Merkez (ayarlardaki konum)
  const int hx = (int)lround(mapWorldX(homeLon, mapZoom) - mapOriginX);
  const int hy = (int)lround(mapWorldY(homeLat, mapZoom) - mapOriginY);
  aprsFrame.drawCircle(hx, hy, 7, TFT_WHITE);
  aprsFrame.drawCircle(hx, hy, 8, TFT_BLACK);
  aprsFrame.drawFastHLine(hx - 12, hy, 25, TFT_WHITE);
  aprsFrame.drawFastVLine(hx, hy - 12, 25, TFT_WHITE);

  aprsDrawStations();

  // Ölçek çubuğu: 150 pikseli geçmeyen en büyük "yuvarlak" uzunluk
  static const int NICE[] = {1, 2, 5, 10, 20, 50, 100, 200, 500};
  const double metersPerPixel = 156543.03392 * cos(homeLat * M_PI / 180.0) / (double)(1L << mapZoom);
  const double unitMeters = unitDist ? 1852.0 : 1000.0;
  int pick = NICE[0];
  for (size_t i = 0; i < sizeof(NICE) / sizeof(NICE[0]); i++) {
    if (NICE[i] * unitMeters / metersPerPixel <= 150.0) pick = NICE[i];
  }
  const int barPx = (int)lround(pick * unitMeters / metersPerPixel);
  aprsFrame.fillRect(12, 438, barPx + 8, 30, TFT_BLACK);
  aprsFrame.drawFastHLine(16, 462, barPx, TFT_WHITE);
  aprsFrame.drawFastVLine(16, 456, 7, TFT_WHITE);
  aprsFrame.drawFastVLine(16 + barPx - 1, 456, 7, TFT_WHITE);
  snprintf(buf, sizeof(buf), "%d %s", pick, unitDist ? "NM" : "km");
  aprsFrame.setTextDatum(top_left);
  aprsFrame.setTextSize(1);
  aprsFrame.setTextColor(TFT_WHITE, TFT_BLACK);
  aprsFrame.drawString(buf, 18, 442);

  // Harita verisinin kaynağı (OSM'nin kullanım koşulu)
  aprsFrame.setTextDatum(bottom_right);
  aprsFrame.setTextColor(TFT_WHITE, TFT_BLACK);
  aprsFrame.drawString(" (c) OpenStreetMap contributors ", 476, 476);

  // Üst çubuk: mod, yakınlık, menü. Ortadaki yazıya dokunmak parlaklığı değiştirir.
  frameButton(LB_RADAR_X, LB_Y, LB_RADAR_W, LB_H, "RADAR");
  frameButton(LB_PREV_X,  LB_Y, LB_PREV_W,  LB_H, "-");
  frameButton(LB_NEXT_X,  LB_Y, LB_NEXT_W,  LB_H, "+");
  frameButton(LB_MENU_X,  LB_Y, LB_MENU_W,  LB_H, "MENU");
  snprintf(buf, sizeof(buf), "ZOOM %d", mapZoom);
  frameButton(LB_PREV_X + LB_PREV_W + 8, LB_Y, LB_NEXT_X - LB_PREV_X - LB_PREV_W - 16, LB_H, buf);

  aprsDrawStatus();
  if (mapError[0]) {
    aprsFrame.setTextDatum(top_center);
    aprsFrame.setTextSize(2);
    aprsFrame.setTextColor(aprsFrame.color565(255, 80, 80), TFT_BLACK);
    aprsFrame.drawString(mapError, 240, 70);
  }
  aprsDirty = false;
  aprsLastDrawMs = millis();

  // Çerçeve zaten fiziksel yönde: ekrana döndürmeden, satır satır kopyalanır
  lcd.setRotation(0);
  lcd.pushImage(0, 0, 480, 480, (const uint16_t*)aprsFrame.getBuffer());
  lcd.setRotation(displayRotation);
}

// ---------- APRS: bağlantının yürütülmesi (ana döngüden çağrılır) ----------
static void aprsHandleLine(const char* line, uint32_t now) {
  if (line[0] == '#') {                                 // sunucunun kendi satırları (karşılama, canlılık)
    if (strstr(line, "logresp")) {                      // giriş cevabı: "... verified" ya da "... unverified"
      aprsVerified = strstr(line, " verified") != nullptr;
      aprsDirty = true;
      Serial.printf("APRS-IS: %s\n", line);
    }
    return;
  }
  aprsPackets++;
  if (aprsParseLine(line) && aprsUpdateStations(now)) aprsDirty = true;
}

// Konum işaretini (ve varsa durum yazısını) ağa gönderir
static void aprsSendBeacon(uint32_t now) {
  char out[128];
  const char* sym = BEACON_SYM[beaconSymIdx];
  aprsBuildPosition(out, sizeof(out), cfgCall, homeLat, homeLon, sym[0], sym[1], beaconComment, beaconExact ? 0 : 2);
  aprsClient.print(out);
  Serial.printf("APRS gonderildi: %s", out);
  if (beaconStatus[0]) {
    aprsBuildStatus(out, sizeof(out), cfgCall, beaconStatus);
    aprsClient.print(out);
    Serial.printf("APRS gonderildi: %s", out);
  }
  beaconLastMs = now;
  beaconSent = true;
  beaconNow = false;
  aprsDirty = true;
}

static void aprsService(uint32_t now) {
  static char   line[600];
  static size_t lineLen = 0;
  static int    lastState = APRS_OFF;
  static uint32_t lastExpireMs = 0;

  if (appMode != MODE_APRS || wifiSetupActive) {        // APRS modu kapalı: bağlantıyı bırak
    if (aprsState == APRS_ONLINE) {
      aprsClient.stop();
      aprsState = APRS_OFF;
    }
    return;
  }
  if (aprsState != lastState) {                         // durum yazısı yenilensin
    lastState = aprsState;
    aprsDirty = true;
    if (aprsState == APRS_ONLINE) {
      aprsLastRxMs = now;
      aprsOnlineMs = now;
      aprsVerified = false;                             // giriş cevabı gelince belli olur
      if (!beaconSent && (int32_t)(beaconNotBeforeMs - (now + 30000)) < 0) beaconNotBeforeMs = now + 30000;
    }
  }

  if (aprsState == APRS_ONLINE) {
    const bool viewChanged = aprsFilterKm != aprsViewRadiusKm() || aprsFilterLat != (float)homeLat || aprsFilterLon != (float)homeLon;
    if (viewChanged) {                                  // yeni alan: yeni süzgeçle yeniden bağlan
      aprsClient.stop();
      aprsState = APRS_OFF;
      aprsNextTryMs = now;
    } else if (!aprsClient.connected() || now - aprsLastRxMs > 90000) {
      // Sunucu en geç 20 saniyede bir satır yollar; 90 saniye sessizlik kopukluk demektir
      aprsClient.stop();
      aprsState = APRS_OFF;
      aprsNextTryMs = now + 15000;
    } else {
      int budget = 3000;                                // bir turda en çok bu kadar bayt işle
      while (budget-- > 0 && aprsClient.available() > 0) {
        const int c = aprsClient.read();
        if (c < 0) break;
        aprsLastRxMs = now;
        if (c == '\n') {
          if (lineLen > 0 && line[lineLen - 1] == '\r') lineLen--;
          line[lineLen] = '\0';
          if (lineLen > 0) aprsHandleLine(line, now);
          lineLen = 0;
        } else if (lineLen < sizeof(line) - 1) {
          line[lineLen++] = (char)c;
        }
      }
    }
  }

  // Kendi konumumuz: yalnızca açıksa, giriş doğrulandıysa ve aralık dolduysa.
  // İlk gönderim bağlantıdan (ya da ayar değişikliğinden) 30 saniye sonradır;
  // yeniden bağlanmalar yeni gönderime yol açmaz.
  if (aprsState == APRS_ONLINE && beaconOn && aprsVerified && now - aprsOnlineMs >= 5000) {
    const uint32_t interval = (uint32_t)BEACON_MIN[beaconIntIdx] * 60000UL;
    const bool due = beaconSent ? (now - beaconLastMs >= interval) : ((int32_t)(now - beaconNotBeforeMs) >= 0);
    if (due || beaconNow) aprsSendBeacon(now);
  }

  if (aprsState == APRS_OFF && cfgCall[0] && fetchTaskHandle != nullptr && WiFi.status() == WL_CONNECTED &&
      (int32_t)(now - aprsNextTryMs) >= 0) {
    aprsFilterLat = (float)homeLat;
    aprsFilterLon = (float)homeLon;
    aprsFilterKm  = aprsViewRadiusKm();
    snprintf(aprsLogin, sizeof(aprsLogin), "user %s pass %d vers EVBoardRadar %s filter r/%.4f/%.4f/%d\r\n",
             cfgCall, aprsPasscode(cfgCall), FW_VERSION, homeLat, homeLon, aprsFilterKm);
    lineLen = 0;
    aprsNextTryMs = now + 30000;                        // olmazsa 30 sn sonra yeniden
    aprsState = APRS_CONNECTING;
    aprsJob = true;
    xTaskNotifyGive(fetchTaskHandle);
  }

  if (now - lastExpireMs > 60000) {                     // dakikada bir: eskileri at
    lastExpireMs = now;
    if (aprsExpireStations(now, (uint32_t)APRS_KEEP_H[aprsKeepIdx] * 3600000UL)) aprsDirty = true;
  }

  // Harita ekranı: değişiklik olduysa en çok 2 saniyede bir, yoksa 30 saniyede bir yenile
  if (screen == SCR_APRS && ((aprsDirty && now - aprsLastDrawMs > 2000) || now - aprsLastDrawMs > 30000)) {
    drawAprsScreen(false);
  }
}

// ---------- APRS: istasyon ayrıntı sayfası ----------
static AprsStation selStation;            // seçili istasyonun son bilinen verisi

static void drawStationRows() {
  const AprsStation& st = selStation;
  char v[48], a[16];
  int row = 0;
  lcd.fillRect(12, DET_ROW_Y0 - 4, 456, DET_BTN_Y - DET_ROW_Y0, TFT_BLACK);

  const uint32_t age = (uint32_t)(millis() - st.heardMs) / 1000;
  if (age < 120)       snprintf(v, sizeof(v), "%lu s ago", (unsigned long)age);
  else if (age < 7200) snprintf(v, sizeof(v), "%lu min ago", (unsigned long)(age / 60));
  else                 snprintf(v, sizeof(v), "%lu h ago", (unsigned long)(age / 3600));
  appendf(v, sizeof(v), "  (%u pkts)", (unsigned)st.packets);
  detailRow(row++, "LAST HEARD", v, TFT_WHITE);

  fmtDistance(a, sizeof(a), distanceKm(homeLat, homeLon, st.lat, st.lon));
  snprintf(v, sizeof(v), "%.15s  BRG %03d", a, ((int)lroundf(bearingDeg(homeLat, homeLon, st.lat, st.lon))) % 360);
  detailRow(row++, "DISTANCE", v, TFT_WHITE);

  snprintf(v, sizeof(v), "%.4f / %.4f", st.lat, st.lon);
  detailRow(row++, "POSITION", v, TFT_WHITE);

  // APRS yer trafiğidir: hız km/sa, yükseklik metre (uçak birimi ayarından bağımsız)
  if (st.course >= 0 && st.speedKmh >= 0) {
    snprintf(v, sizeof(v), "%03d deg  %d km/h", st.course, (int)lroundf(st.speedKmh));
    detailRow(row++, "COURSE", v, TFT_WHITE);
  }
  if (st.altM != NO_VALUE) {
    snprintf(v, sizeof(v), "%d m", st.altM);
    detailRow(row++, "ALTITUDE", v, TFT_WHITE);
  }
  if (st.hasWx) {                                       // hava istasyonu ölçümleri
    if (st.tempC > -900) {
      snprintf(v, sizeof(v), "%.1f C", st.tempC);
      if (st.humidity >= 0) appendf(v, sizeof(v), "   %d %% RH", st.humidity);
      detailRow(row++, "TEMP", v, TFT_YELLOW);
    }
    if (st.windKmh > -900) {
      if (st.windDir >= 0) snprintf(v, sizeof(v), "%03d deg  %d km/h", st.windDir % 360, (int)lroundf(st.windKmh));
      else                 snprintf(v, sizeof(v), "%d km/h", (int)lroundf(st.windKmh));
      if (st.gustKmh > -900 && st.gustKmh > st.windKmh) appendf(v, sizeof(v), "  gust %d", (int)lroundf(st.gustKmh));
      detailRow(row++, "WIND", v, TFT_YELLOW);
    }
    if (st.pressureHpa > -900) {
      snprintf(v, sizeof(v), "%.1f hPa", st.pressureHpa);
      detailRow(row++, "PRESSURE", v, TFT_YELLOW);
    }
  }
  // Yorum ve durum yazıları: satıra sığmazsa ikiye bölünür
  for (int k = 0; k < 2 && row < DET_ROWS; k++) {
    const char* text = k == 0 ? st.comment : st.status;
    if (!text[0]) continue;
    snprintf(v, sizeof(v), "%.24s", text);
    detailRow(row++, k == 0 ? "COMMENT" : "STATUS", v, TFT_WHITE);
    if (strlen(text) > 24 && row < DET_ROWS) {
      snprintf(v, sizeof(v), "%.24s", text + 24);
      detailRow(row++, "", v, TFT_WHITE);
    }
  }
}

static void drawStation() {
  const AprsStation& st = selStation;
  char buf[48];
  lcd.fillScreen(TFT_BLACK);
  lcd.drawRect(MARGIN, MARGIN, 470, 470, green);
  lcd.setTextDatum(top_center);
  lcd.setTextSize(3);
  lcd.setTextColor(TFT_YELLOW, TFT_BLACK);
  lcd.drawString(st.name, 240, 10);
  lcd.setTextSize(2);
  lcd.setTextColor(greenBright, TFT_BLACK);
  lcd.drawString(aprsGlyphName(aprsGlyph(st.symTable, st.symCode)), 240, 46);
  if (st.isObject && st.from[0]) snprintf(buf, sizeof(buf), "object reported by %.9s", st.from);
  else                           snprintf(buf, sizeof(buf), "APRS symbol %c%c", st.symTable, st.symCode);
  lcd.setTextColor(green, TFT_BLACK);
  lcd.drawString(buf, 240, 72);
  lcd.drawFastHLine(15, 130, 450, greenDark);
  drawStationRows();
  uiButton(150, DET_BTN_Y, 180, DET_BTN_H, "BACK", false);
}

// Seçili istasyonu tablodan tazeler (yeni paket gelmiş olabilir) ve satırları yeniler
static void updateStation() {
  const int i = aprsFindStation(selStation.name);
  if (i >= 0) selStation = stations[i];
  drawStationRows();
}

// ---------- APRS: beacon (kendi konumunu bildirme) sayfası ----------
enum { BCN_ON = 0, BCN_PRECISION, BCN_SYMBOL, BCN_COMMENT, BCN_STATUS, BCN_INTERVAL, BCN_ROWS };
const int BCN_BTN_Y = 404, BCN_BTN_H = 60, BCN_SEND_X = 20, BCN_SEND_W = 210, BCN_BACK_X = 250, BCN_BACK_W = 210;

static void drawBeaconRow(int row) {
  char v[28];
  switch (row) {
    case BCN_ON:        drawValueRow(row, "BEACON", beaconOn ? "ON" : "OFF");                          break;
    case BCN_PRECISION: drawValueRow(row, "POSITION", beaconExact ? "EXACT" : "APPROX 1-2 km");        break;
    case BCN_SYMBOL:    drawValueRow(row, "SYMBOL", BEACON_SYM_NAME[beaconSymIdx]);                    break;
    case BCN_COMMENT:
      snprintf(v, sizeof(v), "%.20s%s", beaconComment[0] ? beaconComment : "(none)", strlen(beaconComment) > 20 ? ".." : "");
      drawValueRow(row, "COMMENT", v);
      break;
    case BCN_STATUS:
      snprintf(v, sizeof(v), "%.20s%s", beaconStatus[0] ? beaconStatus : "(none)", strlen(beaconStatus) > 20 ? ".." : "");
      drawValueRow(row, "STATUS", v);
      break;
    default:
      snprintf(v, sizeof(v), "%d min", BEACON_MIN[beaconIntIdx]);
      drawValueRow(row, "EVERY", v);
      break;
  }
}

// Satırların altındaki bilgi: en son ne zaman gönderildi ya da neden gönderilmiyor
static void drawBeaconInfo() {
  char buf[48];
  uint16_t color = green;
  const uint32_t now = millis();
  if (!cfgCall[0])                      { snprintf(buf, sizeof(buf), "Set your callsign first.");          color = TFT_YELLOW; }
  else if (!beaconOn)                   { snprintf(buf, sizeof(buf), "Beacon is off: nothing is sent.");   color = greenDim; }
  else if (aprsState != APRS_ONLINE)    { snprintf(buf, sizeof(buf), "Not connected to APRS-IS.");         color = TFT_YELLOW; }
  else if (!aprsVerified)               { snprintf(buf, sizeof(buf), "Login not verified: cannot send.");  color = TFT_YELLOW; }
  else if (beaconSent) {
    const uint32_t age = (now - beaconLastMs) / 1000;
    if (age < 120) snprintf(buf, sizeof(buf), "Last sent %lu s ago.", (unsigned long)age);
    else           snprintf(buf, sizeof(buf), "Last sent %lu min ago.", (unsigned long)(age / 60));
  } else {
    const int32_t wait = (int32_t)(beaconNotBeforeMs - now) / 1000;
    snprintf(buf, sizeof(buf), "First beacon in %ld s.", (long)(wait > 0 ? wait : 0));
  }
  lcd.fillRect(15, 352, 450, 46, TFT_BLACK);
  uiCenterText(buf, 354, color);
  uiCenterText("Position: SETTINGS > LOCATION", 378, greenDim);
}

static void drawBeacon() {
  uiTitle("BEACON");
  for (int i = 0; i < BCN_ROWS; i++) drawBeaconRow(i);
  drawBeaconInfo();
  uiButton(BCN_SEND_X, BCN_BTN_Y, BCN_SEND_W, BCN_BTN_H, "SEND NOW", false);
  uiButton(BCN_BACK_X, BCN_BTN_Y, BCN_BACK_W, BCN_BTN_H, "BACK", false);
}

static void beaconTap(int row) {
  switch (row) {
    case BCN_ON:        beaconOn = !beaconOn;                               break;
    case BCN_PRECISION: beaconExact = !beaconExact;                         break;
    case BCN_SYMBOL:    beaconSymIdx = (uint8_t)((beaconSymIdx + 1) & 3);   break;
    case BCN_INTERVAL:  beaconIntIdx = (uint8_t)((beaconIntIdx + 1) % 3);   break;
    case BCN_COMMENT:
      openKeyboard(KB_BCN_COMMENT, "BEACON COMMENT", "shown with your station", beaconComment, 36, 0);
      return;
    default:
      openKeyboard(KB_BCN_STATUS, "STATUS TEXT", "empty = no status packet", beaconStatus, 40, 0);
      return;
  }
  // İlk gönderim, ayarlar bitsin diye son değişiklikten 30 saniye sonraya kalır
  if (!beaconSent) beaconNotBeforeMs = millis() + 30000;
  saveSettings();
  drawBeaconRow(row);
  drawBeaconInfo();
}

// ---------- Ekranlar arası geçiş ve dokunma olayları ----------
static uint32_t lastFetchReqMs = 0;       // son veri isteğinin zamanı

static void showScreen(int id) {
  screen = id;
  // Ayar sayfalarından çıkıldıysa ve konum/menzil değiştiyse veriyi yenile
  if (dataDirty && (id == SCR_RADAR || id == SCR_LIST || id == SCR_MENU)) {
    dataDirty = false;
    fetchWanted = true;
  }
  if (id == SCR_RADAR)           needFullPush = true;   // tuvalin tamamı yeniden kopyalanır
  else if (id == SCR_APRS)       drawAprsScreen(true);
  else if (id == SCR_STATION)    drawStation();
  else if (id == SCR_BEACON)     drawBeacon();
  else if (id == SCR_LIST)       drawListPage();
  else if (id == SCR_DETAIL)     drawDetail();
  else if (id == SCR_MENU)       drawMenu();
  else if (id == SCR_WIFI_LIST)  drawWifiList();
  else if (id == SCR_KEYBOARD)   drawKeyboard();
  else if (id == SCR_TOUCH_TEST) drawTouchTest();
  else if (id == SCR_SETTINGS)   drawSettings();
  else if (id == SCR_LOCATION)   drawLocation();
}

// WiFi kurulumunu kapatır; bağlantı yoksa kayıtlı ağı arka planda denemeye devam eder
static void endWifiSetup() {
  if (!wifiSetupActive) return;
  wifiSetupActive = false;
  if (WiFi.status() != WL_CONNECTED && cfgSsid[0]) WiFi.begin(cfgSsid, cfgPass);
}

static void leaveWifiSetup() {
  endWifiSetup();
  showScreen(wifiSetupFromBoot ? homeScreen() : SCR_MENU);
}

// Uçak radarı ile APRS haritası arasında geçer ve seçimi kaydeder
static void setMode(int mode) {
  appMode = (uint8_t)mode;
  saveSettings();
  if (mode == MODE_RADAR) invalidateData();             // eski uçak verisi bayat: yenisi istenir
  showScreen(homeScreen());
}

static void kbPress(int k) {
  const int code = kbKeyCode(k);
  if (code == KEY_NONE) return;

  if (code == KEY_OK || code == KEY_CANCEL) {
    const bool ok = (code == KEY_OK);
    if (kbPurpose == KB_WIFI_PASS) {
      if (ok) wifiConnectSelected(kbText);
      else    showScreen(SCR_WIFI_LIST);
      return;
    }
    if (kbPurpose == KB_BCN_COMMENT || kbPurpose == KB_BCN_STATUS) {       // bunlar boş bırakılabilir
      if (ok) {
        if (kbPurpose == KB_BCN_COMMENT) aprsCleanText(beaconComment, sizeof(beaconComment), kbText);
        else                             aprsCleanText(beaconStatus, sizeof(beaconStatus), kbText);
        if (!beaconSent) beaconNotBeforeMs = millis() + 30000;
        saveSettings();
      }
      showScreen(SCR_BEACON);
      return;
    }
    // Konum alanları. Boş bırakılıp OK denirse değer değişmez.
    if (ok && kbText[0]) {
      if (kbPurpose == KB_LOC_NAME) {
        snprintf(homeName, sizeof(homeName), "%.16s", kbText);
      } else if (kbPurpose == KB_CALLSIGN) {
        // Çağrı işareti: 3-9 karakter, harf / rakam / tire (ör. TA1ABC ya da TA1ABC-7)
        const size_t n = strlen(kbText);
        bool valid = n >= 3 && n <= 9;
        for (size_t c = 0; c < n; c++) {
          kbText[c] = (char)toupper((unsigned char)kbText[c]);
          if (!isalnum((unsigned char)kbText[c]) && kbText[c] != '-') valid = false;
        }
        if (!valid) {
          kbShowError("INVALID: e.g. TA1ABC or TA1ABC-7");
          return;
        }
        snprintf(cfgCall, sizeof(cfgCall), "%.9s", kbText);
      } else {
        const bool isLat = (kbPurpose == KB_LOC_LAT);
        double v = 0;
        if (!parseCoordinate(kbText, isLat ? 90.0 : 180.0, v)) {
          kbShowError(isLat ? "INVALID: USE -90 .. 90" : "INVALID: USE -180 .. 180");
          return;                         // klavyede kal, düzeltilsin
        }
        applyLocation(isLat ? v : homeLat, isLat ? homeLon : v);
      }
      saveSettings();
    }
    showScreen(kbPurpose == KB_CALLSIGN ? SCR_SETTINGS : SCR_LOCATION);    // açıldığı sayfaya dön
    return;
  }
  if (code == KEY_SHIFT) { kbMode ^= 1; drawAllKeys(); return; }               // 0<->1, 2<->3
  if (code == KEY_MODE)  { kbMode = (kbMode < 2) ? 2 : 0; drawAllKeys(); return; }

  const int len = (int)strlen(kbText);
  if (code == KEY_DEL) {
    if (len > 0) kbText[len - 1] = '\0';
  } else if (len < kbMaxLen) {
    kbText[len] = (char)code;
    kbText[len + 1] = '\0';
  }
  kbDrawText();

  if (kbFlashKey >= 0 && kbFlashKey != k) kbDrawKey(kbFlashKey, false);
  kbDrawKey(k, true);                     // basılan tuş kısa süre parlak görünür
  kbFlashKey = k;
  kbFlashUntil = millis() + 120;
}

static void wifiListTap(int x, int y) {
  if (inRect(x, y, 12, WL_BTN_Y, 132, WL_BTN_H)) {              // RESCAN
    wifiScan();
    drawWifiList();
  } else if (inRect(x, y, 152, WL_BTN_Y, 84, WL_BTN_H)) {       // <
    if (scanPage > 0) { scanPage--; drawWifiList(); }
  } else if (inRect(x, y, 244, WL_BTN_Y, 84, WL_BTN_H)) {       // >
    if ((scanPage + 1) * WL_ROWS < scanCount) { scanPage++; drawWifiList(); }
  } else if (inRect(x, y, 336, WL_BTN_Y, 132, WL_BTN_H)) {      // BACK
    leaveWifiSetup();
  } else {
    for (int r = 0; r < WL_ROWS; r++) {
      const int i = scanPage * WL_ROWS + r;
      if (i >= scanCount) break;
      if (!inRect(x, y, 12, WL_ROW_Y0 + r * WL_ROW_H, 456, WL_ROW_H - 6)) continue;
      snprintf(selSsid, sizeof(selSsid), "%s", scanSsid[i]);
      selOpen = scanOpen[i];
      if (selOpen) {
        wifiConnectSelected("");
      } else {
        // Kayıtlı ağ seçildiyse eski şifre hazır gelir
        openKeyboard(KB_WIFI_PASS, "PASSWORD FOR", selSsid, strcmp(selSsid, cfgSsid) == 0 ? cfgPass : "", 63, 0);
      }
      break;
    }
  }
}

static void settingTap(int row) {
  if (appMode == MODE_APRS) {                           // APRS modunun satırları
    char now[40];
    switch (row) {
      case ASET_LOCATION:
        showScreen(SCR_LOCATION);
        return;
      case ASET_CALLSIGN:
        snprintf(now, sizeof(now), "now: %s", cfgCall[0] ? cfgCall : "(not set)");
        openKeyboard(KB_CALLSIGN, "YOUR CALLSIGN", now, "", 9, 1);
        return;
      case ASET_ROTATION:
        displayRotation = (displayRotation + 1) & 3;
        applyRotation();
        saveSettings();
        drawSettings();
        return;
      case ASET_BRIGHT: mapDimIdx = (uint8_t)((mapDimIdx + 1) & 3);     break;
      case ASET_LABELS: aprsLabels = !aprsLabels;                       break;
      case ASET_BEACON:
        showScreen(SCR_BEACON);
        return;
      default:          aprsKeepIdx = (uint8_t)((aprsKeepIdx + 1) & 3); break;
    }
    saveSettings();
    drawSettingRow(row);
    return;
  }
  switch (row) {
    case SET_LOCATION:
      showScreen(SCR_LOCATION);
      return;
    case SET_ROTATION:                    // ekran hemen yeni yönde yeniden çizilir
      displayRotation = (displayRotation + 1) & 3;
      applyRotation();
      saveSettings();
      drawSettings();
      return;
    case SET_RANGE:
      applyRange((rangeIdx + 1) % RANGE_STEPS, unitDist);
      break;
    case SET_UNITS: {
      const int next = (unitPreset() + 1) % UNIT_PRESETS;
      // Mesafe birimi değişiyorsa menzil de değişir ve veri yenilenir
      if (UNIT_PRESET[next][0] != unitDist) applyRange(rangeIdx, UNIT_PRESET[next][0]);
      unitAlt = UNIT_PRESET[next][1];
      unitSpd = UNIT_PRESET[next][2];
      break;
    }
    case SET_LABELS: labelMode = (uint8_t)((labelMode + 1) % 3); break;
    case SET_TRAILS: showTrails = !showTrails;                   break;
    default:         smoothMotion = !smoothMotion;               break;
  }
  saveSettings();
  drawSettingRow(row);
  if (row == SET_UNITS) drawSettingRow(SET_RANGE);      // menzil yazısı da birimle değişir
}

static void locationTap(int row) {
  char now[40];
  if (row == LOC_NAME) {
    snprintf(now, sizeof(now), "now: %.16s", homeName);
    openKeyboard(KB_LOC_NAME, "LOCATION NAME", now, "", 16, 1);
  } else if (row == LOC_LAT) {
    snprintf(now, sizeof(now), "now %.4f  (-90 .. 90)", homeLat);
    openKeyboard(KB_LOC_LAT, "LATITUDE", now, "", 10, 2);
  } else {
    snprintf(now, sizeof(now), "now %.4f  (-180 .. 180)", homeLon);
    openKeyboard(KB_LOC_LON, "LONGITUDE", now, "", 11, 2);
  }
}

static void handleTap(int x, int y) {
  switch (screen) {
    case SCR_RADAR: {
      const int i = planeAt(x, y);        // bir uçağa dokunulduysa ayrıntısı, yoksa liste
      if (i >= 0) openDetail(i, true);
      else        showScreen(SCR_LIST);
      break;
    }

    case SCR_LIST:
      if (y < LIST_ROW_Y0 - 4) {                                  // üst çubuk
        if (x < LB_RADAR_X + LB_RADAR_W + 4)      showScreen(SCR_RADAR);
        else if (x >= LB_MENU_X - 4)              showScreen(SCR_MENU);
        else if (x < LB_PREV_X + LB_PREV_W + 20)  { if (listPage > 0) { listPage--; drawListRows(); } }
        else if (x >= LB_NEXT_X - 20)             { if (listPage + 1 < listPageCount()) { listPage++; drawListRows(); } }
      } else if (y < LIST_ROW_Y0 + LIST_ROWS * LIST_ROW_H) {      // bir satır: ayrıntıyı aç
        const int k = listPage * LIST_ROWS + (y - LIST_ROW_Y0) / LIST_ROW_H;
        if (y >= LIST_ROW_Y0 && k < planeCount) openDetail(listOrder[k], false);
      } else {
        showScreen(SCR_RADAR);                                    // alt bölüm: radara dön
      }
      break;

    case SCR_DETAIL:
      if (inRect(x, y, DET_BACK_X, DET_BTN_Y, DET_BACK_W, DET_BTN_H)) {
        showScreen(detailFromRadar ? SCR_RADAR : SCR_LIST);
      } else if (inRect(x, y, DET_TRACK_X, DET_BTN_Y, DET_TRACK_W, DET_BTN_H)) {
        if (strcmp(trackHex, selPlane.hex) == 0) trackHex[0] = '\0';           // izlemeyi bırak
        else snprintf(trackHex, sizeof(trackHex), "%s", selPlane.hex);
        findTrackedPlane();
        drawDetailButtons();
      }
      break;

    case SCR_MENU:
      for (int i = 0; i < MENU_ITEMS; i++) {
        if (!inRect(x, y, MENU_X, MENU_Y0 + i * MENU_DY, MENU_W, MENU_H)) continue;
        if (i == MENU_MODE)          setMode(appMode == MODE_APRS ? MODE_RADAR : MODE_APRS);
        else if (i == MENU_SETTINGS) showScreen(SCR_SETTINGS);
        else if (i == MENU_WIFI)     enterWifiSetup(false);
        else if (i == MENU_TOUCH)    showScreen(SCR_TOUCH_TEST);
        else                         showScreen(homeScreen());
        break;
      }
      break;

    case SCR_APRS:
      if (y < LB_Y + LB_H + 8) {                                  // üst çubuk
        if (x < LB_RADAR_X + LB_RADAR_W + 4) {
          setMode(MODE_RADAR);
        } else if (x >= LB_MENU_X - 4) {
          showScreen(SCR_MENU);
        } else if (x < LB_PREV_X + LB_PREV_W + 4) {               // uzaklaş
          if (mapZoom > MAP_ZOOM_MIN) { mapZoom--; lcd.fillScreen(TFT_BLACK); saveSettings(); drawAprsScreen(false); }
        } else if (x >= LB_NEXT_X - 4) {                          // yakınlaş
          if (mapZoom < MAP_ZOOM_MAX) { mapZoom++; lcd.fillScreen(TFT_BLACK); saveSettings(); drawAprsScreen(false); }
        } else {                                                  // ortadaki yazı: parlaklık
          mapDimIdx = (uint8_t)((mapDimIdx + 1) & 3);
          lcd.fillScreen(TFT_BLACK);                              // ayar flaşa yazılırken ekran bozulmasın
          saveSettings();
          drawAprsScreen(false);
        }
      } else {                                                    // haritada bir istasyon
        const int i = aprsStationAt(x, y);
        if (i >= 0) {
          selStation = stations[i];
          showScreen(SCR_STATION);
        }
      }
      break;

    case SCR_STATION:
      if (inRect(x, y, 150, DET_BTN_Y, 180, DET_BTN_H)) showScreen(SCR_APRS);
      break;

    case SCR_BEACON:
      if (inRect(x, y, BCN_BACK_X, BCN_BTN_Y, BCN_BACK_W, BCN_BTN_H)) {
        showScreen(SCR_SETTINGS);
      } else if (inRect(x, y, BCN_SEND_X, BCN_BTN_Y, BCN_SEND_W, BCN_BTN_H)) {
        // Elle gönderim: bağlı ve doğrulanmışsa, dakikada en çok bir kez
        if (beaconOn && aprsState == APRS_ONLINE && aprsVerified && (!beaconSent || millis() - beaconLastMs >= 60000)) beaconNow = true;
      } else {
        for (int i = 0; i < BCN_ROWS; i++) {
          if (inRect(x, y, SET_X, SET_Y0 + i * SET_DY, SET_W, SET_H)) { beaconTap(i); break; }
        }
      }
      break;

    case SCR_SETTINGS:
      if (inRect(x, y, SET_BACK_X, SET_BACK_Y, SET_BACK_W, SET_BACK_H)) {
        showScreen(SCR_MENU);
        break;
      }
      for (int i = 0; i < SET_ROWS; i++) {
        if (inRect(x, y, SET_X, SET_Y0 + i * SET_DY, SET_W, SET_H)) { settingTap(i); break; }
      }
      break;

    case SCR_LOCATION:
      if (inRect(x, y, SET_BACK_X, SET_BACK_Y, SET_BACK_W, SET_BACK_H)) {
        showScreen(SCR_SETTINGS);
        break;
      }
      for (int i = 0; i < LOC_ROWS; i++) {
        if (inRect(x, y, SET_X, SET_Y0 + i * SET_DY, SET_W, SET_H)) { locationTap(i); break; }
      }
      break;

    case SCR_TOUCH_TEST:
      if (inRect(x, y, 170, 408, 140, 56)) showScreen(SCR_MENU);
      break;

    case SCR_WIFI_LIST:
      wifiListTap(x, y);
      break;

    case SCR_KEYBOARD: {
      const int k = kbKeyAt(x, y);
      if (k >= 0) kbPress(k);
      break;
    }

    case SCR_WIFI_RESULT:
      if (wifiResultOk) {
        if (inRect(x, y, 150, RES_BTN_Y, 180, RES_BTN_H)) {     // OK: radara dön, veriyi hemen iste
          wifiSetupActive = false;
          haveResult = false;
          apiOk = false;
          fetchWanted = true;
          showScreen(homeScreen());
        }
      } else if (inRect(x, y, 40, RES_BTN_Y, 180, RES_BTN_H)) { // RETRY: yazılan şifre korunur
        if (selOpen) wifiConnectSelected("");
        else         showScreen(SCR_KEYBOARD);
      } else if (inRect(x, y, 260, RES_BTN_Y, 180, RES_BTN_H)) {
        showScreen(SCR_WIFI_LIST);
      }
      break;
  }
}

// BOOT tuşuna kısa basış: radar <-> liste; diğer ekranlarda "radara dön"
static void handleBack() {
  if (screen == SCR_RADAR)      showScreen(SCR_LIST);
  else if (screen == SCR_LIST)  showScreen(SCR_RADAR);
  else if (screen != SCR_APRS)  { endWifiSetup(); showScreen(homeScreen()); }
}

// Dokunmatiği ve BOOT tuşunu yoklar. Olay, parmak ekrana değdiği anda üretilir.
static void pollInput(uint32_t now) {
  static uint32_t lastPoll = 0, lastUpMs = 0, bootDownMs = 0;
  static bool wasDown = false, bootWasDown = false, bootLong = false;
  if (splitScreen) return;                // 800x480: dokunmatik arayüz yok
  if (now - lastPoll < 15) return;
  lastPoll = now;

  // Basılı gösterilen klavye tuşunu normale döndür
  if (kbFlashKey >= 0 && now >= kbFlashUntil) {
    if (screen == SCR_KEYBOARD) kbDrawKey(kbFlashKey, false);
    kbFlashKey = -1;
  }

  int x = 0, y = 0;
  const bool down = touchRead(x, y);
  if (down) {
    touchToScreen(x, y);
    if (screen == SCR_TOUCH_TEST) touchTestPoint(x, y);
    if (!wasDown && now - lastUpMs > 40) {
      Serial.printf("Dokunma: x=%d y=%d (ekran %d)\n", x, y, screen);
      handleTap(x, y);
    }
  } else if (wasDown) {
    lastUpMs = now;
  }
  wasDown = down;

  // BOOT tuşu: kısa basış = geri, 1,5 sn basılı tutma = dokunmatik testi
  // (dokunmatik yanlış yere basıyorsa bile bu teste ulaşılabilsin diye)
  const bool boot = (digitalRead(PIN_BOOT_BTN) == LOW);
  if (boot && !bootWasDown) {
    bootDownMs = now;
    bootLong = false;
  }
  if (boot && !bootLong && now - bootDownMs >= 1500) {
    bootLong = true;
    endWifiSetup();
    showScreen(SCR_TOUCH_TEST);
  }
  if (!boot && bootWasDown && !bootLong && now - bootDownMs >= 30) handleBack();
  bootWasDown = boot;
}

// ============================================================================
// [7] SETUP / LOOP
// ============================================================================
static bool radarVisible() { return splitScreen || screen == SCR_RADAR; }

// Yeni uçak verisi uygulandı: açık olan sayfayı güncelle
static void refreshDataViews() {
  if (splitScreen)                drawAircraftList();
  else if (screen == SCR_LIST)    drawListRows();
  else if (screen == SCR_DETAIL)  updateDetail();
}


void setup() {
  Serial.begin(115200);
  delay(200);

  if (!psramFound()) {
    // Kare tamponu PSRAM'de durur; PSRAM yoksa ekran çalışamaz
    for (;;) {
      Serial.println("HATA: PSRAM bulunamadi. Tools > PSRAM > \"OPI PSRAM\" secin.");
      delay(2000);
    }
  }

  detectBoard();
  if (subBoard == 2) {
    initGC9503();
    touchInit();
  }

  lcd.configure(boardRev, subBoard);
  if (!lcd.init()) Serial.println("HATA: LCD baslatilamadi.");
  lcd.fillScreen(TFT_BLACK);

  setupLayout(subBoard == 3);
  setupColors();
  pinMode(PIN_BOOT_BTN, INPUT_PULLUP);

  // Radar tuvali: 16 renk, dahili RAM (hızlı). Sığmazsa PSRAM'e düşer (yavaş).
  radarCanvas.setColorDepth(4);
  radarCanvas.setPsram(false);
  if (!radarCanvas.createSprite(480, 480)) {
    Serial.println("UYARI: Tuval dahili RAM'e sigmadi, PSRAM kullaniliyor (yavas).");
    radarCanvas.setPsram(true);
    if (!radarCanvas.createSprite(480, 480)) {
      Serial.println("HATA: Radar tuvali icin bellek ayrilamadi.");
      showMessage("SPRITE ALLOC FAILED", nullptr);
      for (;;) delay(1000);
    }
  }
  setupPalette();

  if (!allocPlaneBuffers()) {
    Serial.println("HATA: Ucak dizileri icin bellek ayrilamadi.");
    showMessage("OUT OF MEMORY", nullptr);
    for (;;) delay(1000);
  }

  loadSettings();
  if (splitScreen) displayRotation = 0;   // 800x480: döndürme yok
  applyRotation();
  WiFi.mode(WIFI_STA);
  if (cfgSsid[0]) {
    showMessage("Connecting WiFi...", cfgSsid);
    WiFi.begin(cfgSsid, cfgPass);
    const uint32_t wifiStart = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 15000) delay(250);
  }

  wifiOk = (WiFi.status() == WL_CONNECTED);
  if (wifiOk) {
    Serial.printf("WiFi baglandi: %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("WiFi bagli degil.");
    if (splitScreen) {                    // dokunmatik arayüz yok: yalnızca bilgi ver
      showMessage("WiFi FAILED", "check SSID / password");
      delay(2000);
    }
  }
  configTzTime(TZ_INFO, "pool.ntp.org", "time.google.com");

  dataMutex = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(fetchTask, "fetchTask", 16384, nullptr, 1, &fetchTaskHandle, 0);
  lastFetchReqMs = millis();
  if (wifiOk && appMode == MODE_RADAR) requestFetch();

  lcd.fillScreen(TFT_BLACK);
  if (splitScreen) {
    drawInfoPanel();
  } else if (!wifiOk) {
    enterWifiSetup(true);                 // kayıtlı ağ yok ya da bağlanılamadı: ekrandan kur
  } else if (appMode == MODE_APRS) {
    showScreen(SCR_APRS);
  }
}

void loop() {
  static uint32_t lastFrameMs = 0, lastSecondMs = 0, lastFpsMs = 0, frameCount = 0;
  const uint32_t now = millis();

  pollInput(now);

  aprsService(now);

  // Güzergâh sorgusunun cevabı geldi: ayrıntı sayfası açıksa üst bölümü yenile
  if (routeReady) {
    routeReady = false;
    if (screen == SCR_DETAIL) drawDetailHeader();
  }

  // Ayar değişikliği ya da yeni WiFi bağlantısı sonrası: veriyi beklemeden iste
  if (fetchWanted && appMode == MODE_RADAR && !fetchInProgress && !wifiSetupActive) {
    fetchWanted = false;
    lastFetchReqMs = now;
    requestFetch();
  }

  if (now - lastFrameMs < 30) {         // ~33 kare/sn üst sınırı
    delay(1);
    return;
  }
  float dt = (now - lastFrameMs) / 1000.0f;
  if (dt > 0.25f) dt = 0.25f;           // uzun duraklamada çizgi sıçramasın
  lastFrameMs = now;

  // Gelen veri hemen uygulanır (konumlar arada zaten tahminle ilerletiliyor)
  if (applyPendingData()) {
    needFullPush = true;                // uçaklar değişti: tuvalin tamamını kopyala
    refreshDataViews();
  }

  sweepAngle += dt * (360.0f / SWEEP_PERIOD_S);
  if (sweepAngle >= 360.0f) {
    sweepAngle -= 360.0f;
    // Yeni istek: normalde FETCH_INTERVAL_S'de bir, hata varsa daha seyrek
    // (reddedilen istekleri üst üste yollamak IP'nin engellenmesine yol açabilir)
    const float gapS = apiOk ? FETCH_INTERVAL_S : FAIL_RETRY_S;
    if (appMode == MODE_RADAR && !wifiSetupActive && !dataDirty && now - lastFetchReqMs >= (uint32_t)(gapS * 1000.0f)) {
      lastFetchReqMs = now;
      requestFetch();
    }
  }

  if (radarVisible()) {
    frameMs = now;
    drawRadarFrame();
    presentRadar();
    frameCount++;
  }

  if (now - lastSecondMs >= 1000) {
    lastSecondMs = now;
    wifiOk = (WiFi.status() == WL_CONNECTED);
    if (splitScreen)             drawTimePanel();
    else if (screen == SCR_LIST) drawListFooter();
    if (screen == SCR_MENU) drawMenuStatus();
    if (screen == SCR_STATION && (now / 1000) % 5 == 0) updateStation();    // 5 saniyede bir tazele
    if (screen == SCR_BEACON) drawBeaconInfo();
  }

  if (now - lastFpsMs >= 10000) {       // teşhis için: saniyedeki kare sayısı
    if (frameCount > 0) {
      Serial.printf("Kare hizi: %.1f fps | bos dahili RAM: %u KB (en dusuk %u KB)\n",
                    frameCount * 1000.0f / (now - lastFpsMs), (unsigned)(ESP.getFreeHeap() / 1024),
                    (unsigned)(ESP.getMinFreeHeap() / 1024));
    }
    lastFpsMs = now;
    frameCount = 0;
  }
}
