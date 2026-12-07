# Deney defteri
## Girdi ve eşit karşılaştırma
- Anahtar tipi uint32_t. Deney boyutları 1.000, 5.000, 10.000, 50.000, 100.000, 500.000 ve 1.000.000.
- Her tekrarda aynı benzersiz anahtar kümesinin karıştırılmış ve artan sıralı kopyalarını hazırla. Aynı tekrarda bütün yapılar aynı sorguları aynı sırada almalı. Üretim tohumunu kaydet.
- 100.000 sorgunun 50.000'i bulunan, 50.000'i bulunmayan anahtar olsun. Küçük n için bulunan sorguları tekrar seçebilirsin. Örneğin 2*i biçimli anahtarlar ve bulunmayan sorgular için tek sayılar, üyeliği denetlenebilir bir başlangıç örneğidir. Hash fonksiyonu ile bu anahtar deseninin etkileşimini kontrol et.
- Sıralı diziyi bir kez sırala ve yalnız aramayı ölç. Artan BST için standart listeden 1.000, 5.000 ve 10.000'i çalıştır. Üst sınırı ayrıca göstermek için 20.000 ek deney yap. Daha büyük boyutlarda rapora “yönergedeki sınır” yaz.
- Her geçerli üçlü için en az 5 tekrar. Zamanlamadan önce anahtarları ve sorguları hazırla. Toplam kurma ve 100.000 sorgunun toplam arama süresini ayrı kaydet. Arama sonunda bulunan sayısını yazıp 50.000 olduğunu doğrula. Yükseklik hesabını zamanlama dışında yap. Aynı makine, derleyici, optimizasyon ve zaman birimini kullan.
- CSV başlığı: yapi,girdi,n,tekrar,tohum,ekleme_ms,arama_ms,yukseklik,bulunan. Uygulanmayan alanı boş bırak. Ham sonuçları sakla. Grafiklerde medyanı ve tekrarların aralığını göster.
- Her girdi türü için ekleme ve aramayı ayrı çiz. Toplam kurma sürelerini kuramsal beklentine göre n², n log₂ n veya n ile böl. Aramada sorgu sayısı sabit: Q=100.000. Arama oranını yorumlarken toplam süreyi Q çarpı beklenen tek sorgu maliyetiyle ilişkilendir. Süre birimini, paydayı ve logaritma tabanını tablo başlığında göster.

## Doğruluk kontrolü
- En az 50 farklı tohumla küme üret. Her yapının her sorgudaki cevabını bağımsız referansla karşılaştır. C standart kütüphanesinde hazır küme yok. Yönergenin hazır küme şartı için yalnız test hedefinde GLib GHashTable kullanmayı planla. Üretim kodu ve ölçümler bu bağımlılıktan ayrı derlensin.
- AVL için alt ağaç yüksekliklerini bağımsız hesapla. Her düğümde farkın mutlak değeri en çok bir olmalı. Saklanan yükseklikleri ve BST sıralama kuralını da denetle. Hata halinde tohumu, veri yapısını ve anahtarı kaydet.
- Hash için aynı kovaya düşen anahtarları, doluluğun tam 0,75 olduğu eklemeyi, eşiği aşan eklemeyi ve yeniden dağıtımdan sonra bütün üyelerin bulunmasını dene.

## Açık veri uygulaması
Öneri: Zaten benzersiz 32 bit sayısal kimlik içeren lisanslı bir açık veri kümesi seç. Kaynak, lisans, sürüm, kimlik alanı, ham kayıt sayısı ve ayıklamadan sonra kalan benzersiz kimlik sayısını kaydet. En az 100.000 geçerli kimlik ve en az 1.000 sorgu kullan. Sorgu örnekleri, bulunan sayısı ve süreleri raporla. Veri kümesini seçmek ve sayıları gerçek çalıştırmayla doğrulamak bu aşamanın parçasıdır.
