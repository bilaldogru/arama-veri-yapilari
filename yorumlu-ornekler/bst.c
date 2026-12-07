#include "arama.h"
#include <stdlib.h>

Dugum *dugum_olustur(uint32_t anahtar)
{
    Dugum *yeni = malloc(sizeof *yeni);
    if (yeni)
        *yeni = (Dugum){.anahtar = anahtar, .yukseklik = 1};
    // Belirtilmeyen sol ve sag alanları NULL olarak başlatılır.
    return yeni;
}

bool bst_ekle(Dugum **kok, uint32_t anahtar)
{
    // yer, değişecek bağlantının adresidir: kök veya bir düğümün çocuk alanı.
    Dugum **yer = kok;
    while (*yer) {
        if (anahtar == (*yer)->anahtar)
            return true;  // Küme davranışı: aynı sayıyı iki kere saklamayız.
        if (anahtar < (*yer)->anahtar)
            yer = &(*yer)->sol;
        else
            yer = &(*yer)->sag;
    }
    *yer = dugum_olustur(anahtar);
    return *yer != NULL;
}

bool agacta_ara(const Dugum *kok, uint32_t anahtar)
{
    // AVL de BST sıralama kuralını koruduğundan bu arama iki ağaçta da çalışır.
    while (kok) {
        if (anahtar == kok->anahtar)
            return true;
        kok = anahtar < kok->anahtar ? kok->sol : kok->sag;
    }
    return false;
}

void agaci_bosalt(Dugum *kok)
{
    // Artan girdide BST çok derin olabilir. Temizlikte çağrı yığını kullanmayız.
    while (kok) {
        if (kok->sol) {
            // Sol çocuğu yukarı taşı. Onun sağ alt ağacı eski köke bağlanır.
            Dugum *sol = kok->sol;
            kok->sol = sol->sag;
            sol->sag = kok;
            kok = sol;
        } else {
            // Sol taraf boş; sağ tarafın adresini free işleminden önce sakla.
            Dugum *sonraki = kok->sag;
            free(kok);
            kok = sonraki;
        }
    }
}
