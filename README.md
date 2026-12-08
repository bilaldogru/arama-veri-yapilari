# Arama veri yapılarının kuramsal ve deneysel analizi

BTÜ Bilgisayar Mühendisliği · Algoritma Analizi · Bireysel proje · 2026–2027 güz

Sıralı dizide ikili arama, ikili arama ağacı (BST), AVL ağacı ve ayrı zincirlemeli
özet (hash) tablosunun ekleme ve arama işlemleri C (C11) ile yazıldı, otomatik
olarak doğrulandı ve 1.000 – 1.000.000 anahtar arasında ölçüldü.

## Hızlı başlangıç (Mac / Linux)

```sh
make            # tüm programları derler
./arama         # gösterim: ikili arama izi, LL/RR/LR/RL dönmeleri, hash büyümesi
make test       # 60 rastgele küme + sınır testleri (tsearch referansı)
make olc        # ana deney (~1 dk) + küçük n deneyi + SVG grafikler -> sonuclar/
make uygulama   # sözcük listesini indirir, 10.000 sorgu ile yazım denetimi
```

## Klasörler

| Yol | İçerik |
|---|---|
| `include/arama.h` | Dört yapının ortak arayüzü |
| `src/ikili_arama.c` | Yarı açık aralıklı `[sol, sag)` ikili arama |
| `src/bst.c` | Özyinelemesiz BST: ekleme, arama, yükseklik, dönmeli boşaltma |
| `src/avl.c` | AVL ekleme ve dört dönme durumu |
| `src/hash.c` | Ayrı zincirleme, çarpımsal (Fibonacci) özet, doluluk > 0,75 ise 2 kat büyüme |
| `src/main.c` | Sözlü anlatım için gösterim programı |
| `test/dogrula.c` | Otomatik test: 60 tohum, her eklemeden sonra AVL denge denetimi, hash sınırları |
| `deney/deney.c` | Ölçüm sürücüsü → `sonuclar/ham.csv`, `ozet.csv`, `kucuk.csv` |
| `deney/grafik.c` | CSV → SVG grafikler (log–log, medyan + min/maks) |
| `uygulama/uygulama.c` | 370.105 sözcüklük açık listede yazım denetimi |
| `sonuclar/` | Ham ölçümler, özet ve oran tabloları, grafikler |
| `yorumlu-ornekler/` | Başlangıçta kullanılan yapay zekâ destekli öğrenme örnekleri (teslim kodu değil) |

## Deney düzeni

- Anahtarlar: her tekrar için `n` farklı rastgele 32 bit işaretsiz tamsayı (splitmix64, tohum CSV'de).
  "artan" girdi aynı kümenin sıralı hâli, "rastgele" girdi karıştırılmış hâlidir.
- n = 1.000, 5.000, 10.000, 50.000, 100.000, 500.000, 1.000.000; artan sırada BST yalnız n ≤ 20.000.
- Her ölçümde 100.000 sorgu: 50.000 bulunan + 50.000 bulunmayan, karışık; tüm yapılar aynı sorguları alır.
- Her (yapı, girdi, n) için 5 tekrar; özet tablo medyan, grafik çubukları min–maks aralığıdır.
- Sıralı dizi bir kez sıralanır, yalnız arama ölçülür. Yükseklik ve bellek zamanlama dışında hesaplanır.

## Veri kaynağı

dwyl/english-words, `words_alpha.txt` — 370.105 İngilizce sözcük, Unlicense (kamu malı).
<https://github.com/dwyl/english-words>

## Yapay zekâ kullanım beyanı

Bu projede Claude (Anthropic) kod yazımı, test ve deney tasarımı ile rapor taslağında
kullanılmıştır. Ayrıntı raporun "Kaynakça ve yapay zekâ kullanım beyanı" bölümündedir.
