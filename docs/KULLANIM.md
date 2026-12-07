# Kullanım kılavuzu

EVBoard AirRadar v5.19.1 için. Cihazdaki yazılar İngilizcedir; bu kılavuzda düğme ve satır adları ekranda göründüğü gibi yazılmıştır.

[Ana sayfa](../README.md) · [English manual](MANUAL.md) · [Sürüm geçmişi](../CHANGELOG.md)

> APRS haritası dışındaki ekran görüntüleri bilgisayardaki simülasyondan alındı: cihazdaki çizim kodunun aynısı, örnek verilerle çalıştırıldı. Görünen çağrı işaretleri, mesajlar, konuşmalar ve uydu saatleri deneme verisidir. APRS haritası kartın ekranından çekildi (simülasyon gerçek harita karolarını indirmez).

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
   - [POTA](#9b-pota)
   - [GPS](#9c-gps)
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

Cihaz her açılışta HOME ekranıyla başlar. Bir kutuya dokunmak o bölümü açar. Bir moddan ötekine geçmek için önce o modun MENU > HOME düğmesiyle buraya dönün.

<table><tr>
<td align="center"><img src="img/manual/home.png" width="240" alt="HOME"><br>HOME</td>
</tr></table>

| Kutu | Ne açar |
|---|---|
| RADAR | Çevredeki uçaklar |
| APRS | Harita üzerinde APRS istasyonları, mesajlar |
| DMR | BrandMeister'da kim, hangi grupta konuşuyor |
| SATELLITES | Amatör uyduların geçişleri |
| MESH | Meshtastic ağındaki mesajlar ve düğümler |
| HAM RADIO | İşaret istasyonları, bant planı, röleler, yayılım, araçlar, defter, POTA spotları, acil durum frekansları |
| CLOCK | İstasyon saati: UTC ve yerel saat, lokator, gün doğumu ve batımı, gece-gündüz haritası ([HAM RADIO bölümünde](#clock) anlatılır) |
| GPS | Karta bağlı GPS modülünden konum ([GPS](#9c-gps) bölümü) |
| SETTINGS | Bütün modların ortak ayarları |

APRS ve MESH kutularının sağ üst köşesinde okunmamış mesaj sayısı ("2 NEW"), arka planda bağlıyken "ON", acil durum alarmında "SOS" görünür.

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
| SCREEN & LED | Ekranın kendiliğinden kapanması, durum LED'i, ekran yönü, dokunmatik testi (aşağıda) |
| SOUND | Ses düzeyi, mesaj sesleri, dokunma sesi, sessiz saatler (aşağıda) |
| FACTORY RESET | Bütün ayarları, WiFi bilgisini, mesajları, görüşme defterini, hava geçmişini, SSTV resmini ve harita belleğini siler; onay ister. Önce web panelinden defteri (DOWNLOAD ADIF) ve resmi yedekleyin |

### WIFI

Cihaz en çok üç ağı şifreleriyle saklar. Açılışta ve bağlantı kopunca çevreyi tarar ve menzildeki kayıtlı ağa kendiliğinden bağlanır; evden işe gidince şifre girmek gerekmez. Dördüncü ağ eklenince en uzun süredir kullanılmayan silinir.

<table><tr>
<td align="center"><img src="img/manual/wifi-saved.png" width="240" alt="Kayıtlı ağlar"><br>WIFI</td>
<td align="center"><img src="img/manual/wifi-network.png" width="240" alt="Ağ seçenekleri"><br>Ağ seçenekleri</td>
</tr></table>

- **Üst satırlar:** bağlı ağ, sinyal, kanal, IP adresi, MAC adresi ve açılıştan beri kopma sayısı.
- **ADD:** çevredeki ağları listeler. Listenin son satırı **HIDDEN NETWORK**, adını yayınlamayan ağın adını elle yazmak içindir.
- **RECONNECT:** yeniden tarar ve menzildeki en uygun kayıtlı ağa bağlanır.
- **WEB:** web yönetim panelini açar (aşağıda).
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

### WEB SETUP (web yönetim paneli)

Uzun metinleri ekran klavyesi yerine telefondan ya da bilgisayardan girmek ve ayarları yedeklemek için. WIFI sayfasındaki **WEB** düğmesiyle açılır.

<table><tr>
<td align="center"><img src="img/manual/web-setup.png" width="240" alt="WEB SETUP sayfası"><br>Cihazdaki sayfa</td>
<td align="center"><img src="img/manual/web-panel.png" width="200" alt="Tarayıcıdaki panel"><br>Tarayıcıdaki panel</td>
</tr></table>

1. Cihazda HOME > SETTINGS > WIFI > WEB'e dokunun. Ekranda bir adres ve 6 haneli bir PIN görünür.
2. Aynı WiFi ağındaki telefonda ya da bilgisayarda tarayıcıya o adresi yazın, PIN'i girin.
3. Değişiklikleri yapıp **SAVE TO DEVICE**'a basın. Hatalı bir alan varsa hiçbir şey kaydedilmez, sayfa nedenini yazar.

- **Düzenlenebilenler:** konum, çağrı işareti, APRS beacon metinleri, hızlı alıcılar ve hızlı metinler, DMR grupları, kendi röleleriniz, MESH sunucu / kullanıcı adı / kök konu / kanal ve ses ayarları.
- **LOGBOOK:** görüşme ekleme, son görüşmeler, **DOWNLOAD ADIF** (bütün görüşmeler `evboard-log.adi` dosyası olarak), **LAST SSTV PICTURE** (son SSTV resmi, BMP) ve **CLEAR LOGBOOK**. Bunlar SAVE gerektirmez, hemen uygulanır. [LOGBOOK bölümüne](#logbook) bakın.
- **DOWNLOAD BACKUP / RESTORE BACKUP:** ayarları `evboard-backup.json` dosyası olarak indirir ve aynı dosyadan geri yükler.
- **Şifreler** (WiFi, MQTT, DMR) panelde gösterilmez, oradan değiştirilemez ve yedeğe girmez; bunlar yalnızca cihazın klavyesinden girilir.
- **Güvenlik:** panel yalnızca bu sayfa açıkken çalışır; sayfadan çıkınca kapanır. Her açılışta PIN değişir, beş yanlış denemede panel kilitlenir (sayfadan çıkıp yeniden girin). Bağlantı şifresiz HTTP'dir; yalnızca güvendiğiniz kendi ağınızda kullanın, ortak ağlarda açmayın.
- Sayfa açıkken diğer modlar bekler ve ekran kendiliğinden kapanmaz.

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
| ROTATION | Ekran yönü; her dokunuş görüntüyü 90 derece çevirir |
| TOUCH TEST | Dokunmatik ekran denemesi |

- **Ekran kapalıyken** görüntü siyahtır ve çizim durur. Radar ve DMR veri çekmeyi bırakır; APRS ve MESH bağlantıları (kendi modlarında ya da STAY CONNECTED açıksa) sürer, mesajlar toplanır.
- **Açmak için** ekrana dokunun ya da BOOT'a basın. Ekran kapandığı sayfada açılır; bu ilk dokunuş bir düğmeye basmış sayılmaz. Kurulu bir uydu uyarısı çalınca ekran kendiliğinden açılır.
- Klavye ve dokunmatik testi açıkken ekran kapanmaz.
- LED ekran açıkken de çalışır. Mesajı okuyunca yanıp sönme durur.
- **Bu kartta ekranın arka ışığı yazılımla kapatılamaz.** Kapalı ekran karanlıkta hafifçe parlar ve güç tasarrufu sınırlıdır.

### SOUND

HOME > SETTINGS > SOUND. Kartın hoparlör bağlantısına bir hoparlör takılı olmalıdır. Satıra dokununca değer değişir ve yeni ses bir kez çalar.

<table><tr>
<td align="center"><img src="img/manual/sound.png" width="240" alt="Ses ayarları"><br>SOUND</td>
</tr></table>

| Satır | Açıklama |
|---|---|
| VOLUME | 1 - 6, ardından MUTED (sessiz). Bu sayfadaki bütün uyarı seslerini etkiler. DMR dinlemesinin ses düzeyi ayrıdır (DMR sayfasındaki - / + düğmeleri) |
| APRS MESSAGE | Yeni APRS mesajının sesi: OFF / DOUBLE (çift) / SINGLE (tek) / TRIPLE (üçlü) |
| MESH MESSAGE | Yeni MESH mesajının sesi; ikisi kulaktan ayırt edilsin diye ayrı seçilir |
| SATELLITE ALARM | Kurulu geçiş uyarısının sesi: ON / OFF. Kapalıyken uyarı yine ekranı açar |
| EMERGENCY ALARM | APRS ve radar (7500/7600/7700) acil durum alarmı ([APRS bölümüne](#acil-durum-alarmı) bakın): OFF / ON / ON + QUIET HRS |
| KEY CLICK | Her dokunuşta kısa bir tık sesi: OFF / ON |
| QUIET HOURS | Sessiz saatler: OFF / 22:00 - 07:00 / 23:00 - 07:00 / 00:00 - 08:00 (yerel saat) |

- **Sessiz saatlerde** mesaj sesleri ve dokunma sesi çalmaz; LED ve ekrandaki sayılar çalışmayı sürdürür. Kurulu uydu uyarısı yine çalar, çünkü onu siz kurdunuz.
- **Gece acil durum alarmı:** **ON** seçiliyken sessiz saatlerde ses vermez (ekran yine açılır, LED kırmızı yanıp söner, SOS görünür); **ON + QUIET HRS** seçiliyken her saatte çalar.
- **MUTED** bu sayfadaki her şeyi susturur; acil durum alarmı da buna dahildir.
- DMR modunda mesaj sesi çalmaz. Sessiz saatler saate bağlıdır; cihaz saati internetten almadan uygulanmaz.
- 5.0'dan geçişte: "ALL MODES + SOUND" seçili bağlantının sesi korunur (DOUBLE); yalnızca "IN ALL MODES" seçili olan sessiz kalır (OFF).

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
- **Acil durum kodu (sürüm 5.11):** menzildeki bir uçak 7500 (kaçırılma), 7600 (telsiz arızası) ya da 7700 (genel acil durum) yayınlarsa radar onu kırmızı çizer, sol üstte kodu ve çağrı adını yazar, sesli uyarı verir ve LED hızlı kırmızı yanar. Aynı uçak 30 dakikada bir kez öter; uyarı uçağın ayrıntı sayfası açılınca, uçak listeden çıkınca ya da 10 dakika sonra susar. Ayar APRS acil durum alarmıyla ortaktır: SETTINGS > SOUND > EMERGENCY ALARM.
- **AIRPORT WEATHER (MENU, sürüm 5.11):** önce konumunuzun 400 km çevresindeki METAR veren meydanların listesi gelir (sürüm 5.12): ICAO kodu, adı, uzaklığı, rüzgâr, sıcaklık ve uçuş kategorisi; en yakın 20 meydan, 10'arlı iki sayfa (**PAGE**). Meydan listesi günde bir (konum değişince hemen), raporlar sayfa açıkken 10 dakikada bir yenilenir. Bir satıra dokununca o meydanın ayrıntısı açılır; listede olmayan bir meydan için **CODE** ile dört harfli ICAO kodunu girin (ör. EGLL). Ayrıntı sayfası METAR ve TAF'ı gösterir (NOAA Aviation Weather Center, aviationweather.gov); orada **STATION** başka bir kod girmeye, **BACK** listeye dönmeye yarar. Rapor çözülür: rüzgâr (G = hamle), görüş, hava olayı, bulutlar, sıcaklık ve çiy noktası, QNH; sağ üstte uçuş kategorisi (VFR / MVFR / IFR / LIFR, ABD sınırlarına göre). Altta ham TAF, değişim gruplarından bölünmüş olarak. Sayfa açıkken 10 dakikada bir yenilenir; **UPDATE** en çok dakikada bir. Uçuş planlaması için değildir.

<table><tr>
<td align="center"><img src="img/manual/radar-menu.png" width="240" alt="Radar menüsü"><br>MENU</td>
<td align="center"><img src="img/manual/radar-settings.png" width="240" alt="Radar ayarları"><br>RADAR SETTINGS</td>
<td align="center"><img src="img/manual/radar-metar-list.png" width="240" alt="Çevredeki meydanlar"><br>AIRPORT WEATHER</td>
<td align="center"><img src="img/manual/radar-metar.png" width="240" alt="Meydan hava raporu"><br>Meydan ayrıntısı</td>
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

<img src="img/manual/aprs-map.png" width="240" alt="Harita görünümü"><br>Harita görünümü. Harita: © OpenStreetMap katkıcıları.

- **İstasyona dokunmak:** ayrıntı (son duyulma, uzaklık, hız, yorum; hava istasyonlarında sıcaklık, rüzgâr, nem, basınç).
- **Hava grafiği:** hava istasyonunun sayfasında **GRAPH** düğmesi vardır. Cihazın dinlediği süre boyunca (en çok 24 saat) sıcaklığı, basıncı ve rüzgârı (hamleler nokta olarak) gösterir. En çok 8 hava istasyonu için 10 dakikada bir nokta saklanır; yalnızca APRS bağlıyken birikir (STAY CONNECTED başka modlarda da sürdürür). Sürüm 5.17'den beri geçmiş cihazda saklanır, kapanınca silinmez; son 24 saat tutulur. Noktalar yalnızca saat kuruluyken eklenir (internet ya da GPS saati). Dosya ekran uykudayken ya da en geç iki saatte bir yazılır; kapanmadan hemen önceki en çok iki saatlik kısım kaybolabilir. İkiden az nokta varsa sayfada "Collecting data" yazar.

<img src="img/manual/aprs-wx-graph.png" width="240" alt="Hava grafiği"><br>Hava grafiği
- **Harita karoları** bir kez indirilir ve cihazda saklanır. Bellek dolunca cihaz, kendi konumunuzun ve o an baktığınız yerin dışındaki karoları silerek yer açar.

<table><tr>
<td align="center"><img src="img/aprs-station-list.png" width="240" alt="İstasyon listesi"><br>İstasyon listesi</td>
<td align="center"><img src="img/aprs-weather-station.png" width="240" alt="Hava istasyonu"><br>Hava istasyonu</td>
<td align="center"><img src="img/manual/aprs-menu.png" width="240" alt="APRS menüsü"><br>MENU</td>
</tr></table>

### Acil durum alarmı

APRS'te bir istasyon konumunu Mic-E "Emergency" durumuyla gönderirse (el telsizlerindeki acil durum seçeneği) cihaz uyarı verir: ekran kapalıysa açılır, LED hızlı kırmızı yanıp söner, hoparlörden dört ton çalar; ana menüde APRS kutusunda ve sayfaların sol üst köşesinde **SOS** ve çağrı işareti görünür, harita durum satırı kırmızıya döner. İstasyonun sayfasını açınca ya da 10 dakika sonra uyarı susar; aynı istasyon için yarım saat içinde yeniden çalmaz.

<img src="img/manual/aprs-emergency.png" width="240" alt="Acil durum bildiren istasyon">

- Yalnızca haritanın kapsadığı bölgedeki istasyonlar duyulur.
- Deneme amaçlı gönderilen paketler de alarmı çaldırır. Kapatmak ya da sessiz saatlerde çalıp çalmayacağını seçmek için: HOME > SETTINGS > SOUND > EMERGENCY ALARM.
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
| CLEAR MAP CACHE | Yalnızca saklanan harita karolarını siler; defter, mesajlar, hava geçmişi ve SSTV resmi korunur (5.18.1). Dosya bölümü açılamıyorsa "STORAGE ERROR" yazar ve hiçbir şey silinmez (5.19.1); bölümü yalnızca FACTORY RESET biçimlendirir. Doluluk oranını gösterir; ikinci dokunuş onaylar |
| STAY CONNECTED | APRS bağlantısını başka modlarda da açık tutar (OFF / IN ALL MODES); ayrıntısı [MESH bölümünde](#8b-mesh-meshtastic) |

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

BrandMeister ağında, seçtiğiniz konuşma gruplarında o an kimin konuştuğunu ve son konuşmaları gösterir. LISTEN ile görüşmeler hoparlörden dinlenir (aşağıda).

<table><tr>
<td align="center"><img src="img/manual/dmr.png" width="240" alt="DMR izleme"><br>DMR izleme</td>
<td align="center"><img src="img/manual/dmr-settings.png" width="240" alt="DMR ayarları"><br>GROUPS</td>
</tr></table>

- **Üst kutu (sürüm 5.13):** dinlenen konuşma grubu (ör. TG 28642) ve yalnızca o grupta konuşan: çağrı işareti, adı, ülkesi, konuşma süresi. Kimse konuşmuyorsa o grupta son konuşan ve saati.
- **Liste:** izlenen bütün gruplardaki son 35 konuşma; dinlenen grubun satırları beyaz (konuşuyorsa sarı), diğerleri yeşil. CC sütunu ülke kodudur; DMR numarasının başındaki ülke kodundan bulunur.
- **Grup seçme:** listede bir satıra dokununca o satırın grubu dinlenmeye başlar (seçim saklanır). Ses her zaman tek gruptan gelir; iki grubun sesi karışmaz.
- **Sayfa değiştirme:** listenin üstündeki **<** ve **>** düğmeleri.
- **GROUPS:** listede hangi grupların görüneceği. TURKEY (286…) açıkken 286 ile başlayan bütün gruplar izlenir; ayrıca beş grup numarası girilebilir.
- **LISTEN** dinlenen grubun sesini hoparlörden çalar. Cihaz BrandMeister'a DMR numaranız ve hotspot şifrenizle (GROUPS > ACCOUNT) girer; ses DMR'ın kendi kodeğiyle (AMBE+2) gelir ve cihazda yazılımla çözülür. **VOL- / VOL+** ses düzeyini ayarlar.
- Çözücü açık kaynaklıdır (OpenDMR / mbelib-neo) ve telsize göre biraz daha metalik duyulur. Cihaz yalnızca dinler, yayın yapmaz.
- Her konuşmanın sonunda seri monitörde çözmenin ne kadar sürdüğü yazar (`DMR ses: konusma cozuldu ...`); paket başına 60 ms'nin altında kalmalıdır. Kart yetişemezse sayfada "decoding too slow" yazar.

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
- **STAY CONNECTED (arka planda bağlı kal):** MESH SETTINGS ve APRS SETTINGS altında ayrı ayrı bulunur, varsayılan **OFF**. Kapalıyken moddan çıkınca bağlantı kapanır ve o sırada gelen mesajlar kaçar. Satıra dokununca OFF ile IN ALL MODES arasında değişir. Yeni mesajın sesi HOME > SETTINGS > SOUND altında seçilir. **IN ALL MODES** seçilince bağlantı DMR dahil bütün modlarda ve ekran kapalıyken de açık kalır; mesajlar toplanır, APRS beacon ve MESH konum yayını sürer. Yalnızca DMR modunda iç bellek azalırsa DMR modundan çıkana kadar bekletilir (seri monitörde yazar). Yeni mesaj gelince ana menüde ilgili kutuda "2 NEW" gibi bir sayı, diğer sayfalarda sol üst köşede "APRS 2" / "MESH 2" görünür. Bağlantı açık ve yeni mesaj yokken ana menüde "ON" yazar.

<img src="img/manual/home-new-messages.png" width="240" alt="Ana menüde yeni mesaj sayısı">

- **PACKET LOG (paket günlüğü):** MENU > PACKET LOG, ağdan gelen son 60 paketi yeniden eskiye listeler: gönderen, alıcı, paket türü (TEXT, POSITION, NODE INFO, TELEMETRY, ENCRYPTED...) ve varsa paketi duyan geçitteki sinyal (dB). Ağın canlı olup olmadığını görmek için kullanışlıdır.

<img src="img/manual/mesh-packets.png" width="240" alt="Paket günlüğü">

- **Mesajlar saklanır:** son 40 mesaj ve 80 düğüm cihazın dosya belleğine yazılır, cihaz kapanıp açılınca geri gelir. Yazma işlemi sayfa değiştirirken yapılır (en sık dakikada bir); aynı sayfada beklerseniz 10 dakikada bir ekran kısa süre yeniden çizilerek kaydedilir. Son dakikalarda gelen mesajlar ani güç kesilmesinde kaybolabilir. FACTORY RESET bu kaydı da siler; CLEAR MAP CACHE 5.18.1'den beri silmez.
- **Gönderme nasıl çalışır:** cihaz ağda çağrı işaretinizle sanal bir düğüm olarak görünür. Mesaj MQTT sunucusuna gider; radyoya çıkması, bir geçit düğümünün onu aktarmasına bağlıdır. Göndermek için kanal adı (MESH SETTINGS > CHANNEL) ağdakiyle aynı olmalıdır.
- Yalnızca MQTT'ye aktarılan trafik görünür; şifreli kanalların içeriği okunamaz.

## 9. HAM RADIO

HOME > HAM RADIO. Dokuz kutu: dört sayfa, araçlar menüsü (TOOLS), görüşme defteri (LOGBOOK), POTA spotları, acil durum frekansları (EMERGENCY) ve DX CLUSTER. İstasyon saatinin HOME ekranında kendi kutusu vardır.

<table><tr>
<td align="center"><img src="img/manual/ham-menu.png" width="240" alt="HAM RADIO menüsü"><br>HAM RADIO</td>
</tr></table>

### CLOCK

HOME > CLOCK ile açılır; BACK ile HOME ekranına dönülür.

UTC ve yerel saat, çağrı işareti, Maidenhead locator, gün doğumu ve batımı, gece-gündüz çizgili dünya haritası. Haritada sarı nokta güneşin tam tepede olduğu yer, artı işareti sizin konumunuzdur.

### BEACONS

18 NCDXF/IARU işaret istasyonu, her birinin size uzaklığı ve yönü. Her istasyon beş bantta (14.100, 18.110, 21.150, 24.930, 28.200 MHz) sırayla 10'ar saniye yayın yapar; o an yayında olanlar sarı satırda, bandıyla birlikte gösterilir. Çizelge UTC saatine bağlıdır; bir istasyonun gerçekten yayında olup olmadığını cihaz bilemez.

<table><tr>
<td align="center"><img src="img/manual/ham-clock.png" width="240" alt="İstasyon saati"><br>STATION CLOCK</td>
<td align="center"><img src="img/manual/ham-beacons.png" width="240" alt="İşaret istasyonları"><br>BEACONS</td>
</tr></table>

### BAND PLAN

15 bandın planı:

- **2200 m – 10 m ve 6 m:** IARU Bölge 1 planı. Kaynaklar: IARU R1 HF Band Plan (2020) ve IARU R1 VHF Handbook v10.03 (50 MHz). Bunlar tavsiyedir; ne kullanabileceğinizi BTK tahsisleri ve lisans sınıfınız belirler.
- **2 m ve 70 cm:** Türkiye VHF (144–146 MHz) ve UHF (430–440 MHz) planı, kanallarıyla. Kaynak: TA3UFS Fırat Soygül'ün [Türkiye Amatör Radyo Bandı Planı](https://github.com/firatsoygul/TurkiyeAmatorRadyoBandiPlani) (v2024.02.28). Bağlayıcı olan yürürlükteki mevzuattır.

Kullanım:

- Üstteki < > bir önceki ya da sonraki banda geçer. Ortadaki bant adına dokununca 15 bandın düğmeleri açılır; birine dokunarak doğrudan o banda gidilir.
- HF bölümlerinde CW, dar dijital modlar, SSB, işaret vericiler ayrı renklerle gösterilir. Ayrıntıda o aralıktaki bilinen frekanslar listelenir: QRP merkezleri, FT8, dijital ses, SSTV, acil durum merkezleri (örneğin 3.760 ve 7.110 MHz Bölge 1, 14.300 MHz küresel).
- Renkli çubuğa ya da listedeki bir satıra dokununca o bölümün ayrıntısı açılır: kullanım, modlar, en çok bant genişliği, güç sınırları.
- 2 m ve 70 cm'de röle bölümlerinde kanallar dinleme ve gönderme frekansıyla, simplex bölümlerinde kanallar ve çağrı frekansları listelenir.

<table><tr>
<td align="center"><img src="img/manual/ham-band-plan.png" width="240" alt="Bant planı"><br>BAND PLAN</td>
<td align="center"><img src="img/manual/ham-band-segment.png" width="240" alt="Bölüm ayrıntısı"><br>Röle çıkış kanalları</td>
</tr><tr>
<td align="center"><img src="img/manual/ham-band-pick.png" width="240" alt="Bant seçici"><br>Bant seçici</td>
<td align="center"><img src="img/manual/ham-band-80m.png" width="240" alt="80 m"><br>80 m (IARU Bölge 1)</td>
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
- **PATH** (ayrıntı sayfasında): bulunduğunuz yerle röle arasındaki arazi profili ve görüş hattı. Aşağıya bakın.
- **`~` işaretli uzaklık:** listede o rölenin konumu yoktur; uzaklık il merkezine göredir.
- **ADD:** ad, dinleme frekansı ve ton sorulur. Gönderme frekansı standart kaymadan hesaplanır (VHF −0,6 MHz, UHF −7,6 MHz). Eklediğiniz röle mavi görünür, liste güncellense de kalır; ayrıntı sayfasındaki DELETE ile silinir.

**Harita:** haritaya dokununca o bölge büyür ve il adları yazılır. Büyük görünümde ile dokununca yalnızca o ilin röleleri listelenir; kenara dokunmak haritayı kaydırır, ZOOM OUT bütün haritaya döner. Listede il süzgeci açıkken BACK önce süzgeci kaldırır.

<table><tr>
<td align="center"><img src="img/manual/rpt-map.png" width="240" alt="Röle haritası"><br>Harita</td>
<td align="center"><img src="img/manual/rpt-map-zoom.png" width="240" alt="Yakın görünüm"><br>Yakın görünüm</td>
</tr></table>

Röle bilgisi gönüllülerin tuttuğu listelerden derlenmiştir ve sahada doğrulanmamıştır; kullanmadan önce havada deneyin.

**PATH (görüş hattı):** konum ayarınızdaki yerle röle arasındaki 100 noktanın yüksekliği indirilir ve profil çizilir.

- Sarı çizgi iki anten arasındaki görüş hattıdır. Mavi kesikli çizgi 1. Fresnel bölgesinin %60'ının alt sınırıdır. Dünyanın eğriliği standart kırılmayla (k = 4/3) eklenir.
- Sonuç üç türlüdür: **CLEAR LINE OF SIGHT** (açık), **LINE OF SIGHT, FRESNEL ZONE CUT** (görüş var ama sinyal zayıflayabilir), **BLOCKED BY TERRAIN** (arazi engelliyor; kırmızı çizgi en kötü noktayı gösterir).
- **MY ANT** ve **RPT ANT** anten yüksekliğini (yerden) değiştirir: sizinki 1,5 / 2 / 5 / 10 / 20 m, rölenin 5 / 10 / 15 / 30 / 50 m. Rölenin direk yüksekliği listede olmadığı için seçtiğiniz değer varsayılır. Seçimler saklanır.
- Arazi verisi: Copernicus DEM GLO-90 (90 m), [Open-Meteo](https://open-meteo.com) yükseklik servisi üzerinden (CC BY 4.0). Ağaçlar ve binalar modelde yoktur; sonuç kaba bir yol göstericidir. Konumu "town centre" olarak işaretli rölelerde daha da kabadır.
- Profil bir kez indirilir; aynı röleye aynı konumdan yeniden bakınca yeniden indirilmez.

<table><tr>
<td align="center"><img src="img/manual/rpt-path.png" width="240" alt="Görüş hattı açık"><br>Açık görüş hattı</td>
<td align="center"><img src="img/manual/rpt-path-blocked.png" width="240" alt="Arazi engelli"><br>Arazi engelli (simülasyon)</td>
</tr></table>

### PROPAGATION

Güneş akısı (10,7 cm), gezegensel K indisi ve son üç günlük grafiği, güneş rüzgârı hızı ve manyetik alan (Bz, Bt). Veri NOAA SWPC'den gelir, sayfa açıkken 30 dakikada bir yenilenir. Alttaki düğmeler: UPDATE, OPENINGS, AURORA, BACK. Alttaki yorum satırları bu göstergelere dayanan genel kurallardır, tahmin değildir.

**OPENINGS** düğmesi VHF/UHF açılışlarını gösterir (sürüm 5.10). Kaynak, TA3HX'in [APRS-Agent](https://aprsagent.com) servisidir; servis, bir igate'in 144.800'de bir istasyonu kendi geçmişine göre olağandışı uzaktan doğrudan duyduğu yolları (tropo, sporadik-E) yayınlar. Her olayda ne zaman olduğu, servisin otomatik yorumu (ör. tropo/medium), olayın size uzaklığı ve yönü (ör. 637 km SSE), yakınındaki il ve Maidenhead karesi, sonra yollar yazar: gönderen istasyon > onu duyan igate, mesafe ve yanında ikisinin ülkesi (ör. Turkey > Cyprus). Aynı yol tekrar tekrar bildirildiyse bir kez gösterilir. Evinizin karesi okunur; kare sınırına yakınsanız komşu kare de. **ALERT** (OFF / 300 / 1000 / ANY): bu uzaklık içinde yeni bir açılış bildirilince sesli uyarı (sessiz saatlere uyar; aynı yol 7 gün içinde bir daha ötmez). Uyarı açıkken akış 30 dakikada bir okunur, kapalıyken yalnızca sayfa açıkken. Son üç saatte yakın bir açılış varsa HAM RADIO'daki PROPAGATION kutusunda sarı "VHF OPENING NOW" yazar. Akışın kullanımı için TA3HX'ten izin alınmıştır.

<table><tr>
<td align="center"><img src="img/manual/ham-propagation.png" width="240" alt="Yayılım"><br>PROPAGATION</td>
<td align="center"><img src="img/manual/ham-openings.png" width="240" alt="Açılışlar"><br>OPENINGS</td>
</tr></table>

**AURORA** düğmesi (sürüm 5.17) aurora durumunu gösterir. Veri NOAA SWPC'nin dakikalık Kp tahminidir; sayfa açıkken 10 dakikada bir yenilenir.

- **OVAL REACHES:** aurora ovalinin ekvatora en yakın kenarı, jeomanyetik enlem olarak. NOAA G ölçeğinden alınır: Kp 5'te yaklaşık 60°, Kp 7'de 50°, Kp 9'da 40°.
- Şeritte yeşil oval, sarı VHF aurora bölgesidir (ovalin yaklaşık 1100 km güneyine kadar); beyaz üçgen sizin jeomanyetik enleminiz. Türkiye yaklaşık 35–39° jeomanyetiktedir.
- Sonuç: **NO AURORA AT YOUR LATITUDE**, **VHF AURORA POSSIBLE** (6 m ve 2 m'de anten kuzeye, CW ya da SSB; sinyaller hışırtılı ve pürüzlü gelir) ya da **AURORA MAY BE VISIBLE** (karanlık bir yerden kuzeye bakın).
- Altta, bulunduğunuz yerde VHF aurora ve görülebilir aurora için gereken Kp yazar. Türkiye'de VHF aurora için Kp 7–8, görmek için Kp 9 ve üstü gerekir; bu da yalnızca çok büyük fırtınalarda olur.
- **ALERT** (OFF / VHF / SEEN): düzey bu sınıra ulaşınca sesli uyarı (sessiz saatlere uyar, en çok üç saatte bir). Uyarı açıkken Kp arka planda 15 dakikada bir okunur.
- Kaba bir yol göstericidir, tahmin değildir.

<table><tr>
<td align="center"><img src="img/manual/ham-aurora.png" width="240" alt="Aurora"><br>AURORA</td>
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
- **PREFIX LOOKUP:** bir çağrı işareti ya da yalnızca önek yazınca hangi ülkeye ait olduğunu ve önek bloğunu gösterir (ör. TA1ABC: Turkey, blok TA - TC). SSID ve /P, /MM gibi ekler dikkate alınmaz; DL/TA1ABC, DL olarak okunur. Tablo ITU çağrı işareti dizilerinden ve amatörlerin ayrı saydığı bazı bölgelerden (İskoçya, Kanarya Adaları, Hawaii, Asya Rusyası ve benzerleri) oluşur. Bir kılavuzdur: özel etkinlik çağrı işaretlerini ve DXCC istisnalarını kapsamaz.
- **MORSE:** çalıştırıcı, kodlayıcı ve çözücü tek sayfadadır; sesler için hoparlör gerekir. SPEED (10 - 25 WPM) ve TONE (500 - 800 Hz) çalınan her şey için geçerlidir. Ses düzeyi HOME > SETTINGS > SOUND altındakidir; MUTED seçiliyse ses çıkmaz.
  - **Çalıştırıcı:** PRACTICE ile içerik seçilir (harfler, rakamlar, ikisi birlikte, çağrı işaretleri, kısaltmalar ve Q kodları). **NEW** yeni bir rastgele metin çalar ve soru işaretleri gösterir; duyduğunuzu yazın, sonra **SHOW** ile metni ve nokta-çizgi karşılığını görün. **REPEAT** aynı metni yeniden çalar.
  - **ENCODER: PLAY A TEXT (kodlayıcı):** en çok 60 karakter yazın (harf, rakam ve / ? . , =); metin Mors olarak çalınır ve nokta-çizgi karşılığıyla gösterilir. REPEAT yeniden çalar.
  - **DECODER: MICROPHONE (çözücü):** kart üzerindeki mikrofonla dinler ve duyduğunu yazar. Kartı telsizin hoparlörüne yakın tutun. Yaklaşık 350 - 1750 Hz arasındaki tonları 8 - 40 WPM hızlarında izler; hızı kendisi öğrenir, bu yüzden ilk harfler yanlış çıkabilir. Çubuk ton düzeyini gösterir ve ton duyulurken sarıya döner; sağdaki sayı kestirilen hızdır. **GAIN** mikrofon kazancını değiştirir (18 / 24 / 30 / 36 dB): çubuk neredeyse hiç oynamıyorsa artırın, sessiz odada sürekli sarı kalıyorsa azaltın. **TEST** hoparlörden CQ TEST çalar; böylece bütün zinciri deneyebilirsiniz. **CLEAR** metni siler. `*` tanınmayan karakteri gösterir. Elle gönderilen düzensiz Mors, konuşma ve aynı frekanstaki gürültü doğruluğu düşürür.
- **DTMF (sürüm 5.11):** 16 tuşlu DTMF takımı (0-9, * #, A-D). Bir tuşa dokununca iki tonu hoparlörden 150 ms çalınır ve SENT satırına yazılır; röle ya da EchoLink komutu göndermek için telsizin mikrofonuna tutun. Mikrofon aynı anda dinler: duyduğu tuşlar HEARD satırına yazılır (en az 50 ms süren tonlar). Çubuk satır tonunun düzeyidir. **GAIN** mikrofon kazancı (Mors çözücüyle ortak), **CLEAR** iki satırı siler.

<table><tr>
<td align="center"><img src="img/manual/ham-dtmf.png" width="240" alt="DTMF"><br>DTMF</td>
<td align="center"><img src="img/manual/ham-tools.png" width="240" alt="Araçlar"><br>TOOLS</td>
</tr></table>

**SSTV (sürüm 5.18, gönderme ve galeri 5.19):** üç sekme vardır: RECEIVE, GALLERY, SEND.

*RECEIVE* — yavaş taramalı TV resimlerini kartın mikrofonundan çözer. Telsizin hoparlörünü kartın mikrofonuna yakın tutun.

- Mod, resmin başındaki VIS kodundan kendiliğinden anlaşılır: Martin M1/M2, Scottie S1/S2/DX, Robot 36/72, PD 90/120/180. ISS'ten gelen resimler genellikle PD 120, PD 180 ya da Robot 36'dır.
- Resim geldikçe satır satır çizilir. Her satırdaki eşzaman darbesi izlendiği için ses kartlarının hız farkından gelen eğiklik kendiliğinden düzelir.
- Alttaki gösterge o anki ses frekansıdır (1100–2300 Hz; 1200 eşzaman, 1500 siyah, 2300 beyaz).
- Biten (ya da sinyal kesilip yarıda kalan) resim galeriye "alınan" olarak eklenir.
- **GAIN** mikrofon kazancı (Mors ve DTMF ile ortak), **RESTART** yarıdaki resmi bırakıp yeni bir resim bekler.
- Alıcı yalnızca RECEIVE sekmesi açıkken dinler.

*GALLERY* — alınan (yeşil çerçeve) ve gönderilecek (sarı çerçeve) resimler, en yeni önce, sayfada 12 tane. En çok 12 alınan ve 12 gönderilecek resim saklanır; dolunca o türün en eskisi silinir. Bir resme dokununca büyük görünür: mod, saat, kaç kez gönderildiği. **SEND** resmi SEND sekmesine götürür, **DELETE** (iki dokunuş) siler.

*SEND* — seçilen resmi kartın ses çıkışından SSTV olarak çalar; telsiz VOX ile yayına girer (ya da PTT'ye siz basarsınız; kart PTT'ye basamaz).

- **MODE:** Robot 36, Martin M1, Martin M2, Scottie S1, Scottie S2, PD 120, PD 180. Altta süresi yazar.
- **SPEAKER / CABLE:** SPEAKER, kartın hoparlörünü telsizin mikrofonuna tutmak içindir. CABLE, kartın ses çıkışından telsizin mikrofon girişine kablo içindir: ses çok kısık çıkar; telsize göre araya bir zayıflatıcı gerekebilir.
- **LEVEL 1–5:** çıkış düzeyi. Telsizin sapması (deviation) aşırı olmayacak, VOX'u da açacak en düşük düzeyi deneyerek bulun.
- **ID ON / OFF:** resmin altına çağrı işaretiniz ve lokatörünüz yazılır. Kimlik bildirimi için açık tutun.
- **PICTURE:** CQ CARD (çağrı işareti, lokatör, tarih), TEST BARS ve galeriden seçilen resim arasında geçer.
- **START:** 3 saniye geri sayım (telsizin VOX'u ve sizin hazırlığınız için), sonra önce VOX'u açan kısa tonlar, VIS ve resim gelir. Gönderirken üst satırda kalan süre görünür. **STOP** gönderimi keser. SSTV sayfalarından çıkmak da gönderimi durdurur.
- Gönderilen galeri resmi "sent N" olarak işaretlenir.

*Web paneli* — HOME > SETTINGS > WIFI > WEB açıkken tarayıcıda **SSTV PICTURES** bölümü vardır:

- Alınan ve gönderilecek resimler küçük resimleriyle listelenir. **BMP** indirir, **DEL** siler.
- **UPLOAD PICTURE:** telefondan ya da bilgisayardan bir resim seçin. Tarayıcı onu 320×256'ya kırpıp küçültür ve karta yükler; galeride "gönderilecek" olarak görünür.
- **SEND** (ya da SEND CQ CARD / SEND TEST BARS) bir gönderim isteği bırakır; seçilen mod da ayarlanır. Gönderim kendiliğinden başlamaz: cihazda HAM TOOLS > SSTV > SEND sayfasında resmin üstünde "REQUEST FROM THE WEB PANEL" yazar ve **START** ile başlar. VOX açıkken uzaktan yanlışlıkla yayına girilmesin diye böyledir.
- LOGBOOK bölümündeki **LAST SSTV PICTURE** en son alınan resmi indirir.

<table><tr>
<td align="center"><img src="img/manual/ham-sstv.png" width="240" alt="SSTV"><br>RECEIVE (simülasyon: Martin M1)</td>
<td align="center"><img src="img/manual/ham-sstv-gallery.png" width="240" alt="Galeri"><br>GALLERY</td>
<td align="center"><img src="img/manual/ham-sstv-send.png" width="240" alt="Gönderme"><br>SEND (gönderiyor)</td>
</tr></table>

<table><tr>
<td align="center"><img src="img/manual/ham-prefix.png" width="240" alt="Önekten ülke"><br>PREFIX LOOKUP</td>
<td align="center"><img src="img/manual/ham-morse.png" width="240" alt="Mors"><br>MORSE</td>
<td align="center"><img src="img/manual/ham-cw-decoder.png" width="240" alt="Mors çözücü"><br>MORSE DECODER</td>
</tr></table>

<table><tr>
<td align="center"><img src="img/manual/ham-phonetic.png" width="240" alt="Fonetik alfabe"><br>PHONETIC ALPHABET</td>
<td align="center"><img src="img/manual/ham-qcodes.png" width="240" alt="Q kodları"><br>Q CODES</td>
<td align="center"><img src="img/manual/ham-rst.png" width="240" alt="RST"><br>RST REPORT</td>
</tr></table>

### LOGBOOK

Görüşmeleriniz (QSO) için küçük bir defter: en çok 500 kayıt, cihazda saklanır.

<table><tr>
<td align="center"><img src="img/manual/log-list.png" width="240" alt="Defter"><br>LOGBOOK</td>
<td align="center"><img src="img/manual/log-contact.png" width="240" alt="Bir görüşme"><br>CONTACT</td>
</tr></table>

1. Görüşmeden sonra **NEW** düğmesine dokunup karşı istasyonun çağrı işaretini yazın.
2. Kayıt o anki saatle (UTC) hemen saklanır. Frekans ve mod bir önceki kayıttan alınır; raporlar 59 olarak başlar (CW ve RTTY'de 599).
3. CONTACT sayfasında farklı olanı düzeltin: FREQUENCY, MODE (her dokunuşta FM, SSB, CW, AM, DMR, C4FM, DSTAR, FT8, FT4, RTTY sırasıyla değişir), REPORT SENT (verilen rapor), REPORT RECEIVED (alınan rapor), NOTE.

- CONTACT sayfasında satırların altında çağrı işaretinin ülkesi görünür (PREFIX LOOKUP tablosundan).
- Liste en yeni görüşmeyle başlar; **<** ve **>** sayfa çevirir, satıra dokunmak görüşmeyi açar.
- **DELETE** 4 saniye içinde ikinci bir dokunuş ister.
- Görüşmenin saati düzenlenemez. Cihaz henüz saati almadıysa (açıldığından beri internet yoksa) kayıt saatsiz saklanır.
- **Defteri dışarı almak:** HOME > SETTINGS > WIFI > WEB, ardından tarayıcıda **DOWNLOAD ADIF**. Dosya, ADIF kabul eden log programlarına ve servislerine aktarılabilir. İçinde çağrı işareti, tarih, saat, bant, frekans, mod, raporlar, yorum olarak not, kendi çağrı işaretiniz ve görüşme anındaki konumunuz bulunur (MY_GRIDSQUARE, MY_LAT, MY_LON). Konum GPS'te konum varsa ondan, yoksa konum ayarından alınır; görüşme sayfasında altta "from KN70vp (GPS)" gibi yazar. 5.16'dan önceki kayıtlarda konum saklanmadığı için yalnızca bugünkü lokatör yazılır.
- Defter dolunca (500) yeni kayıt alınmaz; ADIF dosyasını indirip web sayfasındaki CLEAR LOGBOOK ile boşaltın.
- ADIF dosyası cihaza geri yüklenemez; defter ayar yedeğine de girmez.

### EMERGENCY

HOME > HAM RADIO > EMERGENCY. Başvuru için afet ve acil sağlık telsiz frekansları.

<table><tr>
<td align="center"><img src="img/manual/ham-emergency.png" width="240" alt="Acil durum frekansları"><br>EMERGENCY</td>
</tr></table>

- **Geniş alan kaplama sistemi, link:** 435,125 / 440,125 ve 435,150 / 440,150 MHz.
- **Afet durumunda tüm kurumların kullanacağı VHF:** gönderme 147,875, alma 147,375, simpleks 147,875 MHz.
- **Acil sağlık sistemi VHF:** 168,000 ile 168,850 MHz arasında beş kanal ve tonları.
- Kaynak: T.C. Sağlık Bakanlığı (bakanlık sunumundaki tablo). Gönderme ve alma kurum telsizinin gözünden yazılmıştır; TON sütunu kaynaktaki gibidir.
- Bunlar amatör frekansları değildir. Dinlemek için kullanın; bu frekanslarda yayın yapmak kurumun iznini gerektirir. Güvenmeden önce kaynaktaki değişiklikleri kontrol edin.

### DX CLUSTER

HOME > HAM RADIO > DX CLUSTER. Bir DX kümesinden canlı spotlar: kim, hangi frekansta, kimden duyulmuş. En yeni üstte.

- Bağlanmak için SETTINGS'te çağrı işaretinizin girili olması gerekir; kümeye o çağrı işaretiyle girilir. Sayfa yalnızca okur, spot göndermez.
- Varsayılan küme `dxmaps.com:7300`. Kayıtsız kullanıcılar okuyabilir. **HOST** ile başka bir küme yazılabilir (`host:port`); boş bırakılırsa varsayılana döner.
- **RBN ON / OFF:** Reverse Beacon Network skimmer spotları (CW, RTTY, FT8 kod çözücülerin otomatik duydukları). Küme bunları `set/skimmer` komutuyla yollar; RBN sunucusuna doğrudan bağlanılmaz. RBN satırları daha soluk ve "RBN" işaretlidir. Aynı istasyon 1 kHz içinde yeniden duyulursa yeni satır açılmaz, eskisi güncellenir.
- **BANDS:** bant süzgeci (2200 m … 6 m, 2 m, 70 cm). **MODES:** CW / PHONE / DIGI. Mod önce yorumdaki sözcükten (FT8, CW, SSB…), yoksa bant planındaki bölümden anlaşılır.
- Satırın solundaki renk, frekansın bant planındaki bölümüdür (BAND PLAN ile aynı renkler). Frekanslar kHz, saatler UTC.
- **Satıra dokunmak:** ayrıntı. Ülke (önek tablosundan), frekans, bant ve mod, bant planı bölümü, yorum, spotu gönderen ve ülkesi, kaç kez duyulduğu. **LOG QSO** çağrıyı, frekansı ve modu deftere yazar.
- Bağlantı yalnızca bu sayfalar açıkken durur. Kopar ya da kurulamazsa 30 saniye sonra yeniden denenir.

<table><tr>
<td align="center"><img src="img/manual/dxc-list.png" width="240" alt="DX CLUSTER"><br>Spot listesi</td>
<td align="center"><img src="img/manual/dxc-spot.png" width="240" alt="Spot ayrıntısı"><br>Ayrıntı</td>
</tr></table>

## 9b. POTA

HOME > HAM RADIO > POTA. Şu anda bir parktan yayında olanları gösterir (Parks on the Air); en yeni spot üsttedir.

<table><tr>
<td align="center"><img src="img/manual/pota-list.png" width="240" alt="POTA spotları"><br>POTA SPOTS</td>
<td align="center"><img src="img/manual/pota-spot.png" width="240" alt="Bir spot"><br>Bir spot</td>
</tr></table>

- Her satırda frekans, mod, aktivatör ve bölge; altında park kodu ve adı, spotun yaşı ve konumunuza uzaklığı.
- **FILTER** sırayla ALL, NEAR (3000 km içinde), CW, SSB (bütün fonik modlar) ve DIGI süzgeçlerini seçer; düğmede seçili olan yazar. `<` ve `>` sayfa çevirir.
- Satıra dokunmak spotu açar: çağrı işaretinin ülkesi, park, lokatör, uzaklık ve yön, spotu giren istasyon ve yorum.
- **LOG IT** görüşmeyi deftere yazar: aktivatörün çağrı işareti, frekans, mod ve not olarak park kodu. Raporları defterde düzeltin.
- Yorumunda QRT geçen (aktivatörün bıraktığı) spotlar gösterilmez.
- Liste pota.app'ten gelir ve yalnızca bu sayfa açıkken, 3 dakikada bir indirilir (DATA SAVER ağında 10 dakikada bir). Bir indirme 40 kB ya da daha fazladır. WiFi ve saat gerekir.
- Park adları yalın Latin harfleriyle gösterilir; başka harfler atılır.

## 9c. GPS

HOME > GPS. Karta doğrudan bir GPS modülü bağlanabilir ve konumu cihazın konumu olarak kullanılabilir.

<table><tr>
<td align="center"><img src="img/manual/gps-fix.png" width="240" alt="GPS"><br>GPS</td>
</tr></table>

**Bağlantı** (BOOT düğmesinin yanındaki J5 bağlantısı; 3,3 V seri çıkışlı bir modül, ör. NEO-6M / NEO-7M / NEO-M8N; yaygın NEO-6M kartı gibi regülatörlü kartlar 5V ile beslenir):

| GPS modülü | J5 ucu |
|---|---|
| VCC | 5V (modülde regülatör yoksa 3V3) |
| GND | GND |
| TX | IO19 |
| RX | bağlanmaz |

- IO19 kartın boşta kalan tek ucudur: ikinci USB girişinin (**USB** yazan) veri hattıdır. Kartı **UART** yazan girişten besleyin ve programlayın; alıcı açıkken USB girişine bir şey takmayın.
- **RECEIVER** IO19'daki seri girişi açar ya da kapatır (başlangıçta kapalıdır; ayar saklanır).
- **Hız:** kendiliğinden bulunur. Cihaz son çalışan hızla başlar; veri okunamıyorsa sırayla 9600, 38400, 115200, 4800, 19200 ve 57600 baud dener (FINDING THE SPEED). RECEIVER satırında kullanılan hız yazar.
- **Modülü denetlemek:** seri monitöre (115200) yalnızca olaylar yazılır: alıcının açılması, hızın bulunması, saatin ve konumun kurulması. Kablo sorunu ararken koddaki `GPS_SERIAL_LOG` değerini `true` yapın: GPS sayfası açıkken gelen her cümle `NMEA` ile, okunamayanlar `NMEA ??` ile, hız ararken gelen ham baytlar da onaltılık olarak yazılır.
- **STATUS:** NO DATA (veri gelmiyor: bağlantıyı kontrol edin, modülün TX ucu IO19'a gider), uydu sayısıyla SEARCHING ya da FIX. Açık havada ilk konum birkaç dakika sürebilir; kapalı yerde hiç konum alınamayabilir.
- Konum alınınca sayfada konum, lokatör, yükseklik, hız, yön ve GPS saati görünür.
- **MY LOCATION FROM GPS** (OFF / AUTO):
  - **AUTO**'ya geçince o anki konum hemen cihazın konumu olur ("GPS" adıyla) ve saklanır. Radar, uzaklıklar, uydu geçişleri, röle görüş hattı ve lokatör bunu kullanır.
  - AUTO açıkken GPS konumu ayardaki yerden 500 m'den çok uzaklaşırsa konum ayarı kendiliğinden yenilenir (en çok 30 saniyede bir). Bu yenilemeler flaşa yazılmaz, çünkü yazım ekranı titretir; açılışta GPS konumu yeniden bulur.
  - **OFF**'ta konum elle girildiği gibi kalır. Tek seferlik kopya için AUTO'ya alıp yeniden OFF yapın.
- **Saat:** WiFi yokken ya da internet saati alınamadığında cihaz saati GPS'ten kurulur: saat hiç kurulmamışsa ya da 2 saniyeden çok kaymışsa (en çok dakikada bir). UTC TIME satırının sonunda saati kimin kurduğu yazar: GPS ya da NTP (internet). İstasyon saati, defter ve uydu geçişleri bu saati kullanır.
- **SKY:** gökyüzü haritası. Dış çember ufuk, içtekiler 30° ve 60° yükseklik, kuzey yukarıda. Yeşil uydular konumda kullanılanlar, sarılar duyulanlar, halkalar görünen ama duyulmayanlar. Sağda sinyal gücü (SNR, dB-Hz; 35 ve üstü iyi). Antenin yerini seçerken işe yarar. NEO-6M yalnızca GPS uydularını verir; GLONASS ya da Galileo veren modüllerde onlar da R, E harfleriyle görünür.

<table><tr>
<td align="center"><img src="img/manual/gps-sky.png" width="240" alt="GPS SKY"><br>SKY (simülasyon verisi)</td>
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
