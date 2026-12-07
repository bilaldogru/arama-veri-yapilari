# Ölçüm, doğrulama ve açık veri uygulaması

Mac veya Linux'ta VS Code terminalini bu klasörde aç. Üst klasördeki arama.h ile dört C modülü derlemeye bağlanır. Üretim modüllerinde hazır küme kullanılmaz. Bu çalışma örneğinde kullanılan yapay zekâ desteğini raporunda belirt; kendi algoritma kodunu aynı işlev bildirimleriyle bağlayabilirsin.

| Komut | İşlev |
|---|---|
| make test | 50 bağımsız tohumda POSIX tsearch/tfind referansına göre üyeliği, her eklemeden sonra AVL sıralamasını, yüksekliğini ve dengesini kontrol eder. |
| make olc | Tüm deneyleri çalıştırır, ham.csv, ozet.csv ve dört SVG üretir. Tekrar çalıştırınca çıktılar yenilenir. |
| make uygulama | Unicode 15.1 DerivedAge verisini indirir, aralıkları kod noktalarına açar ve dört yapıda aynı 1.000 sorguyu çalıştırır. |
| ./deney DerivedAge.txt | İndirilmiş dosyayı kullanarak açık veri deneyini tekrarlar. |

## Deneyin anlamı
Yedi zorunlu n ve yalnız artan BST için ek n=20.000 kullanılır. Artan BST 20.000 üzerinde çalıştırılmaz. Her üçlü için beş tekrar, her tekrar için aynı 50.000 başarılı ve 50.000 başarısız sorgu vardır. Karıştırılmış ve artan girdiler aynı anahtar kümesini içerir. Sıralı dizi anahtarları başlangıçtan sıralı üretildiği için kurulum süresi boş bırakılır. Her tekrarda ayrı oluşturulan yapılar ölçüm sonrasında serbest bırakılır.

Ham tabloda ekleme ve aramanın toplam süresi milisaniyedir. Yükseklik düğüm sayısıyla ölçülür; tek düğümün yüksekliği 1. Özet tablo beş ölçümün medyanını kullanır. Ekleme oranı hash için T/n, rastgele BST ve AVL için T/(n log₂ n), artan BST için T/n² şeklindedir. Toplam aramada Q=100.000 için aynı sırayla T/Q, T/(Q log₂ n), T/(Qn) kullanılır. Dizi araması için T/(Q log₂ n) kullanılır. Grafiklerin iki ekseni de logaritmiktir.

Sentetik anahtarlar çift sayılar, başarısız sorgular tek sayılardır. Bu dağılım ve mod tabanlı hash ile tek sayılar boş kovalara düşebilir; hash sonuçlarını yorumlarken bu özelliği belirt. Asıl teslim için kendi makinenin derleyici sürümünü ve tarihini kaydet.

## Açık veri
Kaynak: Unicode Consortium, Unicode Character Database 15.1.0, DerivedAge.txt.
https://www.unicode.org/Public/15.1.0/ucd/DerivedAge.txt
Kullanım koşulları: https://www.unicode.org/terms_of_use.html

Aranan anahtar, veri dosyasındaki aralıklardan açılan benzersiz bir Unicode kod noktasıdır. Sorgu “Bu kod noktası DerivedAge listesinde yer alıyor mu?” sorusunu cevaplar. Sayılan kayıtlar kod noktalarıdır. Özel kullanım alanları ve dosyada tanımlanan diğer kategoriler dahildir. Rastgele ekleme sırası ile 500 mevcut, 500 eksik kod noktası aranır.
