# EVBoard AirRadar

[ESP32-S3-LCD-EV-Board](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-lcd-ev-board/index.html) için çok modlu bir amatör telsiz ve havacılık ekranı: canlı uçak radarı, APRS haritası, BrandMeister DMR izleme, amatör uydu geçişleri, Meshtastic (MESH) ağı ve HAM RADIO araçları (istasyon saati, işaret vericiler, bant planı, röleler, yayılım). Tek bir Arduino dosyası; bilgisayar ya da ek sunucu gerektirmez.

<p align="center">
  <a href="https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-lcd-ev-board/index.html"><img src="docs/img/board.png" width="220" alt="ESP32-S3-LCD-EV-Board"></a><br>
  <sub><a href="https://www.e-komponent.com/esp32-s3-lcd-ev-board">Türkiye'de satış: e-komponent</a></sub>
</p>

[English](README.en.md) · [Kullanım kılavuzu](docs/KULLANIM.md) · [Sürüm geçmişi](CHANGELOG.md)

## Ekran görüntüleri

<table>
  <tr>
    <td align="center"><img src="docs/img/radar.png" width="250" alt="Radar"><br>Radar</td>
    <td align="center"><img src="docs/img/aircraft-detail.png" width="250" alt="Uçak ayrıntısı"><br>Uçak ayrıntısı</td>
    <td align="center"><img src="docs/img/aircraft-list.png" width="250" alt="Uçak listesi"><br>Uçak listesi</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/aprs-station-list.png" width="250" alt="APRS istasyon listesi"><br>APRS istasyon listesi</td>
    <td align="center"><img src="docs/img/aprs-weather-station.png" width="250" alt="Hava istasyonu"><br>Hava istasyonu</td>
    <td align="center"><img src="docs/img/aprs-messages.png" width="250" alt="APRS mesajları"><br>APRS mesajları</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/dmr-monitor.png" width="250" alt="DMR izleme"><br>DMR izleme</td>
    <td align="center"><img src="docs/img/aprs-beacon.png" width="250" alt="Konum bildirme ayarları"><br>Konum bildirme ayarları</td>
    <td align="center"><img src="docs/img/manual/home.png" width="250" alt="Açılış ekranı"><br>Açılış ekranı (HOME)</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/radar-settings.png" width="250" alt="Radar ayarları"><br>Radar ayarları</td>
    <td align="center"><img src="docs/img/aprs-settings.png" width="250" alt="APRS ayarları"><br>APRS ayarları</td>
    <td align="center"><img src="docs/img/wifi-keyboard.png" width="250" alt="Ekran klavyesi"><br>Ekran klavyesi</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/sat-passes.png" width="250" alt="Uydu geçişleri"><br>Uydu geçişleri</td>
    <td align="center"><img src="docs/img/sat-satellite.png" width="250" alt="Uydu sayfası"><br>Uydu sayfası</td>
    <td align="center"><img src="docs/img/sat-pass.png" width="250" alt="Geçiş sayfası"><br>Geçiş sayfası</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/ham-clock.png" width="250" alt="İstasyon saati"><br>İstasyon saati</td>
    <td align="center"><img src="docs/img/ham-beacons.png" width="250" alt="İşaret istasyonları"><br>İşaret istasyonları</td>
    <td align="center"><img src="docs/img/ham-band-plan.png" width="250" alt="Bant planı"><br>Bant planı</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/ham-repeaters.png" width="250" alt="Röle listesi"><br>Röle listesi</td>
    <td align="center"><img src="docs/img/ham-repeater-detail.png" width="250" alt="Röle ayrıntısı"><br>Röle ayrıntısı</td>
    <td align="center"><img src="docs/img/ham-repeater-map.png" width="250" alt="Röle haritası"><br>Röle haritası</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/manual/ham-menu.png" width="250" alt="HAM RADIO menüsü"><br>HAM RADIO</td>
    <td align="center"><img src="docs/img/manual/pota-list.png" width="250" alt="POTA spotları"><br>POTA spotları</td>
    <td align="center"><img src="docs/img/manual/log-list.png" width="250" alt="Görüşme defteri"><br>Görüşme defteri</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/manual/ham-openings.png" width="250" alt="VHF/UHF açılışları"><br>VHF/UHF açılışları</td>
    <td align="center"><img src="docs/img/manual/radar-metar-list.png" width="250" alt="Çevredeki meydanlar"><br>Çevredeki meydanlar</td>
    <td align="center"><img src="docs/img/manual/ham-cw-decoder.png" width="250" alt="Mors çözücü"><br>Mors çözücü</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/manual/ham-dtmf.png" width="250" alt="DTMF"><br>DTMF</td>
    <td align="center"><img src="docs/img/manual/gps-fix.png" width="250" alt="GPS"><br>GPS</td>
    <td align="center"><img src="docs/img/manual/aprs-map.png" width="250" alt="APRS haritası (kartta)"><br>APRS haritası (kartta çekildi)</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/manual/dxc-list.png" width="250" alt="DX CLUSTER"><br>DX CLUSTER</td>
    <td align="center"><img src="docs/img/manual/rpt-path.png" width="250" alt="Röleye görüş hattı"><br>Röleye görüş hattı</td>
    <td align="center"><img src="docs/img/manual/ham-aurora.png" width="250" alt="Aurora"><br>Aurora</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/manual/ham-sstv.png" width="250" alt="SSTV alıcı"><br>SSTV alıcı</td>
    <td align="center"><img src="docs/img/manual/ham-sstv-gallery.png" width="250" alt="SSTV galeri"><br>SSTV galeri</td>
    <td align="center"><img src="docs/img/manual/ham-sstv-send.png" width="250" alt="SSTV gönderme"><br>SSTV gönderme</td>
  </tr>
</table>

APRS haritası dışındaki görüntüler bilgisayardaki simülasyondan alındı: cihazdaki çizim kodunun aynısı, örnek verilerle çalıştırıldı. Görünen çağrı işaretleri, mesajlar ve uydu geçiş saatleri deneme verisidir. APRS haritası kartın ekranından çekildi (simülasyon gerçek harita karolarını indirmez).

## Ne yapar

**Uçak radarı**
- Seçtiğiniz konumun çevresindeki uçakları dönen tarama çizgili bir radar ekranında gösterir.
- Veriyi iki gönüllü ADS-B ağından (adsb.fi ve adsb.lol) alıp birleştirir.
- Uçağa dokununca ayrıntı sayfası açılır: tip, tescil, irtifa, hız, rota, squawk, rüzgâr ve güzergâh.
- 7500 / 7600 / 7700 yayınlayan uçak için sesli ve LED'li acil durum uyarısı.
- Meydan hava raporu: çevredeki (400 km) meydanların listesi, METAR / TAF çözümü ve uçuş kategorisi (NOAA Aviation Weather Center).
- İzler, güncellemeler arasında akıcı hareket ve veriden düşen uçağı 90 saniye tahmini konumla sürdürme.
- Uzaklığa göre sıralı uçak listesi.

**APRS**
- OpenStreetMap haritası üzerinde çevredeki APRS istasyonları (APRS-IS üzerinden, canlı).
- İstasyon ayrıntısı: son duyulma, uzaklık, hız, yorum; hava istasyonlarında sıcaklık, rüzgâr, nem, basınç.
- Uzaklığa ya da son duyulma zamanına göre sıralı istasyon listesi.
- İsteğe bağlı konum bildirme (beacon) ve durum yazısı. Varsayılan olarak kapalıdır.
- Mesajlaşma: gönderme, alma, alındı onayları ve yeniden deneme; hızlı alıcılar ve hızlı metinler; mesajlar cihazda saklanır.
- Hava istasyonları için sıcaklık, basınç ve rüzgâr grafiği (cihazın dinlediği süre boyunca, en çok 24 saat).
- Acil durum alarmı: Mic-E "Emergency" durumlu bir paket gelince ekran açılır, LED kırmızı yanıp söner, hoparlörden uyarı çalar.

**DMR izleme**
- BrandMeister ağında, seçtiğiniz konuşma gruplarında o an kimin konuştuğunu ve son konuşanları gösterir.
- Görüşmeleri sesli olarak dinleyebilirsiniz (LISTEN; DMR numarası ve hotspot şifresi gerekir, ses cihazda çözülür).

**Uydular**
- Sekiz amatör uydunun (ISS, SO-50, AO-91, PO-101, AO-123, CAS-3H, RS-44, FO-29) konumunuzdan görülen 48 saatlik geçişleri, zamana göre tek listede.
- Uydu sayfası: dinleme ve gönderme frekansı, ton, uydunun şu anki yönü ve sıradaki geçişleri.
- Geçiş sayfası: gökyüzündeki yol, doğuş / en yüksek nokta / batış saatleri ve yönleri, Doppler'e göre ayarlanacak frekanslar.
- Geçişten önce hoparlörden sesli uyarı (isteğe bağlı).
- Doppler tablosu: geçiş boyunca 5 kHz adımlarla hangi saatte hangi frekansın ayarlanacağı.
- Yörünge hesabı (SGP4) cihazda yapılır; yörünge verisi 12 saatte bir yenilenir ve cihazda saklanır.

**MESH (Meshtastic)**
- Meshtastic ağını MQTT sunucusu üzerinden izler: kanal mesajları, düğümler (liste ve harita), konum, pil ve sinyal bilgisi. Aynı yoldan mesaj gönderir. Ek donanım gerektirmez.
- Varsayılan sunucu TA Mesh topluluk sunucusudur; kullanıcı adı ve şifre ağın üyelik sayfasından alınır.
- İsteğe bağlı konum paylaşımı (yaklaşık ya da tam), paket günlüğü; mesajlar ve düğümler cihazda saklanır.
- Özel mesajlarda teslim durumu (DELIVERED / NO ACK).
- STAY CONNECTED ayarıyla APRS ve MESH başka modlarda da bağlı kalır; yeni mesajlar ekranda, LED ile ve seçilen tonla bildirilir.

**HAM RADIO**
- İstasyon saati: UTC ve yerel saat, locator, gün doğumu ve batımı, gece-gündüz dünya haritası.
- NCDXF/IARU işaret istasyonları: o an hangisinin hangi bantta yayında olduğu, uzaklık ve yön.
- Bant planı: 2200 m – 10 m ve 6 m için IARU Bölge 1 planı (QRP, FT8, acil durum merkezleri); Türkiye VHF ve UHF planı bölümler, röle ve simplex kanalları, çağrı frekanslarıyla.
- Türkiye röleleri: konuma en yakından başlayan liste, bant ve mod süzgeçleri, il haritası, frekans / kayma / ton ayrıntısı, röleye görüş hattı (arazi profili, Fresnel bölgesi). Liste bu depodaki `Code/repeaters.csv` dosyasından indirilir; kendi rölenizi cihazda elle de ekleyebilirsiniz.
- Yayılım göstergeleri: güneş akısı, Kp, güneş rüzgârı (NOAA SWPC); VHF/UHF açılışları ve sesli uyarı (APRS-Agent, TA3HX); aurora ovali, VHF aurora ve görülebilir aurora uyarısı (dakikalık Kp).
- Araçlar: lokatora mesafe ve yön, anten ve RF hesaplayıcı, fonetik alfabe, Q kodları, RST, önekten ülke bulma; Mors çalıştırıcı, kodlayıcı (hoparlör) ve çözücü (kart üzerindeki mikrofon); DTMF tuş takımı ve çözücü; SSTV alıcı ve verici (Martin, Scottie, Robot, PD; mikrofondan alır, hoparlör ya da kablodan VOX ile gönderir), resim galerisi; web panelinden resim yükleme ve gönderim isteği.
- DX CLUSTER: telnet DX kümesinden canlı spotlar, isteğe bağlı RBN skimmer spotları; bant ve mod süzgeci, ülke, bant planı bölümü, tek dokunuşla deftere yazma.
- POTA spotları: şu anda parklardan yayında olanlar; süzgeç, uzaklık ve tek dokunuşla deftere yazma.
- Görüşme defteri (LOGBOOK): en çok 500 QSO; web panelinden ADIF dosyası olarak indirilir.
- Acil durum frekansları (EMERGENCY): Sağlık Bakanlığı tablosundaki afet ve sağlık haberleşme frekansları (yalnızca dinleme için başvuru).

**Genel**
- Açılışta kutu düzeninde HOME ekranı: beş mod, HAM RADIO, istasyon saati, GPS ve ortak ayarlar.
- Kurulum tamamen dokunmatik ekrandan: WiFi ağı ve şifresi, konum, çağrı işareti, birimler, ekran yönü.
- WiFi: üç ağ şifreleriyle saklanır, menzildekine kendiliğinden bağlanılır; ağa göre konum ve veri tasarrufu seçenekleri.
- Web paneli: uzun metinleri telefondan ya da bilgisayardan yazmak, ayarları yedeklemek ve defteri indirmek için; ekrandaki PIN ile girilir, şifreleri göstermez.
- Ekranın kendiliğinden kapanması, kart üzerindeki RGB LED ile durum ve mesaj bildirimi.
- Ses ayarları: ses düzeyi, APRS ve MESH için ayrı mesaj tonu, uydu ve acil durum alarmı, dokunma sesi, sessiz saatler.
- GPS: karta bağlanan bir GPS modülünden konum, lokatör ve saat (J5 bağlantısı, IO19). Konum ayarı GPS'i kendiliğinden izleyebilir, WiFi yokken saat GPS'ten kurulur, gökyüzü haritası (uydular ve sinyal güçleri), deftere görüşme anındaki konum.
- Ayarlar cihazın belleğinde saklanır; HOME > SETTINGS > FACTORY RESET hepsini siler.

## Donanım

| Parça | Durum |
|---|---|
| ESP32-S3-LCD-EV-Board, ana kart v1.4 ya da v1.5 | Gerekli |
| SUB2 ekran kartı (480×480, dokunmatik) | Bütün özellikler |
| SUB3 ekran kartı (800×480) | Yalnızca radar ekranı; dokunmatik özellikler yok, kartta denenmedi |
| Hoparlör (kartın hoparlör çıkışına) | İsteğe bağlı; DMR sesi, uyarı ve mesaj sesleri, Mors ve DTMF için |
| GPS modülü (NEO-6M / NEO-7M / NEO-M8N) | İsteğe bağlı; J5 bağlantısı, modülün TX ucu IO19'a |

Kart sürümü ve ekran türü açılışta kendiliğinden algılanır.

## Kurulum

### 1. Arduino IDE

- **ESP32 kart paketi** (Espressif). 3.x ve 4.0.0 sürümleriyle derlendi.
- **Kütüphaneler** (Library Manager'dan):
  - LovyanGFX (lovyan03)
  - ArduinoJson (Benoit Blanchon)

### 2. Dosya düzeni

Arduino, dosyanın kendi adını taşıyan bir klasörde durmasını ister:

```
EVBoard_AirRadar/
├── EVBoard_AirRadar.ino
└── src/
    └── ambe/          (DMR voice decoder, GPL-2.0)
```

`src/ambe` klasörü DMR ses çözücüsüdür; sketch ile birlikte kopyalayın. Arduino IDE onu kendiliğinden derler.

### 3. Tools menüsü

| Ayar | Değer |
|---|---|
| Board | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Mode | QIO 80MHz |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| USB CDC On Boot | Disabled |

Board olarak "ESP32 Dev Module" seçilirse derleme `Bus_RGB` hatasıyla durur; S3 olanı seçin. Harita karoları FATFS bölümünde saklandığı için bölüm şeması önemlidir.

### 4. Yükleme

Kartı UART portundan bağlayıp yükleyin. İlk açılışta ekranda WiFi ağ listesi çıkar; ağınızı seçip şifreyi ekran klavyesinden girin.

## Kullanım

| İşlem | Nasıl |
|---|---|
| Mod seçme | Açılıştaki HOME ekranından |
| Mod değiştirme | MENU > HOME, sonra öbür mod |
| Ortak ayarlar (WiFi, konum, çağrı işareti, birimler, ekran yönü) | HOME > SETTINGS |
| Modun kendi ayarları | MENU > ... SETTINGS |
| Modun ana ekranına dönme | BOOT tuşuna kısa basış |
| Dokunmatik testi | BOOT tuşunu 1,5 saniye basılı tutma |

**Radar:** uçağa dokunmak ayrıntıyı, boş yere dokunmak listeyi açar. Menzil, etiket süresi, izler ve hareket ayarları MENU > RADAR SETTINGS'tedir; meydan hava raporu MENU > AIRPORT WEATHER'dadır.

**APRS:** HOME > SETTINGS > CALLSIGN ile çağrı işaretinizi girin; cihaz APRS-IS'e bağlanır. İstasyonlar yayın yaptıkça belirir, yani harita başta boştur. `-` ve `+` yakınlığı değiştirir. Sağ alttaki LIST istasyon listesini, zarf simgesi mesajları açar. Konum bildirme MENU > APRS SETTINGS > BEACON altındadır.

**DMR:** GROUPS ile izlenecek grupları seçin: 286 ile başlayanlar (Türkiye) ve beş grup numarası. Sesli dinlemek için GROUPS > ACCOUNT'a DMR numaranızı ve BrandMeister hotspot şifrenizi girip LISTEN'e basın.

**Uydular:** listede bir satıra dokunmak o uydunun sayfasını, oradaki bir geçişe dokunmak geçiş sayfasını açar. Sarı yazılan geçişler yüksek (40° üstü) geçişlerdir. Geçiş sayfasındaki ALARM o geçiş için sesli uyarı kurar. İzlenecek uydular, gösterilecek en alçak geçiş ve uyarı süresi MENU > SATELLITE SETTINGS'tedir.

## Veri kaynakları

Bu proje aşağıdaki servislerin verisini kullanır. Her birinin kendi kullanım koşulları vardır; cihazı kullanırken onlara uymak sizin sorumluluğunuzdadır.

| Kaynak | Ne için | Not |
|---|---|---|
| [adsb.fi](https://adsb.fi) | Uçak konumları | Kişisel, ticari olmayan kullanım; kaynak belirtmek zorunlu |
| [adsb.lol](https://adsb.lol) | Uçak konumları | |
| [adsbdb.com](https://www.adsbdb.com) | Güzergâh ve uçak tipi | Gönüllülerin derlediği veritabanı; her zaman doğru değildir |
| [OpenStreetMap](https://www.openstreetmap.org/copyright) | Harita karoları | © OpenStreetMap katkıcıları. Karolar bir kez indirilip cihazda saklanır |
| APRS-IS | APRS istasyonları ve mesajlar | Lisanslı amatörler içindir |
| BrandMeister | DMR etkinliği ve ses (Open Terminal) | Belgelenmemiş bir arayüz; değişirse bu mod çalışmaz |
| [CelesTrak](https://celestrak.org) | Uydu yörünge verisi | Aynı veri sık sık istenmemeli; cihaz 12 saatte bir ister, hata alırsa 6 saat bekler |
| [TA3UFS bant planı](https://github.com/firatsoygul/TurkiyeAmatorRadyoBandiPlani) | Türkiye VHF/UHF bant planı | v2024.02.28, GPLv3; yalnızca frekans bilgisi koda yazıldı. Bağlayıcı olan yürürlükteki mevzuattır |
| [IARU Bölge 1](https://www.iaru-r1.org) | HF (2020) ve 50 MHz (VHF Handbook v10.03) bant planı | Yalnızca frekans bilgisi koda yazıldı. Tavsiyedir; BTK tahsisleri bağlayıcıdır |
| [Open-Meteo](https://open-meteo.com) | Röleye görüş hattı için arazi yüksekliği (Copernicus DEM GLO-90) | Ticari olmayan kullanım ücretsiz, CC BY 4.0; profil başına tek istek |
| [DXMAPS DX cluster](https://dxmaps.com/dxcluster.html) | DX CLUSTER spotları, RBN skimmer spotları | Telnet, kayıtsız okuma; cihaz spot göndermez. Başka bir küme seçilebilir |
| [Natural Earth](https://www.naturalearthdata.com) | Dünya haritasının kara sınırları, Türkiye il sınırları | Kamu malı |
| [NOAA SWPC](https://www.swpc.noaa.gov) | Güneş akısı, Kp, güneş rüzgârı | Kamuya açık veri; dosya biçimi Mart 2026'da değişti, cihaz iki biçimi de okur |
| Röle listesi (`Code/repeaters.csv`) | Türkiye röleleri | Telsizcilik.com, TA73, Amatör Telsizcilik, AKRAD ve TRAC sayfalarından derlendi; gönüllülerin tuttuğu bilgidir, sahada doğrulanmadı |
| [AMSAT](https://www.amsat.org/fm-satellite-frequency-summary/) | Uydu frekansları | Koda elle yazıldı (Kasım 2026); frekanslar ve çalışma düzenleri değişebilir |
| [POTA](https://pota.app) | Parklardan yayındaki istasyonlar | 3 dakikada bir (veri tasarrufunda 10 dakikada bir), yalnızca sayfa açıkken |
| [APRS-Agent](https://aprsagent.com) (TA3HX) | VHF/UHF yayılım açılışları | TA3HX'in izniyle; 30 dakikada bir |
| [NOAA Aviation Weather Center](https://aviationweather.gov) | METAR / TAF | Kamuya açık veri; sayfa açıkken 10 dakikada bir. Uçuş planlaması için değildir |
| Sağlık Bakanlığı frekans tablosu | Acil durum frekansları sayfası | Tablodaki değerler olduğu gibi yazıldı; yalnızca dinleme için başvuru |

## Güvenlik ve gizlilik

- **Yalnızca kendi çağrı işaretinizi kullanın.** APRS-IS giriş kodu çağrı işaretinden hesaplanır; cihaz yazılan her çağrı işaretiyle gönderim yapabilir. Sorumluluk çağrı işaretinin sahibindedir.
- **Konum bildirme herkese açıktır ve arşivlenir.** Varsayılan olarak kapalıdır; açıldığında konum 1–2 km belirsizlikle gönderilir.
- **Şifreler cihazda şifrelenmeden saklanır** (WiFi şifresi ve girildiyse BrandMeister hotspot şifresi).
- **Şifreli bağlantılarda sunucu sertifikası doğrulanmaz.**
- **SSTV gönderirken yayın sizin sorumluluğunuzdadır.** Kart sesi çalar, telsiz VOX ile ya da sizin PTT'nizle yayına girer. Kimlik için ID ON açık kalsın. Web panelinden bırakılan gönderim isteği kendiliğinden başlamaz; cihazda START ile onaylanır.

## Bilinen sınırlar

- **Kapsama gönüllü alıcılara bağlıdır.** Ticari servislerde görünen bir uçak ya da istasyon burada görünmeyebilir.
- **Güzergâh bilgisi yanlış olabilir.** Uçağın konumu ve yönüyle bağdaşmayan kayıtlar gösterilmez, ama akla yatkın görünen yanlış bir kayıt yine çıkabilir.
- **DMR sesi yazılımla çözülür.** LISTEN, BrandMeister'dan gelen AMBE+2 sesini cihazda açık kaynaklı bir çözücüyle (OpenDMR / mbelib-neo) çalar; ses telsize göre biraz daha metaliktir. Cihaz DMR'da yalnızca dinler; konuşmak için ek donanım gerekir (Yapılması planlananlar).
- **APRS istasyon listesi ve kurulan uydu uyarıları cihaz kapanınca silinir.** APRS mesajları (son 35), MESH mesajları (son 40), görüşme defteri ve hava istasyonu grafikleri (son 24 saat) saklanır.
- **Cihaz bir uydunun o an açık olup olmadığını bilmez;** yalnızca gökyüzündeki yerini hesaplar. Bazı uydular programla ya da yalnızca güneş ışığında çalışır.
- **Uydu listesi sabittir** (sekiz uydu); frekanslar koda yazılıdır.
- **Mesaj metni** en çok 64 karakter ve yalnızca ASCII'dir.
- **DMR modu sürekli veri çeker** (yaklaşık saatte 25 MB).
- **SSTV gönderirken kart PTT'ye basamaz:** telsizin VOX'u ya da elle PTT gerekir. CABLE çıkışı çok düşük düzeydedir; telsize göre araya zayıflatıcı gerekebilir.
- **Harita belleği, görüşme defteri, mesajlar, hava geçmişi ve SSTV resimleri aynı bölümdedir.** CLEAR MAP CACHE 5.18.1'den beri yalnızca harita karolarını siler; bölüm açılamazsa hiçbir şey silinmez (5.19.1). Bölümü yalnızca FACTORY RESET biçimlendirir. Önemli kayıtları web panelinden yedekleyin.

## Nasıl sınandı

Kod, kartın donanımını ve ağ servislerini taklit eden bir bilgisayar simülasyonunda senaryolarla sınandı ve ESP32-S3 derleyicisiyle derlendi. APRS paket çözücü, açık kaynaklı `aprslib` kütüphanesiyle karşılaştırıldı. Uydu yörünge hesabı `sgp4` ve `skyfield` kütüphaneleriyle karşılaştırıldı. Tüm özellikler ESP32S3 EV Board v1.5 kartta kullanılarak doğrulandı; yalnızca 5.19'daki SSTV gönderme ve web galerisi şimdilik simülasyonda sınandı (gönderilen ses kendi alıcımızla her modda geri çözüldü).

## Yapılması planlananlar

Yazılım tarafı önce bitirilecek, ek donanım en sona bırakıldı. Sıra değişebilir; burada yazanlar söz değil, niyettir.

**Yazılım**
- Röle listesinin tamamlanması (TRAC tablosunun kalan kayıtları) ve işaretli kayıtların elden geçirilmesi.
- Uydu geçiş hesabının hızlandırılması.
- **DMR iyileştirmeleri** (BrandMeister Last Heard akışı üzerine; fikirler bm_monitor, VoxDMR, BrandMeister Dashboard ve DMRHub'dan, kod alınmadan):
  - Takip edilen istasyonlar: listedeki çağrı işareti ya da DMR ID herhangi bir grupta konuşunca sesli uyarı; dokununca o grubu dinleme.
  - Size özel çağrı uyarısı: hedefi kendi DMR ID'niz olan çağrılar.
  - Etkin gruplar panosu: izlenen ve 286'lı grupların kutucukları; şu an konuşan, son etkinlik; dokununca dinleme.
  - Konuşma kaydının saklanması, web panelinden CSV olarak indirilmesi; günün en çok konuşanları ve grupları.
  - Talker Alias: akışta varsa, konuşanın telsizinden gelen adın gösterilmesi.

**Ek donanım**
- **GPS (NEO-6M / NEO-7M / NEO-M8N):** konum, lokatör, hız, saat, konumun kendiliğinden izlenmesi, saatin GPS'ten kurulması, gökyüzü haritası (5.7, 5.16). Kalanlar: hareket halinde APRS ve MESH konumu, yakındaki röle uyarısı, yol kaydı.
- **433 MHz LoRa (Ra-01):** internet olmadan LoRa-APRS (433.775 MHz) ve Meshtastic 433 MHz.
- **Heltec V3 (868 MHz):** Meshtastic 868 MHz ağına köprü; 433 ve 868'in birlikte çalıştığı bir yapı.
- **Sensörler (BMP280, DHT22):** sıcaklık, basınç ve nem; APRS hava durumu olarak yayın.
- **Pil ve INA219:** taşınabilir kullanım, pil gerilimi ve tüketim göstergesi.
- **DMR'da konuşma:** sesi AMBE+2'ye çevirecek açık ve yasal bir kodlayıcı olmadığı için iki yoldan biri gerekir: UART ile bağlanan bir MMDVM_HS / JumboSPOT kartı (kayıtlı hotspot olarak BrandMeister'a bağlanır, ses el telsizinde kodlanır) ya da bir AMBE donanım çipi (ör. ThumbDV).
- **SA868S ve SA818:** UHF ve VHF modülleri ile cihaz üzerinden analog telsiz görüşmesi özelliği eklenecek.
- İlk adım: kartın şemasından boşta kalan pinlerin çıkarılması; pin yetmezse G/Ç genişletici ya da yardımcı bir ESP32.

## Teşekkür

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) ve [ArduinoJson](https://arduinojson.org)
- Espressif: kart destek paketi ve ekran ile ses çipi sürücüleri (uçlar ve ayar dizileri buradan alındı)
- adsb.fi, adsb.lol, adsbdb ve OpenStreetMap gönüllüleri
- CelesTrak (T.S. Kelso) ve AMSAT; SGP4 için Vallado ve arkadaşlarının yayımladığı yöntem
- APRS-IS sunucu işletmecileri
- BrandMeister ekibi; `callrec` ve `pyspot_rx` projeleri (Open Terminal protokolü bunlardan öğrenildi)
- [OpenDMR](https://github.com/MW0MWZ/OpenDMR) (MW0MWZ), mbelib ve OP25 geliştiricileri: DMR ses çözücüsü
- [APRS-Agent](https://aprsagent.com) (TA3HX): VHF/UHF yayılım açılışı verisi ve kullanım izni
- POTA, NOAA SWPC ve NOAA Aviation Weather Center: açık veri servisleri

## Lisans

GNU GPL v2.0 (`LICENSE`). 5.8 sürümünden itibaren proje, GPL lisanslı DMR ses çözücüsünü (`EVBoard_AirRadar/src/ambe`, [OpenDMR](https://github.com/MW0MWZ/OpenDMR): mbelib-neo ve OP25 kodu) içerdiği için bütünüyle GPL v2.0 ile dağıtılır. Önceki sürümler MIT lisansıyla yayımlanmıştı.

Çözücü kodu eğitim amaçlı sunulmuştur; AMBE+2 yöntemi bazı ülkelerde patentle korunuyor olabilir. Kullanmadan önce bulunduğunuz yerin kurallarına bakın.

73
