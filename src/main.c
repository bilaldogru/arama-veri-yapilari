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
    printf("  %u araniyor:\n", k);
    while (sol < sag) {
        size_t orta = sol + (sag - sol) / 2;
        printf("    adim %zu: aralik [%zu,%zu)  orta=%zu  a[orta]=%u\n",
               ++adim, sol, sag, orta, a[orta]);
        if (a[orta] == k) {
            printf("    -> bulundu (%zu karsilastirma)\n", adim);
            return;
        }
        if (a[orta] < k) sol = orta + 1; else sag = orta;
    }
    printf("    -> yok: aralik bosaldi [%zu,%zu)\n", sol, sag);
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
    printf("  %s  ekleme sirasi %u, %u, %u\n    donmeden once (BST): ", ad, k[0], k[1], k[2]);
    yaz(bst);
    printf("\n    donmeden sonra (AVL): ");
    yaz(avl);
    printf("   kok=%u\n", avl->anahtar);
    agaci_bosalt(bst);
    agaci_bosalt(avl);
}

int main(void)
{
    puts("1) Ikili arama: 2, 5, 8, 13, 21");
    const uint32_t a[] = {2, 5, 8, 13, 21};
    ikili_arama_izle(a, 5, 13);
    ikili_arama_izle(a, 5, 7);

    puts("\n2) AVL donmeleri");
    donme_goster("LL", (const uint32_t[]){30, 20, 10});
    donme_goster("RR", (const uint32_t[]){10, 20, 30});
    donme_goster("LR", (const uint32_t[]){30, 10, 20});
    donme_goster("RL", (const uint32_t[]){10, 30, 20});

    puts("\n3) 1..15 artan sirayla eklendi");
    Dugum *bst = NULL, *avl = NULL;
    for (uint32_t k = 1; k <= 15; ++k)
        if (!bst_ekle(&bst, k) || !avl_ekle(&avl, k)) return 1;
    printf("  BST yuksekligi %zu (zincir), AVL yuksekligi %zu (tam dengeli)\n  AVL: ",
           agac_yuksekligi(bst), agac_yuksekligi(avl));
    yaz(avl);
    putchar('\n');
    agaci_bosalt(bst);
    agaci_bosalt(avl);

    puts("\n4) Ozet tablosu: doluluk 0,75'i asinca iki katina buyur");
    Tablo t = {0};
    for (uint32_t k = 1; k <= 13; ++k) {
        size_t once = t.kapasite;
        if (!hash_ekle(&t, k * 1000u)) return 1;
        printf("  %2u. ekleme: adet=%2zu kapasite=%2zu doluluk=%.3f%s\n", k, t.adet,
               t.kapasite, (double)t.adet / t.kapasite,
               once && once != t.kapasite ? "  <- buyudu" : "");
    }
    size_t bulunan = 0;
    for (uint32_t k = 1; k <= 13; ++k) bulunan += hash_ara(&t, k * 1000u);
    printf("  buyumeden sonra 13 anahtarin %zu tanesi bulundu\n", bulunan);
    hash_bosalt(&t);
    return 0;
}
