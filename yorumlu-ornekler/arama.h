#ifndef ARAMA_H
#define ARAMA_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// n eleman sayısıdır. Dizi önceden küçükten büyüğe sıralanmış olmalıdır.
bool ikili_arama(const uint32_t *dizi, size_t n, uint32_t anahtar);

// sol ve sag bir sonraki düğümün adresini tutar. NULL, çocuk yok demektir.
typedef struct Dugum {
    uint32_t anahtar;
    struct Dugum *sol, *sag;
    size_t yukseklik;  // AVL kullanır. Yaprak yüksekliği 1 kabul edilir.
} Dugum;

// **kok sayesinde ilk ekleme veya AVL dönüşü çağıranın kökünü değiştirebilir.
// Eklemede true, anahtarın artık yapıda bulunduğu anlamına gelir.
bool bst_ekle(Dugum **kok, uint32_t anahtar);
bool avl_ekle(Dugum **kok, uint32_t anahtar);
bool agacta_ara(const Dugum *kok, uint32_t anahtar);
void agaci_bosalt(Dugum *kok);
Dugum *dugum_olustur(uint32_t anahtar);

typedef struct Halka {
    uint32_t anahtar;
    struct Halka *sonraki;
} Halka;

typedef struct {
    Halka **kovalar;  // Her dizi elemanı bir zincirin ilk halkasını gösterir.
    size_t kapasite;
    size_t adet;
} Tablo;

// Sıfırla başlatılan tablo, ilk başarılı eklemede kovalarını edinir.
bool hash_ekle(Tablo *tablo, uint32_t anahtar);
bool hash_ara(const Tablo *tablo, uint32_t anahtar);
void hash_bosalt(Tablo *tablo);
#endif
