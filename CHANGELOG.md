# Sürüm geçmişi

Yeni sürümler üstte. Sürüm numarası cihazda MENU ekranının altında yazar.

## 3.7
- Uydu geçiş hesabı hızlandı: uydu ufkun çok altındayken daha büyük adımlarla aranıyor (ISS için hesap sayısı 2609'dan 1466'ya indi).
- Röle ayrıntısında ON MAP: APRS haritası o röleyi ortalayarak açılır.

## 3.6.1
- Arduino IDE'de derleme hatası giderildi (`showScreen` bildirimi).

## 3.6
- APRS mesajları cihaz kapansa da saklanıyor (son 35 mesaj, gerçek tarih ve saatle).
- Mesaj sayfası: mesaja dokununca metnin tamamı büyük yazıyla; REPLY, DELETE.
- Hızlı alıcılar ve hızlı metinler: NEW ile önce alıcı, sonra metin listeden seçilir ya da klavyeyle yazılır. Alıcıya ön ek tanımlanabilir (WhatsApp geçidi WTSAPP için `@takmaad `).
- APRS ayarları: CLEAR MESSAGES ve CLEAR MAP CACHE (harita belleğinin doluluğuyla); ikisi de ikinci dokunuşla onaylanır.

## 3.5
- DMR: konuşanın ülkesi (DMR numarasının ülke kodundan, internetsiz); listede iki harfli ülke kodu.
- DMR konuşma listesi sayfalı: son 35 konuşma, listenin alt yarısına dokununca eskiler, üst yarısına dokununca yeniler.

## 3.4.1
- Röle haritasında yakınlaştırma: haritaya dokununca o bölge üç kat büyür ve il adları yazılır; il oradan seçilir. Kenara dokunmak haritayı kaydırır, ZOOM OUT bütün haritaya döner.

## 3.4
- HAM RADIO > PROPAGATION: güneş akısı, Kp (son üç gün grafiğiyle), güneş rüzgârı hızı ve Bz/Bt; NOAA SWPC verisi, 30 dakikada bir yenilenir.
- REPEATERS > ADD: kendi rölenizi elle ekleme (ad, dinleme frekansı, ton) ve silme; liste güncellense de kalır.

## 3.3
- HAM RADIO > REPEATERS: Türkiye röle listesi, konuma en yakından başlayarak; bant ve mod süzgeçleri, ayrıntı sayfası.
- Türkiye il haritası: röleler nokta olarak; ile dokununca o ilin röleleri.
- Liste depodaki `Code/repeaters.csv` dosyasından indirilir, cihazda saklanır, haftada bir ya da UPDATE ile yenilenir.

## 3.2
- HOME'da yeni satır: HAM RADIO.
- STATION CLOCK: UTC ve yerel saat, locator, gün doğumu ve batımı, gece-gündüz dünya haritası.
- BEACONS: NCDXF/IARU işaret istasyonlarından o an hangisinin hangi bantta yayında olduğu, uzaklık ve yön.
- BAND PLAN: Türkiye VHF (144-146) ve UHF (430-440) bant planı; bölümler, kanallar, çağrı frekansları (kaynak: TA3UFS).
- Uydu geçiş listesi saatte bir yerine altı saatte bir yeniden hesaplanıyor (kartta hesap yaklaşık 25 saniye sürüyor).

## 3.1.1
- Uydu modunda cihazın yeniden başlaması giderildi: geçiş hesabı arka planda işlemciyi bırakmadan çalıştığı için bekçi zamanlayıcı devreye giriyordu.
- Yörünge verisi indirilir indirilmez saklanıyor; geçişler ayrı adımda hesaplanıyor.
- Cihaz art arda yeniden başlasa bile CelesTrak'a 30 dakikada birden sık istek gitmiyor.

## 3.1
- Uydular yeniden tasarlandı: sekiz amatör uydunun (ISS, SO-50, AO-91, PO-101, AO-123, CAS-3H, RS-44, FO-29) 48 saatlik geçişleri zamana göre tek, sayfalı listede.
- Uydu sayfası: frekanslar, ton, şu anki yön ve o uydunun sıradaki geçişleri.
- Geçiş sayfası: gökyüzündeki yol, doğuş / en yüksek / batış saatleri ve yönleri, Doppler'e göre ayarlanacak frekanslar, zaman çubuğu.
- Geçiş için sesli uyarı (ALARM); cihaz kapanınca silinir.
- Uydu ayarları: gösterilecek en alçak geçiş, uyarı süresi, izlenecek uydular.
- Yörünge verisi CelesTrak'ın amatör grubundan tek istekte alınıyor.

## 3.0
- Açılışta HOME ekranı: dört mod ve SETTINGS, satırlarda simgeler. Modlar arası geçiş HOME üzerinden.
- Ortak ayarlar HOME > SETTINGS altında toplandı: WiFi, konum, çağrı işareti, birimler, ekran yönü, dokunmatik testi.
- Her modun menüsünde yalnızca HOME'a dönüş ve o modun ayarları var.
- Fabrika ayarlarına dönüş (FACTORY RESET).
- Cihaz artık son modu hatırlamıyor; her açılışta HOME gelir.

## 2.13
- Dördüncü mod: uydular. ISS'in konumunuzdan görülen sıradaki geçişleri, geri sayım ve geçiş sırasında anlık yön.
- Yörünge verisi CelesTrak'tan alınıp cihazda saklanıyor; hesap (SGP4) cihazda yapılıyor.
- Mod sayfasında dört seçenek.

## 2.12
- DMR sesli dinleme: hangi grupların istendiği ekranda yazıyor.
- Grup istekleri sunucunun ayar onayından sonra gönderiliyor; onaylanmayan istek yeniden deneniyor.
- Sunucudan gelen paketler seri monitöre yazılıyor (tanılama).

## 2.11
- Sesli dinleme BrandMeister'ın Open Terminal protokolüne taşındı: DMR numarası ve hotspot şifresiyle giriş (GROUPS > ACCOUNT).
- Hoseline ses bağlantısı kaldırıldı (sunucu reddediyordu).
- Ses AMBE kodlu gelirse cihaz çözemediğini ekranda bildiriyor.

## 2.10
- Ses sunucusu reddederse cihaz yeniden denemiyor; dinleme kendiliğinden kapanıyor.

## 2.9
- LISTEN düğmesi ve ses düzeyi düğmeleri (Hoseline ses akışı; 2.11'de kaldırıldı).
- Ses çalma kuyruğu ve ayrı çalma görevi.

## 2.8
- Kartın ses yolu kuruldu (ES8311 kodek, I2S, hoparlör yükselteci) ve deneme sesi eklendi.

## 2.7
- DMR izleme: bağlandıktan sonra akışa katılma isteği gönderiliyor (kayıtlar bu olmadan gelmiyordu).

## 2.6
- Üçüncü mod: BrandMeister DMR izleme (kim, hangi grupta konuşuyor).
- MENU > CHANGE MODE sayfası.
- DMR ayarları: Türkiye grupları ve beş grup numarası.

## 2.5
- APRS istasyon listesi sayfası (en yakın ya da en son duyulan sırasıyla).
- Haritada LIST ve mesaj (zarf) düğmeleri; yeni mesajda zarf sarıya dönüyor.

## 2.4
- Mesajlaşma: durum yazıları netleşti, yanıt-alındı biçimi destekleniyor, mesaj numaraları iki basamaklı.
- Kendi çağrı işaretine mesaj engellendi.
- Sunucudan bize yazılan mesajlar açıkça isteniyor.

## 2.3
- APRS mesajlaşma: gönderme, alma, alındı onayı, yeniden deneme.
- Kendi istasyonumuz gönderimden sonra haritada görünüyor.

## 2.2
- APRS konum bildirme (beacon) ve durum yazısı; varsayılan kapalı, konum 1–2 km belirsizlikle.

## 2.1
- APRS-IS giriş kodu çağrı işaretinden hesaplanıyor.
- Ayarlar sayfası moda göre değişiyor; çağrı işareti kendi satırında.

## 2.0
- APRS-IS bağlantısı: istasyonlar haritada, dokununca ayrıntı.
- Harita yüklenirken ekran bozulması giderildi.

## 1.9
- APRS modu için OpenStreetMap haritası; karolar cihazda saklanıyor.
- Radar ile APRS arasında mod geçişi.

## 1.8
- İki ADS-B ağı her turda sorulup birleştiriliyor.
- Veriden düşen uçak 90 saniye tahmini konumla sürdürülüyor.
- Güzergâh, uçağın konumu ve yönüyle bağdaşmıyorsa gösterilmiyor.
- Havayolu adı çağrı adının ön ekinden; uçak tipi veritabanından tamamlanıyor.

## 1.7
- Etiketler daha uzun süre görünüyor.
- Güzergâhta şehir adı düzeltmesi.
- Büyük diziler PSRAM'e taşındı (dahili bellek açıldı).

## 1.6
- Radarda dokunarak uçak seçme ve izleme.
- Güzergâh ve havayolu bilgisi.
- İzler ve güncellemeler arasında akıcı hareket.
- Etiket süresi ayarı.

## 1.5
- Uçak listesi ve ayrıntı sayfası.

## 1.4
- Ayarlar sayfası: konum, menzil, birimler, ekran yönü.

## 1.3
- Dokunmatik ekran ve ekrandan WiFi kurulumu.

## 1.0 – 1.2
- İlk radar ekranı.
- Veri kaynağı adsb.fi ve adsb.lol olarak değişti.
- Titreme giderildi: 16 renkli tuval ve yalnızca değişen bölgelerin çizilmesi.
