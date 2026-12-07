#define _XOPEN_SOURCE 700
#include "arama.h"
#include <assert.h>
#include <search.h>
#include <stdlib.h>
#include <stdio.h>

// POSIX tsearch/tfind, Mac ve Linux'ta hazır üyelik referansı sağlar.
// Bu kütüphane sadece test programına dahil edilir.
static int karsilastir(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}

static size_t avl_denetle(const Dugum *d, uint64_t alt, uint64_t ust)
{
    if (!d) return 0;
    assert(d->anahtar >= alt && d->anahtar < ust);
    size_t sol = avl_denetle(d->sol, alt, d->anahtar);
    size_t sag = avl_denetle(d->sag, (uint64_t)d->anahtar + 1, ust);
    assert(sol <= sag + 1 && sag <= sol + 1);
    size_t boy = 1 + (sol > sag ? sol : sag);
    assert(d->yukseklik == boy);
    return boy;
}

int main(void)
{
    for (unsigned tohum = 1; tohum <= 50; ++tohum) {
        srand(tohum);
        uint32_t veri[200], sirali[200];
        void *referans = NULL;
        Dugum *bst = NULL, *avl = NULL;
        Tablo tablo = {0};
        size_t benzersiz = 0;
        for (size_t i = 0; i < 200; ++i) {
            veri[i] = i == 0 ? UINT32_MAX : (uint32_t)(rand() % 300);
            if (!tfind(&veri[i], &referans, karsilastir)) ++benzersiz;
            assert(tsearch(&veri[i], &referans, karsilastir));
            assert(bst_ekle(&bst, veri[i]) && avl_ekle(&avl, veri[i]));
            assert(hash_ekle(&tablo, veri[i]));
            avl_denetle(avl, 0, (uint64_t)UINT32_MAX + 1);
            sirali[i] = veri[i];
        }
        assert(tablo.adet == benzersiz);
        qsort(sirali, 200, sizeof *sirali, karsilastir);
        for (unsigned i = 0; i <= 301; ++i) {
            uint32_t k = i == 301 ? UINT32_MAX : i;
            bool beklenen = tfind(&k, &referans, karsilastir) != NULL;
            assert(ikili_arama(sirali, 200, k) == beklenen);
            assert(agacta_ara(bst,k) == beklenen && agacta_ara(avl,k) == beklenen);
            assert(hash_ara(&tablo,k) == beklenen);
        }
        for (size_t i = 0; i < 200; ++i)
            tdelete(&veri[i], &referans, karsilastir);
        agaci_bosalt(bst);
        agaci_bosalt(avl);
        hash_bosalt(&tablo);
    }
    puts("50 tohum: referans uyeligi, AVL dengesi, siralama ve yukseklik dogrulandi.");
}
