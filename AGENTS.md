# Yapay zekâ yardımcıları için proje rehberi

Bu dosya, bu depoda çalışan yapay zekâ yardımcıları (Claude, Gemini ve ötekiler) içindir. Amaç: her oturumda 25 bin satırı baştan okumadan doğru yere gitmek ve projenin kurallarını çiğnememek. İnsanlar için belgeler: `README.md`, `docs/KULLANIM.md`, `CHANGELOG.md`.

Bir sürüm çıkarırken bu dosyayı da güncelle: dosya haritası, kurallar ve "kartta denendi mi" bölümü eskirse zarar verir.

## 1. Proje bir bakışta

- **Ne:** EVBoard AirRadar, ESP32-S3-LCD-EV-Board için Arduino yazılımı. Modlar: uçak radarı (ADS-B), APRS, MESH (Meshtastic, MQTT üzerinden), uydular, DMR dinleme, HAM RADIO araçları, GPS.
- **Sahibi:** Sabri Serkan Tan, TA6SST. Türkçe yazar, çoğu zaman telefondan. Cevaplar kısa, sonuç başta olmalı.
- **Donanım:** ESP32-S3 N16R16 (16 MB flaş, PSRAM), SUB2 480×480 ekran (GC9503, FT5x06 dokunmatik). SUB3 800×480 desteği kodda var ama hiçbir kartta denenmedi. Ses: ES8311 (çıkış), ES7210 (mikrofon). GPS: NMEA, IO19, yalnızca alış.
- **Dil:** cihaz ekranındaki bütün yazılar İngilizce; kod yorumları, belgeler ve commit iletileri Türkçe.
- **Lisans:** GPL-3.0-or-later. `src/ambe/` GPL-2.0-or-later (patent uyarısı README'de).
- **Sürüm:** `EVBoard_AirRadar.ino` içinde `FW_VERSION`. Sürüm geçmişi `CHANGELOG.md`.

## 2. Dosya haritası

```
EVBoard_AirRadar/
├── EVBoard_AirRadar.ino   ana dosya (~21.400 satır): aşağıdaki tabloya bak
├── 55_mors_dtmf.ino       Mors çalıştırıcı, Mors çözücü, DTMF ekranları
├── 57_aprs_rf.ino         APRS RF çözücü: mikrofondan 1200 baud AFSK / AX.25 (yalnızca dinler)
├── 60_sstv.ino            SSTV alıcı, galeri, gönderme, ekranlar
├── 70_vhfdx.ino           VHF DX: PSK Reporter MQTT, tropo göstergesi, APRS doğrudan duyum
├── 75_tema_dongu.ino      renk temaları (GREEN / AMBER / RED / AUTO NIGHT) ve otomatik sayfa döngüsü
├── 78_kutu_menuler.ino    kutulu menüler: PROPAGATION (SCR_PROP_MENU), SETTINGS, mod menüleri; tileBox / tileIcon / tileAt
├── 79_yayilim_ozet.ino    yayılım özeti ALL VIEW (SCR_PROP_ALL), Ay / EME (çevrimdışı hesap), gösterge açıklama kartları
├── 80_web.ino             web paneli (WEB_PAGE, HTTP sunucusu, /api/...), Web OTA
└── src/
    ├── ambe/              DMR AMBE+2 ses çözücü (mbelib-neo uyarlaması), dmr_ambe.cpp bağlayıcı
    ├── audio_dsp.h        8→16 kHz FIR, DMR tekrar tamponu
    ├── ham_extras.h       HF bant matrisi, FSPL, Koch/Farnsworth, önek ve izleme listesi yardımcıları
    ├── mesh_crypto.h      Meshtastic AES-CTR
    └── storage_atomic.h   FsLockGuard, .tmp + rename + CRC32 kayıt, fsAtomicRecover
Code/repeaters.csv         Türkiye röle listesi (cihaz bunu GitHub'dan indirir)
scripts/validate_repeaters.py
docs/KULLANIM.md, docs/MANUAL.md   kullanım kılavuzu (TR / EN), docs/img/manual/ ekran görüntüleri
sketch.yaml (kökte ve sketch klasöründe, aynı olmalı), platformio.ini, .github/workflows/build.yml
```

Ana dosyanın içi, sırayla (satır numaraları kayar; başlığı `grep` ile bul):

| Bölüm | Aranacak başlık ya da ad |
|---|---|
| Ayarlar, pinler, `FW_VERSION` | dosyanın başı |
| Ortak türler ve modüllerin paylaştığı değişkenler | `struct BandSeg` … `struct DxSpot`, "modülünün … tanımları" yorumları |
| APRS çözücü, hava geçmişi | `aprsParseLine`, `struct AprsStation` |
| ADS-B indirme ve çözme | `fetchFromSource` |
| Uydular: TLE, SGP4, geçişler | `satRun`, "Uydu: yörünge hesabı" |
| MESH bağlantısı, yayılım / POTA / açılış verisi | `meshConnect`, `propRun`, `potaRun`, `openRun` |
| **İndirme görevi** (çekirdek 0) | `fetchTask` |
| Radar çizimi, ekran yardımcıları | `drawRadar`, `uiButton`, `uiTitle` |
| WiFi, ayarlar, NVS | `saveSettings`, `loadSettings`, "Kayıtlı WiFi ağları" |
| APRS ekranları, mesajlar, gönderim | "APRS:" başlıkları |
| Ses: I2S, ES8311, mikrofon, DTMF süzgeçleri | `audioTask`, `micFeed`, `sndBegin` |
| DMR: BrandMeister Last Heard, Open Terminal, AMBE görevi | `dmrService`, `otHandle`, `ambeTask` |
| HAM RADIO: saat, işaret istasyonları, bant planı, araçlar | "HAM RADIO", "TOOLS:" başlıkları |
| LOGBOOK, GPS, EMERGENCY, DX CLUSTER, röleler, görüş hattı | `qsoLoad`, `gpsService`, `dxcService`, `rptLoad`, `losRun` |
| Yayılım, aurora, açılış ekranları, METAR | `drawPropagation`, `drawAurora`, `metarService` |
| MESH ekranları ve mesajlar | "MESH:" başlıkları |
| Açılış ekranı, SYS INFO | `drawHome`, `drawSysInfo` |
| **Ekran geçişi ve dokunma dağıtımı** | `showScreen`, `handleTap` çevresi (`case SCR_…`) |
| `setup` ve `loop` | dosyanın sonu |

## 3. Arduino'nun birleştirme kuralı (modül eklerken ya da taşırken)

Arduino, sketch klasöründeki `.ino` dosyalarını şu sırayla **tek dosya gibi birleştirir**: önce klasörle aynı adlı ana dosya, sonra ötekiler ada göre. Bunun sonuçları:

- **İşlevler** her yerden çağrılabilir: araç bütün işlevler için kendiliğinden prototip üretir.
- **Değişkenler, sabitler ve türler** kullanılmadan önce tanımlanmış olmalıdır. Sekme dosyasındaki bir değişkeni ana dosya kullanıyorsa o tanım ana dosyanın başındaki ortak bloğa alınır. Sekme dosyası ana dosyadaki her şeyi görür.
- Kendi tanımladığın `struct` türünü işlev imzasında kullanma (prototip türden önce üretilir); dizin ya da temel tür geçir, sonucu dosya düzeyinde bir değişkene yaz (örnek: `moonCompute` -> `moonR`), ya da türü ana dosyanın başına koy.
- Sekme dosyaları ada göre sıralı birleşir: bir sekme yalnızca kendinden ÖNCEKİ dosyaların değişkenlerini görür (işlevler her yönde çağrılabilir). Sonraki dosyadaki bir değere ihtiyaç varsa onu veren küçük bir işlev yaz (örnek: `moonTileHint`).
- Tek satıra sığdırılmış işlev tanımı yazma (`static void f() { ... }`); bazı prototip üreteçleri atlıyor. Gövdeyi alt satıra aç.
- Varsayılan bağımsız değişkeni tanıma yazma; dosyanın başındaki bildirimlere yaz ("Varsayılan bağımsız değişkenli işlevler" yorumunun altı).
- Ana dosyayla modül arasındaki bağ yalnızca **işlev çağrısı** olsun. Örnek: `70_vhfdx.ino` için ana dosyada yalnızca `vhfJob` / `vhfWxJob` bayrakları, `SCR_HAM_VHFDX`, ve `vhfService`, `vhfConnect`, `vhfWxRun`, `drawVhfDx`, `vhfTap`, `vhfAprsLine` çağrıları vardır.
- Kod taşırken satırları değiştirme; yalnızca yerini değiştir ve gereken tanımları başa al. Doğrulama: derleme ve bütün testler.

## 4. Çalışma düzeni (bozulması kolay yerler)

- **İki çekirdek.** `loop()` çekirdek 1'de: ekran, dokunma, bütün `…Service()` işlevleri. Çekirdek 0'da `fetchTask` (bütün HTTP indirmeleri ve TCP bağlantı kurma), `audioTask`, `ambeTask`.
- **İndirme kalıbı:** ana döngü `xxxJob = true; xTaskNotifyGive(fetchTaskHandle);` der, `fetchTask` `xxxRun()` çağırır, sonuç `xxxPend…` değişkenlerine yazılır ve `xxxReady = true` olur, ana döngüdeki `xxxService()` sonucu alıp ekranı çizer. Yeni indirme eklerken bu kalıbı kopyala (`losRun` / `losService` en kısa örnek).
- **Ortak tampon:** `tileBuf` (256 KB, PSRAM) bütün indirmelerin tamponudur. `TileBufLock` almadan kullanma; `rptReady` ya da `tileInUse` iken bekle.
- **Kalıcı TCP bağlantıları** (APRS-IS, DX Cluster, MESH MQTT, PSK Reporter): bağlantıyı `fetchTask` kurar, okumayı ana döngü yapar (`dxcConnect` / `dxcService` örnek).
- **Flaşa yazmak ekranı titretir** (RGB panel PSRAM'den sürülür). Kayıtları seyrek yap; tek dokunuşta NVS yazıyorsan önce `lcd.fillScreen(TFT_BLACK)`.
- **Dosya sistemi:** FFat (~9,9 MB). Her erişim `FsLockGuard` ile. Kayıtlar `storage_atomic.h` üzerinden (`.tmp` + yeniden adlandırma + CRC32). **İçinde veri olabilecek bölüm asla kendiliğinden biçimlendirilmez**; biçimlendirme yalnızca FACTORY RESET'tedir. Okunamayan dosyanın üstüne yazma (bkz. `/qso.bad`).
- **Ayarlar:** NVS, ad alanı `airradar`, kısa anahtarlar (ör. `vhfal`, `aual`, `dxch`). Yeni anahtar eklersen FACTORY RESET ve (gizli değilse) web yedeği kapsamını düşün.
- **Bellek:** büyük diziler `ps_malloc` ile PSRAM'e. İç bellek TLS için gereklidir; `String` ile büyük gövde okuma.
- **Mikrofon:** örnekler ses görevinde `micProcess`'e gelir; hangi çözücünün alacağını `sstvOn` / `dtmfOn` / `afskOn` bayrakları belirler. Mikrofon kullanan yeni bir ekran eklersen `cwService` içindeki "bu ekranlarda mikrofonu kapatma" koşuluna ve ekran uykusunu engelleyen koşula da ekle.
- **Ses:** SSTV gönderimi sırasında (`sstvTxOn || sstvTxCountMs`) başka hiçbir ses çalınmaz ve kodek kazancı değişmez. `sndBegin()` bunu denetler; atlama.
- **`lcd.pushImage`** bayt sırası çevrilmiş RGB565 ister.
- **Renkler tema süzgecinden geçer.** Arayüz rengi üretirken `lcd.color565(r,g,b)` yazma, `uiRgb(r,g,b)` yaz; `TFT_WHITE`, `TFT_YELLOW`, `TFT_CYAN` zaten süzgeçli tanımlardır ve hazır `green…` değişkenleri temaya göre kurulur. Renkleri dosya düzeyinde sabit dizilere koyma (tema değişince güncellenmez). Resim içeriği (SSTV) süzgeçten geçmez. Tema bloğu ana dosyada türlerden sonra, ilk işlev olarak durur: Arduino bütün prototipleri ilk işlevin önüne koyduğu için türlerden önceye işlev yazma.

### Yeni ekran eklemek için denetim listesi

1. `enum` listesinin **sonuna** `SCR_…` ekle (sıra NVS'te ya da testlerde kullanılıyor olabilir).
2. `drawXxx()` yaz: `uiTitle("…")`, içerik, `uiButton(…)`. Renkler: `green`, `greenBright`, `greenDim`, uyarı `TFT_YELLOW`, özel renk `uiRgb(…)`.
3. `xxxTap(int x, int y)` yaz: `inRect(…)` ile düğmeler; BACK bir üst sayfaya `showScreen(…)`.
4. `showScreen` içindeki çizim zincirine ve dokunma `switch`'ine birer satır ekle.
5. Arka planda işi varsa `xxxService(now)` yaz ve `loop()` içine ekle.
6. Sayfaya girişi üst sayfaya ekle. Menüler kutu düzenindedir: yeni bir yayılım sayfası `drawPropMenu` / `propMenuTap`'e, moda özgü sayfa `menuItems` + `drawMenuTiles`'a kutu olarak eklenir (`tileBox`, simge `tileIcon`). Alt alta düğme sırası ekleme.
7. Kılavuzlara (TR ve EN) bölüm, ekran görüntüsü, CHANGELOG, gerekiyorsa README veri kaynakları tablosu.

## 5. Değişmez kurallar

Bunlar proje sahibinin kararlarıdır; gerekçesini bilmesen de uy.

**Gizlilik ve güvenlik**
- Şifreler (WiFi, MQTT, DMR hotspot) ve MESH kanal anahtarı (PSK) yalnızca cihazın kendi klavyesinden girilir. Web paneli bunları göstermez, değiştirmez, yedeğe koymaz. Kullanıcıdan sohbete şifre yapıştırmasını isteme.
- Web paneli yalnızca WEB SETUP sayfası açıkken çalışır; PIN, `Host`/`Origin` denetimi ve gövde sınırı (12 KB, yüklemeler 8 KB'lık parçalarla) korunur.
- Web'den gelen SSTV gönderme isteği ve Web OTA cihazda elle onaylanır.

**Veri servisleri**
- Yeni bir servis eklemeden önce kullanım koşullarını oku; README'deki "veri kaynakları" tablosuna kaynağı ve istek sıklığını yaz. Sayfa kazıma yok; tarayıcı ya da `Origin` taklidiyle engel aşma yok.
- **SOTA** verisi SOTA yönetiminin izni gelene kadar kapalıdır (`SOTA_API_ALLOWED 0`). Açma.
- **APRS-Agent** (OPENINGS) verisi TA3HX'in izniyle kullanılıyor.
- **PSK Reporter MQTT:** yalnızca 6 m ve 2 m, kendi lokatör karesi ve 8 komşusu, tek bağlantı, artan aralıkla yeniden deneme, ekranda kaynak gösterimi. Bant ya da ülke genelinde abonelik açma.
- **RBN:** doğrudan RBN sunucularına bağlanma; kümenin `set/skimmer` komutunu kullan.
- **TA Mesh** sunucusuna hesap girilmeden bağlanma. Anonim bağlantı yalnızca kullanıcının kendi yazdığı başka sunucuda.
- **Hepburn tropo haritaları** yeniden yayımlanamaz; cihaza alma, yalnızca adres ver.
- ALL VIEW sayfası yeni istek üretmez: alt sayfaların servisleri onu "sayfa açık" sayar ve kendi aralıklarını kullanır. Özet sayfalarına ayrı indirme ekleme.
- Harita karoları (OSM), CelesTrak, adsb.fi, NOAA, pota.app, aviationweather.gov, Open-Meteo: mevcut istek aralıklarını sıklaştırma.

**Radyo ve mevzuat**
- Acil durum frekansı uydurma; kaynağı belli olanları yaz.
- Bant planlarında Türkiye mevzuatı (BTK / KEGM) bağlayıcıdır.
- SA868S / SA818 eklenirse yazılımda 430–440 MHz ile sınırlanır.
- DMR'da cihaz yalnızca dinler. AMBE kodlayıcı ekleme.

**Lisans**
- Lisansı GPL-3.0-or-later ile bağdaşmayan koddan (NC, kapalı, belirsiz lisans) satır kopyalama; yalnızca fikir alınabilir. Başka projelerin ve uygulamaların metinlerini birebir alma.

**Depo**
- README ve kullanıcının yüklediği dosyalar kullanıcınındır: bütününü yeniden yazma, hedefli düzelt.
- `docs/img/mode-page.png` depoda durur, dokunma.
- GitHub'a yalnızca kullanıcı açıkça isteyince gönder.

## 6. Derleme ve doğrulama

- **Depodaki derleme:** `arduino-cli compile --profile sub2 EVBoard_AirRadar` (SUB3 için `--profile sub3 --build-property "compiler.cpp.extra_flags=-DFORCE_SUBBOARD=3"`). Kart paketi `esp32:esp32 3.3.13`, LovyanGFX 1.3.1, ArduinoJson 7.4.3; bölümleme `app3M_fat9M_16MB`, PSRAM OPI.
- **GitHub Actions** (`build.yml`) her gönderimde iki profili derler ve `scripts/validate_repeaters.py` çalıştırır. Gönderimden sonra sonucuna bak.
- **Simülasyon:** davranış testleri (1090 denetim: dokunma akışları, kayıt dosyaları, çözücüler, ağ servislerinin taklitleri, web paneli) depoda değil, Claude'un çalışma ortamındadır. Simülasyonu olmayan bir yardımcı, değiştirdiği yeri en azından derlemeli ve neyi çalıştırıp sınamadığını açıkça yazmalıdır.
- **Web sayfası:** `WEB_PAGE` içindeki JavaScript değişirse `node --check` ile sözdizimini denetle.
- **Dürüst raporlama:** "derlendi", "simülasyonda geçti" ve "kartta denendi" ayrı şeylerdir. Hangisi yapıldıysa onu yaz. Yapmadığın bir doğrulamayı yapılmış gibi yazma.

## 7. Sürüm çıkarırken

1. `FW_VERSION`.
2. `CHANGELOG.md`: en üste, Türkçe, kullanıcının anlayacağı dille; kartta denenip denenmediği.
3. `docs/KULLANIM.md` ve `docs/MANUAL.md`: başlıktaki sürüm, ilgili bölüm, ekran görüntüleri (`docs/img/manual/`).
4. `README.md` ve `README.en.md`: sürüm satırı, özellik listesi, veri kaynakları tablosu, dosya ağacı, "Nasıl sınandı".
5. Bu dosya.
6. Commit iletisi Türkçe, başında sürüm.

## 8. Şu anki durum (5.25.0)

- **Kartta doğrulananlar:** 5.22.0'a kadarki her şey SUB2 kartta denendi (2026-12-09, kullanıcı bildirimi): eski kayıtlar, bölünen modüller, VHF DX, APRS RF çözücü, 5.20.1 düzeltmeleri.
- **Yalnızca simülasyon:** 5.23 temalar ve sayfa döngüsü, 5.24 kutulu menüler, 5.25 yayılım özeti / Ay / gösterge kartları.
- **Yalnızca derleme:** SUB3 (800×480).
- **Süren iş:** ana dosyanın modüllere ayrılması. Ayrılanlar: Mors/DTMF, APRS RF, SSTV, VHF DX, tema/döngü, web paneli. Sıradakiler: LOGBOOK, DX CLUSTER, GPS, HAM araçları, METAR; sonra röleler, yayılım, uydular, MESH, APRS, DMR, WiFi.
- **Yapılacaklar** README'nin "Yapılması planlananlar" bölümündedir (DMR iyileştirmeleri, AFSK1200 APRS çözme, web defter düzenleme, ek donanım).
- **VHF DX tropo göstergesi** kaba bir ilk sürümdür; eşikler gerçek açılımlarla karşılaştırılıp ayarlanacak.
