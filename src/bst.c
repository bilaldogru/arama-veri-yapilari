#include "arama.h"
#include <stdlib.h>

/*
 * Dengesiz ikili arama ağacı (BST).
 *
 * Sıralama kuralı: bir düğümün sol alt ağacındaki her anahtar ondan küçük,
 * sağ alt ağacındaki her anahtar ondan büyüktür.
 *
 * Artan sırayla eklemede her yeni anahtar en büyük olduğu için hep en
 * sağdaki düğümün sağına eklenir; ağaç bağlı listeye döner, yükseklik n
 * olur. Bu yüzden ekleme, arama, yükseklik ve boşaltma burada ÖZYİNELEMESİZ
 * yazıldı: n = 20.000 derinlikte özyineleme çağrı yığınını tehlikeye atar.
 */

Dugum *dugum_olustur(uint32_t anahtar)
{
    Dugum *d = malloc(sizeof *d);
    if (d) {
        d->anahtar = anahtar;
        d->yukseklik = 1;
        d->sol = d->sag = NULL;
    }
    return d;
}

bool bst_ekle(Dugum **kok, uint32_t anahtar)
{
    /* yer: değiştirilecek bağlantının ADRESİ (kök ya da bir çocuk alanı).
     * Böylece "boş kök" ve "boş çocuk" ayrı durum olarak ele alınmaz. */
    Dugum **yer = kok;
    while (*yer) {
        if (anahtar == (*yer)->anahtar)
            return true;                       /* küme: tekrar saklanmaz */
        yer = anahtar < (*yer)->anahtar ? &(*yer)->sol : &(*yer)->sag;
    }
    *yer = dugum_olustur(anahtar);
    return *yer != NULL;
}

bool agacta_ara(const Dugum *kok, uint32_t anahtar)
{
    /* AVL de BST sıralama kuralını koruduğu için iki ağaçta da aynı arama. */
    while (kok) {
        if (anahtar == kok->anahtar)
            return true;
        kok = anahtar < kok->anahtar ? kok->sol : kok->sag;
    }
    return false;
}

size_t agac_yuksekligi(const Dugum *kok)
{
    /* Seviye seviye (genişlik öncelikli) gezinti: her tur bir seviye.
     * Kuyruk dizisi en fazla düğüm sayısı kadar büyür; yığın kullanılmaz. */
    if (!kok)
        return 0;
    size_t kap = 1024, bas = 0, son = 0, seviye = 0;
    const Dugum **kuyruk = malloc(kap * sizeof *kuyruk);
    if (!kuyruk)
        return 0;
    kuyruk[son++] = kok;
    while (bas < son) {
        size_t bu_seviye_sonu = son;
        ++seviye;
        for (; bas < bu_seviye_sonu; ++bas) {
            const Dugum *d = kuyruk[bas];
            const Dugum *cocuk[2] = {d->sol, d->sag};
            for (int i = 0; i < 2; ++i) {
                if (!cocuk[i])
                    continue;
                if (son == kap) {
                    const Dugum **yeni = realloc(kuyruk, 2 * kap * sizeof *kuyruk);
                    if (!yeni) {
                        free(kuyruk);
                        return 0;
                    }
                    kuyruk = yeni;
                    kap *= 2;
                }
                kuyruk[son++] = cocuk[i];
            }
        }
    }
    free(kuyruk);
    return seviye;
}

void agaci_bosalt(Dugum *kok)
{
    /* Dönme ile boşaltma: sol çocuk varsa sağa döndürüp yukarı taşırız;
     * sol boşsa kökü sileriz. Ek bellek O(1), derinlikten bağımsız. */
    while (kok) {
        if (kok->sol) {
            Dugum *sol = kok->sol;
            kok->sol = sol->sag;
            sol->sag = kok;
            kok = sol;
        } else {
            Dugum *sonraki = kok->sag;
            free(kok);
            kok = sonraki;
        }
    }
}
