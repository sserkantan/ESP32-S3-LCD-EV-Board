# EVBoard AirRadar

ESP32-S3-LCD-EV-Board için üç modlu bir amatör telsiz ve havacılık ekranı: canlı uçak radarı, APRS haritası ve BrandMeister DMR izleme. Tek bir Arduino dosyası; bilgisayar ya da ek sunucu gerektirmez.

[English](README.en.md) · [Sürüm geçmişi](CHANGELOG.md)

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
    <td align="center"><img src="docs/img/mode-page.png" width="250" alt="Mod seçimi"><br>Mod seçimi</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/radar-settings.png" width="250" alt="Radar ayarları"><br>Radar ayarları</td>
    <td align="center"><img src="docs/img/aprs-settings.png" width="250" alt="APRS ayarları"><br>APRS ayarları</td>
    <td align="center"><img src="docs/img/wifi-keyboard.png" width="250" alt="Ekran klavyesi"><br>Ekran klavyesi</td>
  </tr>
</table>

Bu görüntüler bilgisayardaki simülasyondan alındı: cihazdaki çizim kodunun aynısı, örnek verilerle çalıştırıldı. Görünen çağrı işaretleri ve mesajlar deneme verisidir. APRS harita ekranının görüntüsü burada yok, çünkü simülasyonda gerçek harita karoları kullanılmıyor.

## Ne yapar

**Uçak radarı**
- Seçtiğiniz konumun çevresindeki uçakları dönen tarama çizgili bir radar ekranında gösterir.
- Veriyi iki gönüllü ADS-B ağından (adsb.fi ve adsb.lol) alıp birleştirir.
- Uçağa dokununca ayrıntı sayfası açılır: tip, tescil, irtifa, hız, rota, squawk, rüzgâr ve güzergâh.
- İzler, güncellemeler arasında akıcı hareket ve veriden düşen uçağı 90 saniye tahmini konumla sürdürme.
- Uzaklığa göre sıralı uçak listesi.

**APRS**
- OpenStreetMap haritası üzerinde çevredeki APRS istasyonları (APRS-IS üzerinden, canlı).
- İstasyon ayrıntısı: son duyulma, uzaklık, hız, yorum; hava istasyonlarında sıcaklık, rüzgâr, nem, basınç.
- Uzaklığa ya da son duyulma zamanına göre sıralı istasyon listesi.
- İsteğe bağlı konum bildirme (beacon) ve durum yazısı. Varsayılan olarak kapalıdır.
- Mesajlaşma: gönderme, alma, alındı onayları ve yeniden deneme.

**DMR izleme**
- BrandMeister ağında, seçtiğiniz konuşma gruplarında o an kimin konuştuğunu ve son konuşanları gösterir.
- Ses çalmaz (aşağıda "Bilinen sınırlar" bölümüne bakın).

**Genel**
- Kurulum tamamen dokunmatik ekrandan: WiFi ağı ve şifresi, konum, birimler, ekran yönü.
- Ayarlar cihazın belleğinde saklanır.

## Donanım

| Parça | Durum |
|---|---|
| ESP32-S3-LCD-EV-Board, ana kart v1.4 ya da v1.5 | Gerekli |
| SUB2 ekran kartı (480×480, dokunmatik) | Bütün özellikler |
| SUB3 ekran kartı (800×480) | Yalnızca radar ekranı; dokunmatik özellikler yok, kartta denenmedi |
| Hoparlör | Gerekmez |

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
└── EVBoard_AirRadar.ino
```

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
| Mod değiştirme | MENU > CHANGE MODE |
| Ayarlar | MENU > SETTINGS (hangi moddaysanız onun ayarları açılır) |
| Ana ekrana dönme | BOOT tuşuna kısa basış |
| Dokunmatik testi | BOOT tuşunu 1,5 saniye basılı tutma |

**Radar:** uçağa dokunmak ayrıntıyı, boş yere dokunmak listeyi açar. Konum, menzil, birimler, etiket süresi, izler ve hareket ayarları SETTINGS'tedir.

**APRS:** SETTINGS > CALLSIGN ile çağrı işaretinizi girin; cihaz APRS-IS'e bağlanır. İstasyonlar yayın yaptıkça belirir, yani harita başta boştur. `-` ve `+` yakınlığı değiştirir. Sağ alttaki LIST istasyon listesini, zarf simgesi mesajları açar. Konum bildirme SETTINGS > BEACON altındadır.

**DMR:** GROUPS ile izlenecek grupları seçin: 286 ile başlayanlar (Türkiye) ve beş grup numarası.

## Veri kaynakları

Bu proje aşağıdaki servislerin verisini kullanır. Her birinin kendi kullanım koşulları vardır; cihazı kullanırken onlara uymak sizin sorumluluğunuzdadır.

| Kaynak | Ne için | Not |
|---|---|---|
| [adsb.fi](https://adsb.fi) | Uçak konumları | Kişisel, ticari olmayan kullanım; kaynak belirtmek zorunlu |
| [adsb.lol](https://adsb.lol) | Uçak konumları | |
| [adsbdb.com](https://www.adsbdb.com) | Güzergâh ve uçak tipi | Gönüllülerin derlediği veritabanı; her zaman doğru değildir |
| [OpenStreetMap](https://www.openstreetmap.org/copyright) | Harita karoları | © OpenStreetMap katkıcıları. Karolar bir kez indirilip cihazda saklanır |
| APRS-IS | APRS istasyonları ve mesajlar | Lisanslı amatörler içindir |
| BrandMeister | DMR etkinliği | Belgelenmemiş bir arayüz; değişirse bu mod çalışmaz |

## Güvenlik ve gizlilik

- **Yalnızca kendi çağrı işaretinizi kullanın.** APRS-IS giriş kodu çağrı işaretinden hesaplanır; cihaz yazılan her çağrı işaretiyle gönderim yapabilir. Sorumluluk çağrı işaretinin sahibindedir.
- **Konum bildirme herkese açıktır ve arşivlenir.** Varsayılan olarak kapalıdır; açıldığında konum 1–2 km belirsizlikle gönderilir.
- **Şifreler cihazda şifrelenmeden saklanır** (WiFi şifresi ve girildiyse BrandMeister hotspot şifresi).
- **Şifreli bağlantılarda sunucu sertifikası doğrulanmaz.**

## Bilinen sınırlar

- **Kapsama gönüllü alıcılara bağlıdır.** Ticari servislerde görünen bir uçak ya da istasyon burada görünmeyebilir.
- **Güzergâh bilgisi yanlış olabilir.** Uçağın konumu ve yönüyle bağdaşmayan kayıtlar gösterilmez, ama akla yatkın görünen yanlış bir kayıt yine çıkabilir.
- **DMR sesi çalınmaz.** DMR ekranındaki LISTEN düğmesi BrandMeister'a Open Terminal protokolüyle giriş yapar, ancak ses DMR'ın kendi kodeğiyle (AMBE) gelir ve cihaz bunu çözemez. Düğme deneysel olarak bırakılmıştır.
- **APRS istasyon listesi ve mesajlar cihaz kapanınca silinir.**
- **Mesaj metni** en çok 64 karakter ve yalnızca ASCII'dir.
- **DMR modu sürekli veri çeker** (yaklaşık saatte 25 MB).

## Nasıl sınandı

Kod, kartın donanımını ve ağ servislerini taklit eden bir bilgisayar simülasyonunda senaryolarla sınandı ve ESP32-S3 derleyicisiyle derlendi. APRS paket çözücü, açık kaynaklı `aprslib` kütüphanesiyle karşılaştırıldı. Radar, APRS ve DMR izleme özellikleri SUB2 ekranlı v1.5 kartta kullanılarak doğrulandı. SUB3 ekran kartta denenmedi.

## Teşekkür

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) ve [ArduinoJson](https://arduinojson.org)
- Espressif: kart destek paketi ve ekran ile ses çipi sürücüleri (uçlar ve ayar dizileri buradan alındı)
- adsb.fi, adsb.lol, adsbdb ve OpenStreetMap gönüllüleri
- APRS-IS sunucu işletmecileri
- BrandMeister ekibi; `callrec` ve `pyspot_rx` projeleri (Open Terminal protokolü bunlardan öğrenildi)

## Lisans

Henüz belirlenmedi. Depoya bir `LICENSE` dosyası ekleyin.

73
