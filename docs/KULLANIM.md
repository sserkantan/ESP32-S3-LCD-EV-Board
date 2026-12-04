# Kullanım kılavuzu

EVBoard AirRadar v4.9 için. Cihazdaki yazılar İngilizcedir; bu kılavuzda düğme ve satır adları ekranda göründüğü gibi yazılmıştır.

[Ana sayfa](../README.md) · [English manual](MANUAL.md) · [Sürüm geçmişi](../CHANGELOG.md)

> Ekran görüntüleri bilgisayardaki simülasyondan alındı: cihazdaki çizim kodunun aynısı, örnek verilerle çalıştırıldı. Görünen çağrı işaretleri, mesajlar, konuşmalar ve uydu saatleri deneme verisidir. APRS harita ekranının görüntüsü yok, çünkü simülasyon gerçek harita karolarını indirmez.

## İçindekiler

1. [İlk açılış](#1-ilk-açılış)
2. [Açılış ekranı (HOME)](#2-açılış-ekranı-home)
3. [Ortak ayarlar](#3-ortak-ayarlar)
4. [Uçak radarı](#4-uçak-radarı)
5. [APRS haritası](#5-aprs-haritası)
6. [APRS mesajları](#6-aprs-mesajları)
7. [DMR izleme](#7-dmr-izleme)
8. [Uydular](#8-uydular)
   - [MESH (Meshtastic)](#8b-mesh-meshtastic)
9. [HAM RADIO](#9-ham-radio)
10. [BOOT tuşu](#10-boot-tuşu)
11. [Sorun giderme](#11-sorun-giderme)

## 1. İlk açılış

Cihaz ilk açıldığında çevredeki WiFi ağlarını listeler. Ağınıza dokunun, şifreyi ekran klavyesinden yazıp OK'e basın. Ayar cihazda saklanır; yeni yazılım yükleseniz de silinmez.

<table><tr>
<td align="center"><img src="img/manual/wifi-list.png" width="240" alt="WiFi ağ listesi"><br>WiFi ağ listesi</td>
<td align="center"><img src="img/wifi-keyboard.png" width="240" alt="Ekran klavyesi"><br>Ekran klavyesi</td>
</tr></table>

Sonra şu iki ayarı yapın (ikisi de HOME > SETTINGS altında):

- **LOCATION:** konumunuzun adı, enlemi ve boylamı. Radarın merkezi, APRS haritası, uydu geçişleri ve röle uzaklıkları buna göre hesaplanır.
- **CALLSIGN:** çağrı işaretiniz. APRS ve mesajlaşma için gereklidir. Yalnızca kendi çağrı işaretinizi yazın.

## 2. Açılış ekranı (HOME)

Cihaz her açılışta HOME ekranıyla başlar. Bir satıra dokunmak o bölümü açar. Bir moddan ötekine geçmek için önce o modun MENU > HOME düğmesiyle buraya dönün.

<table><tr>
<td align="center"><img src="img/manual/home.png" width="240" alt="HOME"><br>HOME</td>
</tr></table>

| Satır | Ne açar |
|---|---|
| AIRCRAFT RADAR | Çevredeki uçaklar |
| APRS MAP | Harita üzerinde APRS istasyonları, mesajlar |
| DMR MONITOR | BrandMeister'da kim, hangi grupta konuşuyor |
| SATELLITES | Amatör uyduların geçişleri |
| MESH (MESHTASTIC) | Meshtastic ağındaki mesajlar ve düğümler |
| HAM RADIO | Saat, işaret istasyonları, bant planı, röleler, yayılım |
| SETTINGS | Bütün modların ortak ayarları |

Altta WiFi durumu, tarih ve saat, konum adı, çağrı işareti ve yazılım sürümü yazar.

## 3. Ortak ayarlar

HOME > SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/common-settings.png" width="240" alt="Ortak ayarlar"><br>Ortak ayarlar</td>
<td align="center"><img src="img/manual/factory-reset.png" width="240" alt="Fabrika ayarları"><br>FACTORY RESET</td>
</tr></table>

| Satır | Açıklama |
|---|---|
| WIFI | Kayıtlı ağlar, yeni ağ ekleme, ağ seçenekleri (aşağıda) |
| LOCATION | Konum adı, enlem, boylam |
| CALLSIGN | Çağrı işareti (ör. TA1ABC ya da TA1ABC-7) |
| UNITS | Uzaklık, irtifa ve hız birimleri |
| ROTATION | Ekran yönü |
| SCREEN & LED | Ekranın kendiliğinden kapanması, durum LED'i, dokunmatik testi (aşağıda) |
| FACTORY RESET | Bütün ayarları, WiFi bilgisini, mesajları ve harita belleğini siler; onay ister |

### WIFI

Cihaz en çok üç ağı şifreleriyle saklar. Açılışta ve bağlantı kopunca çevreyi tarar ve menzildeki kayıtlı ağa kendiliğinden bağlanır; evden işe gidince şifre girmek gerekmez. Dördüncü ağ eklenince en uzun süredir kullanılmayan silinir.

<table><tr>
<td align="center"><img src="img/manual/wifi-saved.png" width="240" alt="Kayıtlı ağlar"><br>WIFI</td>
<td align="center"><img src="img/manual/wifi-network.png" width="240" alt="Ağ seçenekleri"><br>Ağ seçenekleri</td>
</tr></table>

- **Üst satırlar:** bağlı ağ, sinyal, kanal, IP adresi, MAC adresi ve açılıştan beri kopma sayısı.
- **ADD:** çevredeki ağları listeler. Listenin son satırı **HIDDEN NETWORK**, adını yayınlamayan ağın adını elle yazmak içindir.
- **RECONNECT:** yeniden tarar ve menzildeki en uygun kayıtlı ağa bağlanır.
- **Kayıtlı ağa dokununca** seçenekleri açılır:

| Satır | Açıklama |
|---|---|
| CONNECT NOW | Bu ağa şimdi bağlanır |
| PRIORITY | FIRST: birden çok kayıtlı ağ menzildeyken sinyali zayıf olsa da bu seçilir. Yalnızca bir ağ FIRST olabilir |
| DATA SAVER | Telefon paylaşımı gibi kotalı ağlar için: yeni harita karosu indirilmez, DMR durur, radar üç kat seyrek yenilenir |
| LOCATION HERE | Açılınca o anki LOCATION ayarını bu ağa bağlar; ağa her bağlanışta o konum seçilir. Bağlıyken LOCATION'ı değiştirirseniz ağın konumu da güncellenir |
| PASSWORD | Şifreyi değiştirir |
| FORGET NETWORK | Ağı siler; ikinci dokunuş onaylar |

- Kayıtlı ağlardan hiçbiri menzilde değilse cihaz 30 saniyede bir aramayı sürdürür.
- Şifreler cihazın ayar belleğinde şifrelenmeden durur; kartı eline geçiren biri okuyabilir. FACTORY RESET hepsini siler.

### SCREEN & LED

<table><tr>
<td align="center"><img src="img/manual/screen-led.png" width="240" alt="Ekran ve LED ayarları"><br>SCREEN & LED</td>
</tr></table>

| Satır | Açıklama |
|---|---|
| SCREEN OFF AFTER | Dokunulmadan geçen bu süre sonunda ekran kapanır: NEVER / 1 / 5 / 15 / 30 dk |
| STATUS LED | Kart üzerindeki LED 5 saniyede bir kısa yanar: yeşil = çalışıyor, kırmızı = WiFi yok |
| MESSAGE LED | Okunmamış mesaj varken LED yanıp söner: sarı = APRS, mavi = MESH |
| LED BRIGHTNESS | LOW / MEDIUM / HIGH |
| EMERGENCY ALARM | APRS acil durum alarmı ([APRS bölümüne](#acil-durum-alarmı) bakın) |
| TOUCH TEST | Dokunmatik ekran denemesi |

- **Ekran kapalıyken** görüntü siyahtır ve çizim durur. Radar ve DMR veri çekmeyi bırakır; APRS ve MESH bağlantıları (kendi modlarında ya da STAY CONNECTED açıksa) sürer, mesajlar toplanır.
- **Açmak için** ekrana dokunun ya da BOOT'a basın. Ekran kapandığı sayfada açılır; bu ilk dokunuş bir düğmeye basmış sayılmaz. Kurulu bir uydu uyarısı çalınca ekran kendiliğinden açılır.
- Klavye ve dokunmatik testi açıkken ekran kapanmaz.
- LED ekran açıkken de çalışır. Mesajı okuyunca yanıp sönme durur.
- **Bu kartta ekranın arka ışığı yazılımla kapatılamaz.** Kapalı ekran karanlıkta hafifçe parlar ve güç tasarrufu sınırlıdır.

## 4. Uçak radarı

Seçtiğiniz konumun çevresindeki uçakları gösterir. Veri iki gönüllü ADS-B ağından (adsb.fi ve adsb.lol) gelir.

<table><tr>
<td align="center"><img src="img/radar.png" width="240" alt="Radar"><br>Radar</td>
<td align="center"><img src="img/aircraft-detail.png" width="240" alt="Uçak ayrıntısı"><br>Uçak ayrıntısı</td>
<td align="center"><img src="img/aircraft-list.png" width="240" alt="Uçak listesi"><br>Uçak listesi</td>
</tr></table>

- **Uçağa dokunmak:** ayrıntı sayfası açılır (tip, tescil, irtifa, hız, rota, squawk, güzergâh).
- **Boş yere dokunmak:** uzaklığa göre sıralı uçak listesi.
- **Veriden düşen uçak** 90 saniye boyunca tahmini konumuyla gösterilir.
- **Güzergâh** gönüllülerin tuttuğu bir veritabanından gelir ve yanlış olabilir; uçağın konumu ve yönüyle bağdaşmayan güzergâh gösterilmez.

<table><tr>
<td align="center"><img src="img/manual/radar-menu.png" width="240" alt="Radar menüsü"><br>MENU</td>
<td align="center"><img src="img/manual/radar-settings.png" width="240" alt="Radar ayarları"><br>RADAR SETTINGS</td>
</tr></table>

| Ayar | Açıklama |
|---|---|
| RANGE | Radarın menzili |
| LABELS | Uçak etiketlerinin ne kadar süre göründüğü |
| TRAILS | Uçakların arkasındaki izler |
| MOTION | Güncellemeler arasında akıcı hareket |

## 5. APRS haritası

OpenStreetMap haritası üzerinde çevrenizdeki APRS istasyonlarını gösterir. Çağrı işareti girilmişse cihaz APRS-IS ağına bağlanır. İstasyonlar yayın yaptıkça belirir; harita başta boştur.

| Düğme | İşlev |
|---|---|
| HOME | Açılış ekranına dönüş |
| `-` / `+` | Uzaklaştırma / yakınlaştırma |
| MENU | APRS menüsü |
| LIST | İstasyon listesi |
| Zarf | Mesajlar; okunmamış mesaj varsa sarıya döner |

- **İstasyona dokunmak:** ayrıntı (son duyulma, uzaklık, hız, yorum; hava istasyonlarında sıcaklık, rüzgâr, nem, basınç).
- **Harita karoları** bir kez indirilir ve cihazda saklanır. Bellek dolunca cihaz, kendi konumunuzun ve o an baktığınız yerin dışındaki karoları silerek yer açar.

<table><tr>
<td align="center"><img src="img/aprs-station-list.png" width="240" alt="İstasyon listesi"><br>İstasyon listesi</td>
<td align="center"><img src="img/aprs-weather-station.png" width="240" alt="Hava istasyonu"><br>Hava istasyonu</td>
<td align="center"><img src="img/manual/aprs-menu.png" width="240" alt="APRS menüsü"><br>MENU</td>
</tr></table>

### Acil durum alarmı

APRS'te bir istasyon konumunu Mic-E "Emergency" durumuyla gönderirse (el telsizlerindeki acil durum seçeneği) cihaz uyarı verir: ekran kapalıysa açılır, LED hızlı kırmızı yanıp söner, hoparlörden dört ton çalar; ana menüde APRS satırında ve sayfaların sol üst köşesinde **SOS** ve çağrı işareti görünür, harita durum satırı kırmızıya döner. İstasyonun sayfasını açınca ya da 10 dakika sonra uyarı susar; aynı istasyon için yarım saat içinde yeniden çalmaz.

<img src="img/manual/aprs-emergency.png" width="240" alt="Acil durum bildiren istasyon">

- Yalnızca haritanın kapsadığı bölgedeki istasyonlar duyulur.
- Deneme amaçlı gönderilen paketler de alarmı çaldırır. Kapatmak için: HOME > SETTINGS > SCREEN & LED > EMERGENCY ALARM.
- Bu bir bilgilendirmedir; gerçek bir acil durumda yetkili kurumlara haber verin.

### APRS ayarları

MENU > APRS SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/aprs-settings.png" width="240" alt="APRS ayarları"><br>APRS SETTINGS</td>
<td align="center"><img src="img/aprs-beacon.png" width="240" alt="Konum bildirme"><br>BEACON</td>
</tr></table>

| Satır | Açıklama |
|---|---|
| BEACON | Konum bildirme ayarları (aşağıda) |
| MAP BRIGHTNESS | Haritanın parlaklığı |
| CALLSIGN LABELS | İstasyonların yanında çağrı işareti |
| KEEP STATIONS | Duyulmayan istasyonun haritada kalma süresi |
| CLEAR MESSAGES | Saklanan mesajları siler; ikinci dokunuş onaylar |
| CLEAR MAP CACHE | Saklanan harita karolarını siler; doluluk oranını gösterir; ikinci dokunuş onaylar |
| STAY CONNECTED | APRS bağlantısını başka modlarda da açık tutar (OFF / IN ALL MODES / ALL MODES + SOUND); ayrıntısı [MESH bölümünde](#8b-mesh-meshtastic) |

### Konum bildirme (BEACON)

Varsayılan olarak **kapalıdır**. Açarsanız konumunuz APRS ağına gönderilir; bu bilgi herkese açıktır ve arşivlenir. Konum varsayılan olarak 1–2 km belirsizlikle gönderilir. Sayfada simge, gönderme aralığı, yorum ve durum yazısı ayarlanır; SEND NOW ile elle gönderilir.

## 6. APRS mesajları

Haritadaki zarf simgesi ya da MENU > MESSAGES. Son 35 mesaj cihaz kapansa da saklanır.

<table><tr>
<td align="center"><img src="img/manual/aprs-messages.png" width="240" alt="Mesaj listesi"><br>Mesaj listesi</td>
<td align="center"><img src="img/manual/aprs-message-view.png" width="240" alt="Mesaj sayfası"><br>Mesaj sayfası</td>
</tr></table>

- **Mesaja dokunmak:** metnin tamamı büyük yazıyla açılır. REPLY o istasyona yazar, DELETE mesajı siler.
- **Giden mesajın durumu:**

| Yazı | Anlamı |
|---|---|
| queued | Sırada, henüz gönderilmedi |
| sent 2/4, no ack | Gönderildi, alındı cevabı bekleniyor (dört kez denenir) |
| delivered | Karşı istasyon aldığını bildirdi |
| NO ACK | Dört denemede de cevap gelmedi |
| REJECTED | Karşı istasyon reddetti |

"delivered" yalnızca karşı istasyon o anda ağa bağlıysa ve mesaj alabiliyorsa çıkar. Kendi çağrı işaretinize mesaj gönderemezsiniz.

### Yeni mesaj

NEW'e basınca önce alıcı, sonra metin seçilir.

<table><tr>
<td align="center"><img src="img/manual/aprs-quick-stations.png" width="240" alt="Hızlı alıcılar"><br>1. Alıcı</td>
<td align="center"><img src="img/manual/aprs-quick-texts.png" width="240" alt="Hızlı metinler"><br>2. Metin</td>
</tr></table>

- **Hazır alıcıya dokunmak** onu seçer. TYPE CALLSIGN ile klavyeden yazılır.
- **Hazır metne dokunmak** klavyeyi o metinle açar; OK gönderir, isterseniz önce düzeltirsiniz. TYPE TEXT boş klavye açar.
- **Boş satıra dokunmak** yeni alıcı ya da metin ekler. **X** satırı siler.
- **Ön ek:** alıcıya, her mesajın başına konacak bir yazı tanımlanabilir. APRS–WhatsApp geçidi (WTSAPP) için bu `@takmaad ` biçimindedir (sonunda boşlukla). Geçidin kullanımı için [wtsapp.org](https://wtsapp.org) sayfasına bakın.
- Mesaj en çok 64 karakterdir (ön ek dahil) ve yalnızca ASCII harfler içerir.

## 7. DMR izleme

BrandMeister ağında, seçtiğiniz konuşma gruplarında o an kimin konuştuğunu ve son konuşmaları gösterir. Ses çalmaz.

<table><tr>
<td align="center"><img src="img/manual/dmr.png" width="240" alt="DMR izleme"><br>DMR izleme</td>
<td align="center"><img src="img/manual/dmr-settings.png" width="240" alt="DMR ayarları"><br>GROUPS</td>
</tr></table>

- **Üst kutu:** o an konuşanın çağrı işareti, adı, konuşma grubu, ülkesi ve konuşma süresi.
- **Liste:** son 35 konuşma. CC sütunu ülke kodudur; DMR numarasının başındaki ülke kodundan bulunur.
- **Sayfa değiştirme:** listenin alt yarısına dokununca eski konuşmalar, üst yarısına dokununca yeniler gelir.
- **GROUPS:** izlenecek gruplar. TURKEY (286…) açıkken 286 ile başlayan bütün gruplar izlenir; ayrıca beş grup numarası girilebilir.
- **LISTEN ve VOL düğmeleri deneyseldir.** Cihaz BrandMeister'a giriş yapabilir, ama ses DMR'ın kendi kodeğiyle (AMBE) geldiği için çalınamaz.

Bu mod sürekli veri çeker (yaklaşık saatte 25 MB).

## 8. Uydular

Sekiz amatör uydunun (ISS, SO-50, AO-91, PO-101, AO-123, CAS-3H, RS-44, FO-29) konumunuzdan görülen 48 saatlik geçişlerini gösterir. Yörünge verisi CelesTrak'tan 12 saatte bir alınır ve cihazda saklanır; hesap cihazda yapılır. İlk açılışta hesap birkaç saniye ile yarım dakika arası sürebilir.

<table><tr>
<td align="center"><img src="img/manual/sat-passes.png" width="240" alt="Geçiş listesi"><br>Geçiş listesi</td>
<td align="center"><img src="img/manual/sat-satellite.png" width="240" alt="Uydu sayfası"><br>Uydu sayfası</td>
<td align="center"><img src="img/manual/sat-pass.png" width="240" alt="Geçiş sayfası"><br>Geçiş sayfası</td>
</tr></table>

- **Geçiş listesi:** bütün uyduların geçişleri zamana göre tek listede. Sütunlar: uydu, gün, doğuş saati, en yüksek açı, süre, kalan süre. Yüksek geçişler (40° üstü) sarı yazılır; el telsiziyle en kolay olanlar bunlardır.
- **Satıra dokunmak:** o uydunun sayfası. Dinleme ve gönderme frekansı, ton, uydunun şu anki yönü ve sıradaki geçişleri.
- **Geçişe dokunmak:** geçiş sayfası.
  - Gökyüzü çizimi: ortası tepe noktası, dış halka ufuk, kuzey yukarıda. Dolu nokta doğuş, boş halka batış; geçiş sürerken sarı nokta uydunun o anki yeridir.
  - Doğuş, en yüksek nokta ve batış saatleri ile yönleri.
  - Frekanslar: geçişten önce doğuştaki ve batıştaki Doppler kaymalı değerler; geçiş sürerken o an ayarlanacak frekans.
  - ALARM: o geçiş için hoparlörden sesli uyarı kurar (doğuştan önce ve doğuş anında). Cihaz kapanınca silinir.

**DOPPLER düğmesi** (geçiş sayfasında) adım tablosunu açar. El telsizleri 5 kHz adımla ayarlandığı için tablo, geçiş boyunca dinleme ve gönderme frekansının hangi saatte hangi adıma geçeceğini verir; geçiş sürerken geçerli satır sarı gösterilir. Üstte uydunun o anki yönü (AZ, pusula yönüyle) ve ufuktan yüksekliği (EL) büyük yazılır; anteni oraya çevirirsiniz.

<img src="img/manual/sat-doppler.png" width="240" alt="Doppler adım tablosu">

Cihaz bir uydunun o an açık olup olmadığını bilmez; yalnızca gökyüzündeki yerini hesaplar. Bazı uydular programla ya da yalnızca güneş ışığında çalışır; bu notlar uydu sayfasında yazar.

### Uydu ayarları

MENU > SATELLITE SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/sat-settings.png" width="240" alt="Uydu ayarları"><br>SATELLITE SETTINGS</td>
<td align="center"><img src="img/manual/sat-pick.png" width="240" alt="Uydu seçimi"><br>SATELLITES</td>
</tr></table>

| Satır | Açıklama |
|---|---|
| LOWEST PASS SHOWN | En yüksek noktası bu açının altında kalan geçişler listelenmez (5, 10, 20, 30°) |
| ALARM | Uyarının doğuştan kaç dakika önce çalacağı (1, 2, 5) |
| SATELLITES | İzlenecek uydular. RS-44 ve FO-29 için SSB/CW telsiz gerekir; FM el telsizi kullanıyorsanız kapatabilirsiniz |

## 8b. MESH (Meshtastic)

Meshtastic düğümlerinin MQTT sunucusuna aktardığı trafiği gösterir ve aynı yoldan mesaj gönderir; ek donanım gerekmez. Varsayılan sunucu TA Mesh topluluk sunucusudur (mqtt.tamesh.org).

**Kurulum:** MENU > MESH SETTINGS altında USER NAME ve PASSWORD satırlarına ağın üyelik sayfasından aldığınız bilgileri girin. SERVER, ROOT TOPIC ve CHANNEL hazır gelir.

<table><tr>
<td align="center"><img src="img/manual/mesh-messages.png" width="240" alt="Mesh mesajları"><br>Mesajlar</td>
<td align="center"><img src="img/manual/mesh-nodes.png" width="240" alt="Düğümler"><br>NODES</td>
<td align="center"><img src="img/manual/mesh-node.png" width="240" alt="Düğüm ayrıntısı"><br>Düğüm ayrıntısı</td>
</tr><tr>
<td align="center"><img src="img/manual/mesh-map.png" width="240" alt="Düğüm haritası"><br>MAP (yakın görünüm)</td>
<td align="center"><img src="img/manual/mesh-settings.png" width="240" alt="Mesh ayarları"><br>MESH SETTINGS</td>
</tr></table>

- **Ana ekran:** kanal mesajları, yeniden eskiye. Satırın başında gönderenin ve alıcının kısa adı yazar (ALL: herkese). Mesaja dokununca metnin tamamı açılır.
- **NODES:** duyulan düğümler, en son duyulandan başlayarak. Dokununca ayrıntı: konum, size uzaklığı, locator, pil, sıcaklık, geçitteki sinyal değeri.
- **Üstteki durum satırı:** bağlantı durumu, paket ve düğüm sayısı. "login refused" görürseniz kullanıcı adını ve şifreyi kontrol edin.
- **MAP:** konum bildiren düğümler Türkiye haritasında. Haritaya dokununca o bölge büyür; düğüme dokununca ayrıntısı açılır, kenara dokunmak haritayı kaydırır.
- **WRITE TO CHANNEL:** kanala mesaj yazar (en çok 64 karakter). Mesaj sayfasındaki **REPLY (DIRECT)** yalnızca o düğüme yazar. Kendi mesajlarınız listede "ME" olarak görünür.
- **Mesaj ulaştı mı:** REPLY (DIRECT) ile gönderdiğiniz mesaj alıcı düğümden onay ister. Listede adın yerinde durumu yazar: **waiting** (bekleniyor), **DELIVERED** (alıcı düğüm onayladı), **NO ACK** (iki dakikada onay gelmedi), **FAILED** (ağ hata bildirdi). Kanala (ALL) yazılan mesajlar için ağ onay göndermez; bu mesajların radyoya çıkıp çıkmadığı cihazdan görülemez.

<img src="img/manual/mesh-delivered.png" width="240" alt="Doğrudan mesajın durumu">

- **SHARE POSITION (konum paylaşımı):** MESH SETTINGS altındadır, varsayılan **OFF**. Satıra dokundukça OFF > APPROX. 3 km > EXACT sırasıyla değişir. Açıkken, MESH modunda bağlandıktan 30 sn sonra ve ardından 15 dakikada bir, ortak LOCATION ayarındaki konum ağa yayınlanır. APPROX. seçeneğinde konum yaklaşık 3 km'lik bir ızgara noktasına yuvarlanır. Yayınlanan konum ağdaki herkese ve MQTT'yi dinleyen harita sitelerine açıktır; ev adresinizi göstermek istemiyorsanız APPROX. kullanın.
- **Ağdaki davranış:** cihaz, size doğrudan yazılan mesajlara alındı onayı gönderir, adınızı ya da konumunuzu soran düğümlere yanıt verir (konum yalnızca paylaşım açıksa). Konum paylaşımı açıkken ağ haritaları için harita raporu da yayınlanır; haritada duyarlık en çok yaklaşık 700 m'dir.
- **STAY CONNECTED (arka planda bağlı kal):** MESH SETTINGS ve APRS SETTINGS altında ayrı ayrı bulunur, varsayılan **OFF**. Kapalıyken moddan çıkınca bağlantı kapanır ve o sırada gelen mesajlar kaçar. Satıra dokundukça OFF > IN ALL MODES > ALL MODES + SOUND sırasıyla değişir. **ALL MODES + SOUND** seçeneğinde yeni mesaj gelince iki kısa ses çalar (hoparlör takılıysa). **IN ALL MODES** seçilince bağlantı radar, uydu, HAM RADIO ve ana menüde de açık kalır; mesajlar toplanır, APRS beacon ve MESH konum yayını sürer. Yalnızca DMR modunda beklemeye alınır. Yeni mesaj gelince ana menüde ilgili satırda "2 NEW" gibi bir sayı, diğer sayfalarda sol üst köşede "APRS 2" / "MESH 2" görünür. Bağlantı açık ve yeni mesaj yokken ana menüde "ON" yazar.

<img src="img/manual/home-new-messages.png" width="240" alt="Ana menüde yeni mesaj sayısı">

- **PACKET LOG (paket günlüğü):** MENU > PACKET LOG, ağdan gelen son 60 paketi yeniden eskiye listeler: gönderen, alıcı, paket türü (TEXT, POSITION, NODE INFO, TELEMETRY, ENCRYPTED...) ve varsa paketi duyan geçitteki sinyal (dB). Ağın canlı olup olmadığını görmek için kullanışlıdır.

<img src="img/manual/mesh-packets.png" width="240" alt="Paket günlüğü">

- **Mesajlar saklanır:** son 40 mesaj ve 80 düğüm cihazın dosya belleğine yazılır, cihaz kapanıp açılınca geri gelir. Yazma işlemi sayfa değiştirirken yapılır (en sık dakikada bir); aynı sayfada beklerseniz 10 dakikada bir ekran kısa süre yeniden çizilerek kaydedilir. Son dakikalarda gelen mesajlar ani güç kesilmesinde kaybolabilir. APRS SETTINGS > CLEAR MAP CACHE ve FACTORY RESET bu kaydı da siler.
- **Gönderme nasıl çalışır:** cihaz ağda çağrı işaretinizle sanal bir düğüm olarak görünür. Mesaj MQTT sunucusuna gider; radyoya çıkması, bir geçit düğümünün onu aktarmasına bağlıdır. Göndermek için kanal adı (MESH SETTINGS > CHANNEL) ağdakiyle aynı olmalıdır.
- Yalnızca MQTT'ye aktarılan trafik görünür; şifreli kanalların içeriği okunamaz.

## 9. HAM RADIO

HOME > HAM RADIO. Beş sayfa ve bir araçlar menüsü (TOOLS) içerir.

<table><tr>
<td align="center"><img src="img/manual/ham-menu.png" width="240" alt="HAM RADIO menüsü"><br>HAM RADIO</td>
</tr></table>

### STATION CLOCK

UTC ve yerel saat, çağrı işareti, Maidenhead locator, gün doğumu ve batımı, gece-gündüz çizgili dünya haritası. Haritada sarı nokta güneşin tam tepede olduğu yer, artı işareti sizin konumunuzdur.

### BEACONS

18 NCDXF/IARU işaret istasyonu, her birinin size uzaklığı ve yönü. Her istasyon beş bantta (14.100, 18.110, 21.150, 24.930, 28.200 MHz) sırayla 10'ar saniye yayın yapar; o an yayında olanlar sarı satırda, bandıyla birlikte gösterilir. Çizelge UTC saatine bağlıdır; bir istasyonun gerçekten yayında olup olmadığını cihaz bilemez.

<table><tr>
<td align="center"><img src="img/manual/ham-clock.png" width="240" alt="İstasyon saati"><br>STATION CLOCK</td>
<td align="center"><img src="img/manual/ham-beacons.png" width="240" alt="İşaret istasyonları"><br>BEACONS</td>
</tr></table>

### BAND PLAN

Türkiye VHF (144–146 MHz) ve UHF (430–440 MHz) bant planı. Kaynak: TA3UFS Fırat Soygül'ün [Türkiye Amatör Radyo Bandı Planı](https://github.com/firatsoygul/TurkiyeAmatorRadyoBandiPlani) (v2024.02.28). Bağlayıcı olan yürürlükteki mevzuattır.

- Üstteki düğmeler bandı seçer.
- Renkli çubuğa ya da listedeki bir satıra dokununca o bölümün ayrıntısı açılır: kullanım, modlar, en çok bant genişliği, güç sınırları.
- Röle bölümlerinde kanallar dinleme ve gönderme frekansıyla, simplex bölümlerinde kanallar ve çağrı frekansları listelenir.

<table><tr>
<td align="center"><img src="img/manual/ham-band-plan.png" width="240" alt="Bant planı"><br>BAND PLAN</td>
<td align="center"><img src="img/manual/ham-band-segment.png" width="240" alt="Bölüm ayrıntısı"><br>Röle çıkış kanalları</td>
</tr></table>

### REPEATERS

Türkiye röle listesi, konumunuza en yakından başlayarak. Liste bu depodaki [`Code/repeaters.csv`](../Code/repeaters.csv) dosyasından indirilir, cihazda saklanır ve haftada bir kendiliğinden yenilenir.

<table><tr>
<td align="center"><img src="img/manual/rpt-list.png" width="240" alt="Röle listesi"><br>Liste</td>
<td align="center"><img src="img/manual/rpt-detail.png" width="240" alt="Röle ayrıntısı"><br>Ayrıntı</td>
<td align="center"><img src="img/manual/rpt-own.png" width="240" alt="Elle eklenen röle"><br>Elle eklenen röle (mavi)</td>
</tr></table>

| Düğme | İşlev |
|---|---|
| MAP | Türkiye haritası |
| BAND | Süzgeç: hepsi / VHF / UHF |
| MODE | Süzgeç: hepsi / FM / dijital / APRS / EchoLink |
| UPDATE | Listeyi şimdi indir |
| ADD | Kendi rölenizi ekleyin |

- **Satıra dokunmak:** ayrıntı. Dinleme ve gönderme frekansı (el telsizine göre), kayma, ton ve ton yönü, mod, DMR renk kodu / zaman dilimi / numarası, durum, işleten, uzaklık ve yön.
- **ON MAP** (ayrıntı sayfasında): APRS haritasını o röleyi ortalayarak açar.
- **`~` işaretli uzaklık:** listede o rölenin konumu yoktur; uzaklık il merkezine göredir.
- **ADD:** ad, dinleme frekansı ve ton sorulur. Gönderme frekansı standart kaymadan hesaplanır (VHF −0,6 MHz, UHF −7,6 MHz). Eklediğiniz röle mavi görünür, liste güncellense de kalır; ayrıntı sayfasındaki DELETE ile silinir.

**Harita:** haritaya dokununca o bölge büyür ve il adları yazılır. Büyük görünümde ile dokununca yalnızca o ilin röleleri listelenir; kenara dokunmak haritayı kaydırır, ZOOM OUT bütün haritaya döner. Listede il süzgeci açıkken BACK önce süzgeci kaldırır.

<table><tr>
<td align="center"><img src="img/manual/rpt-map.png" width="240" alt="Röle haritası"><br>Harita</td>
<td align="center"><img src="img/manual/rpt-map-zoom.png" width="240" alt="Yakın görünüm"><br>Yakın görünüm</td>
</tr></table>

Röle bilgisi gönüllülerin tuttuğu listelerden derlenmiştir ve sahada doğrulanmamıştır; kullanmadan önce havada deneyin.

### PROPAGATION

Güneş akısı (10,7 cm), gezegensel K indisi ve son üç günlük grafiği, güneş rüzgârı hızı ve manyetik alan (Bz, Bt). Veri NOAA SWPC'den gelir, sayfa açıkken 30 dakikada bir yenilenir. Alttaki yorum satırları bu göstergelere dayanan genel kurallardır, tahmin değildir.

<table><tr>
<td align="center"><img src="img/manual/ham-propagation.png" width="240" alt="Yayılım"><br>PROPAGATION</td>
</tr></table>

### TOOLS

Çevrimdışı hesaplayıcılar ve başvuru kartları.

<table><tr>
<td align="center"><img src="img/manual/ham-tools.png" width="240" alt="Araçlar"><br>TOOLS</td>
<td align="center"><img src="img/manual/ham-grid.png" width="240" alt="Lokator ve yön"><br>GRID & BEARING</td>
<td align="center"><img src="img/manual/ham-calc.png" width="240" alt="Hesaplayıcı"><br>ANTENNA & RF CALCULATOR</td>
</tr></table>

- **GRID & BEARING:** kendi lokatorunuzu gösterir. TARGET LOCATOR satırına 4 ya da 6 karakterli bir lokator (ör. JO62, KM68ab) girince o karenin ortasına kısa yol ve uzun yol mesafesini ve yön açısını, ayrıca oradan size dönüş yönünü verir. Yönler gerçek kuzeye göredir.
- **ANTENNA & RF CALCULATOR:** üç giriş vardır. FREQUENCY için dalga boyu, yarım dalga dipol, çeyrek dalga ve 5/8 dalga dikey anten boyları (uç etkisi için %5 kısaltılmış; uzun kesip SWR'a göre kısaltın). POWER için dBm ve dBW karşılığı. SWR için geri dönüş kaybı, yansıyan güç yüzdesi ve uyumsuzluk kaybı.
- **PHONETIC ALPHABET, Q CODES, RST REPORT:** ITU/NATO heceleme alfabesi, sık kullanılan Q kodları ve RST tablosu. `<` ve `>` ile kartlar arasında geçilir.

<table><tr>
<td align="center"><img src="img/manual/ham-phonetic.png" width="240" alt="Fonetik alfabe"><br>PHONETIC ALPHABET</td>
<td align="center"><img src="img/manual/ham-qcodes.png" width="240" alt="Q kodları"><br>Q CODES</td>
<td align="center"><img src="img/manual/ham-rst.png" width="240" alt="RST"><br>RST REPORT</td>
</tr></table>

## 10. BOOT tuşu

| Basış | İşlev |
|---|---|
| Kısa | Bulunduğunuz modun ana ekranına döner (HAM RADIO sayfalarında ve ortak ayarlarda HOME'a) |
| 1,5 saniye basılı | Dokunmatik testi |

## 11. Sorun giderme

| Belirti | Olası neden ve çözüm |
|---|---|
| Derleme `Bus_RGB` hatasıyla duruyor | Board olarak "ESP32S3 Dev Module" seçin |
| Ekran boş ya da bozuk | Tools > PSRAM: "OPI PSRAM" olmalı |
| Harita her açılışta yeniden iniyor | Partition Scheme: "16M Flash (3MB APP/9.9MB FATFS)" olmalı |
| APRS'te "unverified" | Çağrı işaretini HOME > SETTINGS > CALLSIGN'dan kontrol edin |
| Giden mesaj "NO ACK" | Karşı istasyon o an ağa bağlı değil ya da mesaj almıyor |
| Uydularda "CELESTRAK: ERROR 403" | Veri çok sık istendi; birkaç saat sonra kendiliğinden düzelir. Cihazı tekrar tekrar yeniden başlatmayın |
| Uydu listesi boş, "Calculating passes..." | İlk hesap yarım dakikaya kadar sürebilir |
| Röle listesi boş | WiFi bağlantısını kontrol edip UPDATE'e basın |
| MESH'te "login refused" | MESH SETTINGS altında USER NAME ve PASSWORD'ü kontrol edin |
| Saatler `--:--` | Saat internetten alınır; WiFi bağlantısını kontrol edin |
| Kısa bir an ekran kararıyor | Cihaz belleğe yazıyor (mesaj, harita karosu, ayar); olağandır |

73
