# S3 – C6 bağlantı protokolü (tasarım taslağı)

Durum: **taslak, henüz kod yok.** Bu belge donanım aşaması için plandır; modüller ve ESP32-C6 geldiğinde
buradaki kararlar kart başında sınanıp kesinleştirilecek. "Açık kararlar" bölümündeki sorular yanıtlanmadan
kod yazılmaz.

## 1. Amaç ve iş bölümü

Kutunun içinde iki işlemci olacak:

| | ESP32-S3 (bu kart) | ESP32-C6 (yardımcı kart) |
|---|---|---|
| Görevi | Ekran, dokunmatik, WiFi, web paneli, kayıt | Modüller: telsiz (SA868S / SA818), GPS, sensörler, ölçüm |
| Kural | **Gösterir** | **Hesaplar** |

- C6 ham veri değil **hazır sonuç** yollar ("SWR 1,32 @ 145,350 MHz"); S3 yalnızca çizer ve saklar.
- **Ses bunun istisnasıdır (karar 2026-12-12):** telsiz sesi C6'da sayısallaştırılıp hattan S3'e gider; sesin
  işlenmesi (hoparlör, mikrofon, AFSK / SSTV / DTMF çözücüleri ve üreteçleri) EV-Board'da yapılır. C6 sesi
  yalnızca örnekler ve çalar, içeriğine bakmaz. Ayrıntı bölüm 5.1.
- Kutu kapandıktan sonra dışarıya **yalnızca S3'ün USB'si** açık olacak. Bu yüzden C6'nın yazılımı da S3
  üzerinden yüklenebilmelidir (bölüm 8).
- Protokol taşıyıcıdan bağımsızdır: önce tek bir UART üzerinde çalışır, aynı çerçeveler ileride ESP-NOW ya da
  TCP üzerinden de taşınabilir.

## 2. Fiziksel bağlantı

- **UART, 921600 baud, 8N1, akış denetimi yok.** S3 tarafında GPIO19 (RX) ve GPIO20 (TX).
- GPIO19 şu an GPS girişidir (`PIN_GPS_RX`). GPS C6'ya taşınır; S3'te GPS verisi protokolden gelir.
- Kurtarma katmanı (bölüm 8.2) kullanılacaksa hat C6'nın UART0'ına bağlanır ve S3'ten C6'nın EN ve BOOT
  uçlarına iki hat daha gider.
- Seviye: iki taraf da 3,3 V; ortak toprak.

## 3. Çerçeve

Her mesaj ikili bir çerçevedir.

```
ham çerçeve :  TÜR  MODÜL  MESAJ  SIRA  [yük: TLV alanları ...]  CRC_L  CRC_H
hatta giden :  COBS(ham çerçeve)  0x00
```

- **COBS** kodlaması yükteki bütün sıfırları kaldırır; `0x00` yalnızca çerçeve sonudur. Hat bozulursa alıcı
  bir sonraki `0x00`'da yeniden eşitlenir.
- **CRC16-CCITT** (çokterimli 0x1021, başlangıç 0xFFFF; "123456789" için 0x29B1), başlık ve yük üzerinden,
  küçük bayt önce.
- Ham çerçeve en çok 1100 bayt (1024 bayt veri + başlık ve alan başlıkları).
- Çok baytlı sayılar küçük bayt önce (little-endian).

### Başlık

| Bayt | Alan | Anlamı |
|---|---|---|
| 0 | TÜR | 1 istek, 2 yanıt, 3 olay (kendiliğinden), 4 akış parçası, 5 ret |
| 1 | MODÜL | 0 sistem, 1 telsiz, 2 GPS, 3 VNA / ölçüm, 4 sensörler |
| 2 | MESAJ | Modüle özgü mesaj numarası (bölüm 5) |
| 3 | SIRA | İsteği gönderen artırır; yanıt aynı numarayı taşır. Olaylarda gönderenin kendi sayacı |

### Yük: etiket – uzunluk – değer (TLV)

```
ETİKET (1 bayt)  UZUNLUK (1 bayt)  DEĞER (UZUNLUK bayt)
```

- Alıcı tanımadığı etiketi **atlar**. Yeni alan eklemek eski yazılımı bozmaz.
- Büyük veriler paketlenmiş dizi olarak tek alanda gider (ör. SWR eğrisi: 101 nokta x 2 bayt). 255 bayttan
  uzun veri "akış parçası" çerçeveleriyle (TÜR 4) bölünür: her parçada konum (offset) ve veri alanı.
- JSON seçilmedi (ayrıştırması ağır, ondalık sayılarda yuvarlama); Protobuf seçilmedi (ek araç zinciri).

### Örnek çerçeveler (hesaplanmış)

Tanışma isteği: TÜR 1, MODÜL 0, MESAJ 0x01, SIRA 7, alan 1 = protokol sürümü 1

```
ham  : 01 00 01 07 01 01 01 F3 A6          (CRC 0xA6F3)
hatta: 02 01 08 01 07 01 01 01 F3 A6 00
```

Telsiz frekansı 439,400 MHz: TÜR 1, MODÜL 1, MESAJ 0x10, SIRA 8, alan 1 = 439400000 Hz

```
ham  : 01 01 10 08 01 04 40 B6 30 1A CD 93  (CRC 0x93CD)
hatta: 0D 01 01 10 08 01 04 40 B6 30 1A CD 93 00
```

## 4. Güvenilirlik

- **İstek – yanıt:** yanıt 200 ms içinde gelmezse istek aynı SIRA ile en çok 3 kez yinelenir. Alıcı aynı
  SIRA'yı ikinci kez görürse işi yeniden yapmaz, önceki yanıtı yineler.
- **Olaylar** (GPS konumu, sinyal seviyesi, PTT durumu) onaysızdır; kaybolan bir sonrakinde yenilenir.
- **Ret** (TÜR 5) bir neden kodu taşır: bilinmeyen mesaj, sınır dışı değer, modül yok, meşgul, sürüm uyuşmuyor.
- **Nabız:** C6 saniyede bir durum olayı yollar (çalışma süresi, PTT, hata bayrakları, besleme). S3 saniyede
  bir "buradayım" isteği yollar.

## 5. Mesajlar (ilk liste)

### Sistem (MODÜL 0)

| MESAJ | Ad | Yön | İçerik |
|---|---|---|---|
| 0x01 | TANIŞMA | S3 → C6 | Protokol sürümü. Yanıt: protokol sürümü, yazılım sürümü, takılı modüller, özellik bayrakları |
| 0x02 | NABIZ | iki yön | Bölüm 4 |
| 0x03 | YENİDEN BAŞLAT | S3 → C6 | Olağan / önyükleyiciye |
| 0x10 | GÜNCELLEME BAŞLA | S3 → C6 | Boyut, SHA-256 |
| 0x11 | GÜNCELLEME VERİ | S3 → C6 | Konum, 1024 bayta kadar veri |
| 0x12 | GÜNCELLEME BİTİR | S3 → C6 | Yanıt: özet doğru / yanlış |
| 0x13 | GÜNCELLEME DURUM | C6 → S3 | Yazılan bayt, hata |
| 0x20 | GÜNLÜK | C6 → S3 | Hata ayıklama satırı (S3 seri porta aktarır) |

### Telsiz (MODÜL 1)

| MESAJ | Ad | İçerik |
|---|---|---|
| 0x10 | FREKANS | RX Hz, TX Hz, bant genişliği |
| 0x11 | TON | CTCSS / DCS gönderme ve alma |
| 0x12 | SUSTURUCU, SES | Düzeyler |
| 0x13 | PTT | Aç / kapat (bölüm 6) |
| 0x20 | DURUM (olay) | Susturucu açık mı, RSSI, PTT, kalan gönderme süresi |
| 0x30 | SES ALINAN (akış) | C6 → S3: telsizin sesi, PCM (bölüm 5.1) |
| 0x31 | SES GİDEN (akış) | S3 → C6: gönderilecek ses, PCM (bölüm 5.1) |

### GPS (MODÜL 2)

| MESAJ | Ad | İçerik |
|---|---|---|
| 0x10 | KONUM (olay) | Enlem, boylam (1e-7 derece), yükseklik, hız, yön, HDOP, uydu sayısı, UTC |
| 0x11 | UYDULAR (olay) | Gökyüzü haritası için dizi: numara, yükseklik, yön, sinyal |

### VNA / ölçüm (MODÜL 3) ve sensörler (MODÜL 4)

Modül ve bağlantı biçimi belli olunca yazılacak. Taslak: TARAMA (başlangıç, bitiş, nokta sayısı) isteği,
yanıtı akış parçalarıyla SWR x1000 ve R, X dizileri.

### 5.1 Ses akışı (karar 2026-12-12: sayısal, işleme EV-Board'da)

- **Biçim (öneri):** 16 kHz, 16 bit, tek kanal. S3'ün ses hattı ve çözücüleri (AFSK, SSTV, DTMF, Mors) zaten
  16 kHz çalışıyor; yeniden örnekleme gerekmez. Hat yetmezse 8 kHz'e inilir (S3'te `audio_dsp.h`'deki 8→16 kHz
  süzgeci var).
- **Çerçeve:** TÜR 4 (akış), 5 ms'lik parça = 80 örnek = 160 bayt. Alanlar: 1 = örnek sayacı (uint32, kayıp
  parçayı anlamak için), 2 = PCM (küçük bayt önce). Bir alan 255 baytı geçmediği için 10 ms'lik parça (320 bayt)
  seçilmedi.
- **Hat yükü:** saniyede 200 parça, başlık + CRC + COBS ile parça başına ~176 bayt: ~35 KB/s. 921600 baud
  (~92 KB/s) hattın yaklaşık %38'i. FM telsiz yarı çift yönlüdür: aynı anda tek yön akar (susturucu açıkken
  alınan, PTT'deyken giden).
- **Onay yok:** kaybolan parça yinelenmez; S3 yerine sessizlik ya da önceki parçayı koyar. S3'te ~60 ms'lik
  titreşim tamponu.
- **C6 tarafı:** alma: SA868 ses çıkışı → C6 ADC (sürekli kip) → süzgeç / seyreltme → 16 kHz. Gönderme: C6'da DAC
  yok; I2S PDM TX (C6'da olup olmadığı doğrulanacak) ya da LEDC PWM + RC süzgeç, ardından modül girişine
  zayıflatıcı (giriş seviyesi yüksekse APRS paketleri bozuluyor: bölüm 12.1).
- **Güvenlik:** giden ses akışı 500 ms kesilirse C6 PTT'yi bırakır (bölüm 6'daki kurallara ek).
- **Açık:** C6'nın ADC'si ve çıkış yolu kart başında ölçülecek (gürültü, seviye, gecikme).

## 6. Güvenlik kuralları

Bunlar projenin değişmez kurallarının C6 tarafındaki karşılığıdır; **C6 kendisi uygular**, S3'e güvenmez.

- S3'ten 2 saniye "buradayım" gelmezse C6 **göndermeyi keser** (ekran donsa bile verici açık kalmaz).
- Giden ses akışı 500 ms kesilirse C6 PTT'yi bırakır.
- Gönderme süre sınırı (TOT) C6'dadır.
- Frekans sınırı (SA868S: 430 – 440 MHz; Türkiye band planı) C6'da da denetlenir; sınır dışı istek reddedilir.
- Güncelleme sırasında telsiz kapalıdır.

## 7. Tanışma ve sürüm uyumu

1. S3 açılışta TANIŞMA yollar.
2. C6 yanıt verirse: protokol sürümü aynıysa modül sayfaları açılır; farklıysa S3 yalnızca sistem
   mesajlarını kullanır ve güncelleme önerir.
3. Yanıt yoksa S3 "yardımcı kart yok" durumunda çalışır: bugünkü bütün özellikler etkilenmez.

## 8. C6'nın S3 üzerinden programlanması

### 8.1 Olağan güncelleme (aynı hattan, ek pin gerekmez)

1. S3, GÜNCELLEME BAŞLA ile boyutu ve SHA-256 özetini bildirir.
2. Yazılım 1024 baytlık parçalarla gider; C6 yedek bölümüne yazar.
3. GÜNCELLEME BİTİR: C6 özeti doğrular, yeniden başlar.
4. **Geri dönüş:** yeni yazılım açılıp S3 ile tanışmayı başaramazsa C6 eski sürüme döner. Yeni sürüm ancak
   başarılı tanışmadan sonra "geçerli" işaretlenir.
5. Kural: güncelleme cihaz ekranından onaylanır (Web OTA ile aynı).

Yaklaşık 1,2 MB yazılım 921600 baud'da kabaca 20 saniye (hesap; ölçülmedi).

### 8.2 Kurtarma (C6 boş ya da açılmıyorken; 2 ek hat ister)

- S3, C6'yı EN ve BOOT uçlarıyla fabrika önyükleyicisine sokar ve seri önyükleyici protokolüyle yazar
  (esptool'un yaptığı iş). Aday kitaplık: Espressif `esp-serial-flasher` (Apache-2.0; eklemeden önce
  lisans uyumu doğrulanacak).
- **Kutu kapalıyken C6'nın USB'sine erişilemeyeceği için bu katman önemlidir.** Olmazsa, geri dönüşün de
  kurtaramadığı bir durumda kutuyu açmak gerekir.
- İlk yükleme de bu yolla yapılabilir; böylece C6'nın USB'si hiç kullanılmaz.

### 8.3 Yazılım nereden gelir

- **Öneri:** C6 yazılımı S3 yazılımının içine gömülür. Tek dosya yüklenir; S3 tanışmada sürümü karşılaştırır,
  uyuşmuyorsa "C6 güncellensin mi?" diye sorar. S3'ün yazılım bölümünde yaklaşık 1 MB ek yer gerekir;
  sığıp sığmadığı denetlenecek.
- Alternatif: web panelinden ayrı C6 dosyası; S3 saklamadan aktarır.

## 9. Geliştirme düzeni

- Protokol tek bir ortak başlık dosyasında durur (`src/link_proto.h`); iki yazılım da onu kullanır.
- Bayt düzeyinde olduğu için host simülatörü C6'yı taklit edebilir; protokol kartsız sınanır.
- C6 yazılımı ayrı bir klasörde, aynı depoda ve aynı lisansla (GPL-3.0-or-later) tutulur.

## 10. Açık kararlar

1. ~~Ses yolu~~ **Karar (2026-12-12, kullanıcı):** ses C6'dan S3'e sayısal gider, işleme EV-Board'da (bölüm 5.1).
2. **C6'ya bağlanacak modüllerin tam listesi.** Şimdilik bilinen: iki telsiz modülü geliyor (VHF ve UHF), GPS. VHF modülün çalışacağı aralık için kural yazılacak (APRS 144.800 MHz; BTK band planı).
3. **Kurtarma için iki ek hat** S3'te ayrılabiliyor mu (doğrudan uç ya da G/Ç genişleticisi)?
4. **NanoVNA:** C6 USB host olamaz. S3'ün USB'sine bağlanırsa GPIO19/20 ile çakışır; NanoVNA'nın UART
   uçlarından C6'ya bağlamak seçenek. Model belli olunca.
5. **C6 yazılımını S3'e gömme:** bölüm boyutu yetiyor mu?
6. Kablosuz taşıma (ESP-NOW) şimdilik kapsam dışı; kutu içinde kablolu.

## 11. Aşamalar

1. Ortak başlık dosyası, çerçeve kodlayıcı / çözücü ve simülatörde sahte C6; birim testleri.
2. C6'da tanışma, nabız, günlük. S3'te "yardımcı kart" durum satırı.
3. Olağan güncelleme (8.1) ve geri dönüş.
4. GPS'in C6'ya taşınması (ilk gerçek modül).
5. Telsiz modülü ve güvenlik kuralları.
6. Kurtarma katmanı (8.2), donanım elveriyorsa.
7. Ölçüm modülleri.

## 12. Telsiz arayüzü ve APRS RF için kaynak notları

Bu bölüm C6'nın telsiz aşamasına (bölüm 11, adım 5) başlarken okunacak notlardır. İncelenen üç kaynak:

### 12.1 Esp32AprsAIO (TA1AYH / TA2PLT) — github.com/TA1AYH/Esp32AprsAIO

- Tracker, aktarıcı, iGate tek kartta. HS5TQA'nın ESP32IGate projesi ve `LibAPRS_ESP32` modem kitaplığı
  üzerine kurulu. Depo **GPL-3.0** (LICENSE dosyası GPL v3 metni; kaynak dosyalarda "or later" ibaresi
  görmedim). Lisansımızla (GPL-3.0-or-later) birlikte kullanılabilir görünüyor; kod alınırsa kaynak ve yazar
  dosya başına yazılır ve o dosyalar GPL-3.0 olarak işaretlenir. Almadan önce dosya başlıkları yeniden okunacak.
- **Modem doğrudan taşınamaz:** gönderme klasik ESP32'nin iç DAC'ını (I2S üzerinden, GPIO26), alma iç ADC'nin
  I2S kipini (GPIO36) kullanıyor; örnekleme 38400 Hz. **C6'da ve S3'te iç DAC yok.** Taşınabilir olan
  mantık: 512 girişli sinüs tablosuyla ton üretimi (1200 / 2200 Hz faz artışları), HDLC bit doldurma, NRZI,
  AX.25 çerçeve ve CRC, ayarlanabilir ön ek (preamble) ve kuyruk (tail). Çıkış bizde direnç merdiveni,
  PWM + süzgeç ya da ses kodeği olacak.
- **Bu kartta SA818 yok.** TA1AYH'nin v1.0 kodunda `SA818` seçeneği kapalı (`main.h` içinde yorum satırı) ve parça
  listesinde modül bulunmuyor: kart harici bir telsize 6 uçlu bağlantıyla (ses giriş / çıkış, PTT) bağlanıyor,
  ikinci seri port GPS'e verilmiş. SA818 kodu, temel alınan ESP32IGate'in `ESP32DR_SA818` kartından kalma;
  seçenek açılınca derlenir.
- **Bilinen risk: modülle APRS gönderme.** TA1AYH forumda (telsizciler.org, Şubat 2023) SA818-V'yi denediğini,
  alıcı olarak iyi çalıştığını, APRS vericisi olarak beklediği sonucu alamadığını yazıyor. Aynı konuda
  `#define SA818` satırı açılınca modülün web sayfasındaki Radio sekmesinden ayarlanabildiğini gösteriyor:
  TX / RX 144.8000, TX ve RX için küçük frekans düzeltmeleri (ekran görüntüsünde -200 ve -100), CTCSS kapalı,
  25 kHz, güç LOW, ses 7, susturucu 0. Bir sonraki iletide SQL bağlantısı için şemada düzeltme yaptığını söylüyor.
  Aynı konuda başka bir amatör (Haziran 2023) SA818'i alma ve göndermede sorunsuz kullandığını, **modüle giren ses
  seviyesi yüksekse paketlerin bozulduğunu** yazıyor; TA1AYH bunu deneyeceğini söylemiş, sonucu yazılmamış.
  Yani ilk bakılacak şey mikrofon girişindeki seviye: ayarlı dirençle düşükten başlanır.
  **Kural:** gönderme işine başlamadan önce her iki modülle (VHF ve UHF) birer deneme paketi gönderilip bağımsız
  bir alıcıda çözülüp çözülmediğine bakılır; olmazsa harici telsiz yoluna (12.3) geçilir. Olası nedenler
  (tahmin; doğrulanmadı): modülün ses süzgeçleri ve ön vurgusu, PTT sonrası oturma süresi (kısa ön ek),
  mikrofon girişinde kırpılma, frekans kayması.
- **SA818 / SA868 denetimi** (o kalan koddan; UART 9600 baud): `AT+DMOCONNECT`, `AT+DMOSETGROUP=bw,tx,rx,ctcss,sql,ctcss`,
  `AT+DMOSETVOX=0`, `AT+DMOSETMIC`, `AT+SETTAIL=0`, `AT+SETFILTER=1,1,1` (veri için vurgulama ve süzgeçler
  kapalı), `AT+DMOAUTOPOWCONTR`. PTT ayrı bir uç. Komutlar modülün kendi belgesinden doğrulanacak.
- **Aktarıcı kuralları:** WIDEn-N azaltma, TRACEn-N'de kendi çağrı işaretini yola ekleme, yolunda kendi
  çağrı işareti zaten kullanılmışsa yinelememe, `qA` ve `TCP` öğelerinde durma, NOCALL / MYCALL kaynaklı
  paketleri atma.
- **iGate kuralları:** yolunda `RFONLY` ya da `TCPIP` olan paket internete geçirilmez (`NOGATE` de eklenecek);
  başlık TNC2 biçiminde kurulur.
- **Fikirler:** internet yokken kendiliğinden aktarıcıya dönme; seçilen bir arkadaşın işareti duyulunca
  sesli uyarı (bizde hoparlör var, APRS tarafına hemen eklenebilir).
- Projenin ölçütü: WA8LMF TNC sınama kaydının 1. parçasında 800'den çok paket. Kendi AFSK çözücümüzü
  (`57_aprs_rf.ino`) aynı kayıtla ölçebiliriz; kaydın kullanım koşullarına önce bakılacak.

### 12.1b ESP32s3APRS (F4JMZ, Marc Capdeville) — github.com/mcapdeville/esp32s3aprs

- APRS işaret / tracker / kayıt cihazı, **USB KISS TNC**, USB ses FM alıcı-verici, MicroPython kabuğu.
  **ESP32-S3 üzerinde** (bizimkiyle aynı çip; iç DAC yok), ESP-IDF ile C dilinde. Ekran SSD1680 (e-kâğıt), GPS.
- Yazılım **GPL v3 (or later)**: bizim lisansımızla aynı. Donanım CERN-OHL-S v2; OSHWA sertifikalı (FR000031,
  Nisan 2026). Sürüm 0.0.1.
- **Neden önemli:** S3'te AFSK modemin (alma ve gönderme) nasıl yapıldığının çalışan örneği; Esp32AprsAIO'daki
  modem klasik ESP32'ye bağlıyken bu doğrudan bizim çipte. Telsiz aşamasına başlarken **ilk okunacak kaynak.**
- **Depo okundu (2026-12-12; çalıştırılmadı).** Her kaynak dosyada `SPDX-License-Identifier: GPL-3.0-or-later`
  ve yazar başlığı var; kod alınırsa bu başlıklar korunur. Tek sürüm notu: "25/04/2025 Initial release".
- **Telsiz modülü SA868** (bizimkiyle aynı aile); sürücüsü ayrı bir bileşen (`SA8x8/`: uart, receiver,
  transmiter, gpio).
- **Gönderme (DAC'sız):** I2S **PDM TX** kipi, tek uçtan ("DAC" yuvası; saat ucu yok). Çıkış bir RC süzgeçle
  modülün mikrofon girişine gider. Göndermiyorken uç yüksek empedansa alınıyor. **Bizim için anahtar teknik:**
  direnç merdiveni ya da PWM yerine tek uç + RC yeter. (C6'da da I2S PDM TX olduğunu sanıyorum; çipin
  belgesinden doğrulanacak.)
- **Alma:** `adc_continuous` (DMA ile sürekli ADC), kesme içinden kuyruğa. Örnekleme **52800 Hz**
  (1200 baud'un 44 katı), çerçeve 24 örnek.
- **Modem:** `afsk_demod.c` / `afsk_mod.c` / `modem_afsk1200.c`, FIR süzgeç, NRZI, HDLC kodlayıcı ve çözücü
  ayrı dosyalarda; AX.25 bağlantı ve fiziksel katmanı (`ax25_lm.c`, `ax25_phy_simplex.c`), KISS (`kiss.c`).
- **Zamanlama varsayılanları** (`ax25_phy_simplex.c`): **TXDELAY 900 ms** (verici açılışı), dilim 100 ms,
  p-persistence 0,63, 10 dakikalık gönderme sınırı, 10 saniyelik "hattı tutmama" sınırı. Modülün vericisi geç
  oturduğu için ön ek uzun tutulmuş; TA1AYH'nin gönderme sorununun bir nedeni kısa ön ek olabilir (tahmin).
- **Modül komutları** (`SA8x8/uart.c`, 9600 baud): `AT+DMOCONNECT`, `AT+DMOSETGROUP`, `AT+DMOSETVOLUME`,
  `AT+SETFILTER`, `AT+SETTAIL`, `AT+VERSION:`, `AT+RSSI?:`. Ayrıca SQ (susturucu girişi), HL (güç), PD (uyku),
  PTT uçları.
- **Kartın uçları** (Kconfig varsayılanları; yalnızca örnek, bizim kartta farklı olacak): telsiz UART TX 42 /
  RX 41, ADC 8, PDM çıkış 40, SQ 3, HL 48, PD 45, PTT 37; GPS TX 47 / RX 21.
- **USB:** iki CDC-ACM port (KISS TNC ve MicroPython konsolu) ve UAC2 ses (telsiz sesini bilgisayara verip
  almak). Kutudan tek USB çıkacağı için bize uyan bir fikir; S3'ün USB'si bizde GPIO19/20 ile çakışıyor (bölüm 2).
- **Taşıma notu:** ESP-IDF 5 sürücüleri (`driver/i2s_pdm.h`, `esp_adc/adc_continuous.h`) kullanıyor; Arduino
  çekirdeğimiz bunları içeriyor olmalı, derleyerek doğrulanacak. Modem dosyaları donanımdan bağımsız görünüyor.

### 12.2 BravoDIGI (Arduino Nano aktarıcı; yalnızca derlenmiş yazılım ve Windows ayar programı)

- Kaynak ve lisans yok; kod alınmaz. `APBK20` kimliğiyle bölgedeki bazı aktarıcılarda çalışıyor.
- Ayar listesi örnek alınabilir: SSID 0–15 için ayrı süzgeç, paket türü süzgeci (nesne, telemetri),
  önek / sonek süzgeci, dört ayrı işaret (her biri kendi aralığı ve yoluyla), ön ek süresi.
- Aynı kart **KISS TNC** olarak da çalışıyor. KISS desteği (seri hattan harici bir TNC) bizde ayrı bir modül
  olabilir: SA868 gelmeden radyodan APRS alıp göndermenin en kısa yolu.

### 12.3 Harici telsiz arayüzü (klasik Arduino APRS şeması)

Elde bir el / araç telsizi varsa modül yerine ya da yanında kullanılır; 144.800 MHz APRS için gerekli
(SA868S 430–440 MHz ile sınırlı).

- **Alış:** telsiz hoparlörü → 100 nF → besleme ortasına oturtan iki eşit dirençli bölücü → analog giriş.
- **Gönderme:** dört sayısal çıkış + ağırlıklı dirençler (yaklaşık 1K, 2K2, 3K9, 8K2) = 4 bitlik çevirici →
  100 nF süzgeç → seviye ayarlı direnç → 10 µF → mikrofon girişi.
- **PTT:** çıkış → 1K → NPN transistör → telsizin PTT hattı.
- **ESP'ye uyarlama:** besleme 3,3 V (bölücü 3,3 V'a bağlanır, giriş 1,65 V çevresinde); telsizin ses
  düzeyi girişi taşırmamalı (gerekirse seri direnç); PTT için bölüm 6'daki kurallar aynen geçerli.
- Değerler bir ekran görüntüsünden okundu; kurmadan önce özgün şemayla karşılaştırılacak.
