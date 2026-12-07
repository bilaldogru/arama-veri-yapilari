# Arama veri yapılarının C ile karşılaştırılması
BTÜ Algoritma Analizi • Bireysel çalışma • 2026–2027

Araştırma sorusu: Aynı anahtarlar ve sorgular kullanıldığında ekleme sırası, ağaç yüksekliği ve bellekte yerleşim arama süresini nasıl etkiliyor?

## Başlangıç
Mac veya Linux terminalinde bu klasörden `make` ve ardından `./arama` çalıştır. Mevcut program derleme kontrolü yapar. İlk geliştirme hedefi aşağıdadır.

1. Kâğıda 2, 5, 8, 13, 21 yaz. 13 ve 7 için her adımda aranan aralığı ve ortadaki değeri kaydet.
2. include/arama.h içindeki sözleşmeyi oku. src/ikili_arama.c içinde bu fonksiyonu yaz. Aralığı [sol, sağ) olarak tutarsan boş dizi ve işaretsiz indekslerde sıfırın altına inme durumunu nasıl ele alırsın?
3. src/main.c içinden fonksiyonu çağır. Boş dizi, tek eleman, ilk ve son anahtar, aradaki eksik değer ve UINT32_MAX için beklediğin sonucu önceden yaz. Derle, çalıştır ve sonuçlarla karşılaştır.
4. İlk commit için öneri: “Sıralı dizide ikili aramayı ve sınır örneklerini ekle”.

## Bir haftalık çalışma planı
| Gün | Geliştirme | Günü bitirme ölçütü |
|---|---|---|
| 1 | İkili arama ve sınır örnekleri | Bulunan ve bulunmayan sorguları elle izleyebilmek, bağıntıyı yazmak |
| 2 | BST ekleme, arama, yükseklik ve bellek temizliği | Aynı anahtarları farklı sırada ekleyip yüksekliği karşılaştırmak; artan 20.000 anahtarı güvenli işlemek |
| 3 | AVL ekleme, arama ve dört dönüş | LL, RR, LR, RL için üçer anahtarlık örnek çizmek ve kökü doğrulamak |
| 4 | Ayrı zincirlemeli hash ve otomatik test | 0,75 aşılınca kapasiteyi ikiye katlayıp anahtarları yeniden dağıtmak; 50 bağımsız kümede dört yapıyı doğrulamak |
| 5 | Deney sürücüsü ve ölçümler | Her geçerli kombinasyonun en az beş ham ölçümünü ve ağaç yüksekliklerini kaydetmek |
| 6 | Açık veri uygulaması, grafikler ve oran tabloları | En az 100.000 kayıt ve 1.000 sorguyu belgelemek, iki ekleme sırasının grafiklerini üretmek |
| 7 | Rapor ve sözlü prova | Temiz bir klasörden derlemeyi ve örnek deneyi tekrarlamak, üç bulguyu kendi ölçümlerinle savunmak |

Ayrıntılar için [deney planı](docs/deney.md) ve [rapor taslağı](docs/rapor.md).
