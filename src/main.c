/*
 * ./arama : sözlü anlatım için küçük gösterimler.
 *   1) 2, 5, 8, 13, 21 dizisinde 13 ve 7 için ikili arama adımları
 *   2) AVL'nin dört dönme durumu (LL, RR, LR, RL), üçer anahtarla
 *   3) Aynı 15 anahtar artan sırayla: BST ve AVL yüksekliği
 *   4) Özet tablosunda 0,75 eşiği ve iki katına büyüme
 */
#include "arama.h"
#include <stdio.h>
#include <stdlib.h>

static void ikili_arama_izle(const uint32_t *a, size_t n, uint32_t k)
{
    size_t sol = 0, sag = n, adim = 0;
    printf("  %u aranıyor:\n", k);
    while (sol < sag) {
        size_t orta = sol + (sag - sol) / 2;
        printf("    adım %zu: aralık [%zu,%zu)  orta=%zu  a[orta]=%u\n",
               ++adim, sol, sag, orta, a[orta]);
        if (a[orta] == k) {
            printf("    -> bulundu (%zu karşılaştırma)\n", adim);
            return;
        }
        if (a[orta] < k) sol = orta + 1; else sag = orta;
    }
    printf("    -> yok: aralık boşaldı [%zu,%zu)\n", sol, sag);
}

/* Ağacı parantezli ön-sıra biçiminde yazar: kok(sol,sag) */
static void yaz(const Dugum *d)
{
    if (!d) { putchar('-'); return; }
    printf("%u", d->anahtar);
    if (d->sol || d->sag) {
        putchar('(');
        yaz(d->sol);
        putchar(',');
        yaz(d->sag);
        putchar(')');
    }
}

static void donme_goster(const char *ad, const uint32_t k[3])
{
    Dugum *bst = NULL, *avl = NULL;
    for (int i = 0; i < 3; ++i)
        if (!bst_ekle(&bst, k[i]) || !avl_ekle(&avl, k[i])) exit(1);
    printf("  %s  ekleme sırası %u, %u, %u\n    dönmeden önce (BST): ", ad, k[0], k[1], k[2]);
    yaz(bst);
    printf("\n    dönmeden sonra (AVL): ");
    yaz(avl);
    printf("   kök=%u\n", avl->anahtar);
    agaci_bosalt(bst);
    agaci_bosalt(avl);
}

int main(void)
{
    puts("1) İkili arama: 2, 5, 8, 13, 21");
    const uint32_t a[] = {2, 5, 8, 13, 21};
    ikili_arama_izle(a, 5, 13);
    ikili_arama_izle(a, 5, 7);

    puts("\n2) AVL dönmeleri");
    donme_goster("LL", (const uint32_t[]){30, 20, 10});
    donme_goster("RR", (const uint32_t[]){10, 20, 30});
    donme_goster("LR", (const uint32_t[]){30, 10, 20});
    donme_goster("RL", (const uint32_t[]){10, 30, 20});

    puts("\n3) 1..15 artan sırayla eklendi");
    Dugum *bst = NULL, *avl = NULL;
    for (uint32_t k = 1; k <= 15; ++k)
        if (!bst_ekle(&bst, k) || !avl_ekle(&avl, k)) return 1;
    printf("  BST yüksekliği %zu (zincir), AVL yüksekliği %zu (tam dengeli)\n  AVL: ",
           agac_yuksekligi(bst), agac_yuksekligi(avl));
    yaz(avl);
    putchar('\n');
    agaci_bosalt(bst);
    agaci_bosalt(avl);

    puts("\n4) Özet tablosu: doluluk 0,75'i aşınca iki katına büyür");
    Tablo t = {0};
    for (uint32_t k = 1; k <= 13; ++k) {
        size_t once = t.kapasite;
        if (!ozet_ekle(&t, k * 1000u)) return 1;
        unsigned binde = (unsigned)(1000.0 * t.adet / t.kapasite + 0.5);  /* virgüllü yazım için */
        printf("  %2u. ekleme: adet=%2zu kapasite=%2zu doluluk=%u,%03u%s\n", k, t.adet,
               t.kapasite, binde / 1000, binde % 1000,
               once && once != t.kapasite ? "  <- büyüdü" : "");
    }
    size_t bulunan = 0;
    for (uint32_t k = 1; k <= 13; ++k) bulunan += ozet_ara(&t, k * 1000u);
    printf("  büyümeden sonra 13 anahtarın %zu tanesi bulundu\n", bulunan);
    ozet_bosalt(&t);
    return 0;
}
