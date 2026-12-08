#ifndef ARAMA_H
#define ARAMA_H
/*
 * Arama veri yapıları: ortak sözleşme.
 *
 * Dört yapı da 32 bit işaretsiz tamsayı anahtarları KÜME gibi saklar:
 * aynı anahtar ikinci kez eklenirse yapı değişmez ve ekleme "başarılı"
 * sayılır. Ekleme fonksiyonlarının false döndürmesi yalnızca bellek
 * ayrılamadığı anlamına gelir.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ---------- 1) Sıralı dizide ikili arama ---------- */

/* dizi artan sıradadır ve n elemanlıdır. n sıfırken dizi NULL olabilir. */
bool ikili_arama(const uint32_t *dizi, size_t n, uint32_t anahtar);

/* ---------- 2) İkili arama ağacı ve 3) AVL ağacı ---------- */

/* BST ve AVL aynı düğüm tipini kullanır. yukseklik alanını yalnız AVL
 * günceller; boş ağacın yüksekliği 0, tek düğümün yüksekliği 1'dir. */
typedef struct Dugum {
    uint32_t anahtar;
    int yukseklik;
    struct Dugum *sol, *sag;
} Dugum;

Dugum *dugum_olustur(uint32_t anahtar);        /* malloc; sol = sag = NULL */
bool bst_ekle(Dugum **kok, uint32_t anahtar);  /* yinelemeli, yığın kullanmaz */
bool avl_ekle(Dugum **kok, uint32_t anahtar);  /* özyinelemeli, derinlik O(log n) */
bool agacta_ara(const Dugum *kok, uint32_t anahtar); /* BST ve AVL için ortak */
size_t agac_yuksekligi(const Dugum *kok);      /* düğüm sayısıyla, yığın taşırmadan */
void agaci_bosalt(Dugum *kok);

/* ---------- 4) Ayrı zincirlemeli özet (hash) tablosu ---------- */

typedef struct Halka {
    uint32_t anahtar;
    struct Halka *sonraki;
} Halka;

typedef struct {
    Halka **kovalar;   /* kapasite adet zincir başı */
    size_t kapasite;   /* her zaman 2'nin kuvveti (ilk değer 8) */
    size_t adet;       /* saklanan farklı anahtar sayısı */
    unsigned us;       /* kapasite = 2^us */
} Tablo;

#define HASH_ILK_KAPASITE 8u

/* Sıfırla başlatılmış tablo (Tablo t = {0};) doğrudan kullanılabilir.
 * Doluluk oranı adet/kapasite 0,75'i aşacaksa tablo önce iki katına çıkar. */
bool hash_ekle(Tablo *t, uint32_t anahtar);
bool hash_ara(const Tablo *t, uint32_t anahtar);
size_t hash_kova(const Tablo *t, uint32_t anahtar);  /* test ve gösterim için */
size_t hash_en_uzun_zincir(const Tablo *t);
void hash_bosalt(Tablo *t);

#endif
