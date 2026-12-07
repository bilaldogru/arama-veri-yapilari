#include "arama.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static size_t avl_kontrol(const Dugum *d)
{
    if (!d)
        return 0;
    // Kayıtlı yüksekliğe güvenmeden her iki alt ağacın boyunu hesapla.
    size_t sol = avl_kontrol(d->sol), sag = avl_kontrol(d->sag);
    assert(sol <= sag + 1 && sag <= sol + 1);
    size_t gercek = 1 + (sol > sag ? sol : sag);
    assert(d->yukseklik == gercek);
    return gercek;
}

int main(void)
{
    // 50 tekrarda farklı anahtar kümeleri oluştur. var[] bağımsız üyelik kaydıdır.
    for (unsigned tohum = 1; tohum <= 50; ++tohum) {
        srand(tohum);
        bool var[257] = {false};
        Dugum *bst = NULL, *avl = NULL;
        Tablo tablo = {0};
        for (size_t i = 0; i < 200; ++i) {
            uint32_t sayi = (uint32_t)(rand() % 257);
            if (!bst_ekle(&bst, sayi) || !avl_ekle(&avl, sayi) || !hash_ekle(&tablo, sayi)) {
                fputs("Bellek ayrilamadi.\n", stderr);
                agaci_bosalt(bst);
                agaci_bosalt(avl);
                hash_bosalt(&tablo);
                return EXIT_FAILURE;
            }
            var[sayi] = true;
        }
        // Üyelik dizisini küçükten büyüğe dolaşarak sıralı diziyi kur.
        uint32_t dizi[257];
        size_t n = 0;
        for (uint32_t k = 0; k < 257; ++k)
            if (var[k])
                dizi[n++] = k;
        for (uint32_t k = 0; k < 257; ++k) {
            assert(ikili_arama(dizi, n, k) == var[k]);
            assert(agacta_ara(bst, k) == var[k]);
            assert(agacta_ara(avl, k) == var[k]);
            assert(hash_ara(&tablo, k) == var[k]);
        }
        avl_kontrol(avl);
        assert(tablo.adet == n);
        agaci_bosalt(bst);
        agaci_bosalt(avl);
        hash_bosalt(&tablo);
    }
    puts("50 kume: dort yapinin arama sonuclari ve AVL dengesi dogrulandi.");
    return 0;
}
