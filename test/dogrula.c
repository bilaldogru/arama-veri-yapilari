/*
 * Otomatik doğrulama testi.
 *
 * Referans: POSIX <search.h> tsearch/tfind. C standart kütüphanesinde hazır
 * "küme" tipi yoktur; tsearch, C kütüphanesinin hazır (dengeli ağaç tabanlı)
 * küme yapısıdır ve YALNIZ bu test programında kullanılır. Ölçüm ve uygulama
 * programları bu yapıya bağlı değildir.
 *
 * Kontroller:
 *  1) 60 bağımsız tohum (>= 50): her yapının her sorgudaki cevabı referansla
 *     karşılaştırılır. Üç küme türü dönüşümlü: tüm 32 bit aralığında rastgele,
 *     dar aralıkta çok tekrar içeren, artan sırada eklenen.
 *  2) AVL: HER eklemeden sonra sıralama kuralı, saklanan yükseklik ve denge
 *     koşulu (|sol - sag| <= 1) alt ağaç yükseklikleri bağımsız hesaplanarak.
 *  3) Özet tablosu: 0,75 sınırında büyümeme, sınırı aşınca ikiye katlanma,
 *     aynı kovaya düşen anahtarlar, büyüme sonrası tüm üyelerin bulunması.
 *  4) BST: 20.000 artan anahtar ile zincir yüksekliği ve yığın taşmaması.
 */
#define _XOPEN_SOURCE 700
#include "arama.h"
#include <search.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned g_tohum;
static const char *g_yapi = "-";
static unsigned long long g_kontrol;

#define KONTROL(kosul, anahtar)                                                  \
    do {                                                                         \
        ++g_kontrol;                                                             \
        if (!(kosul)) {                                                          \
            fprintf(stderr, "HATA: tohum=%u yapı=%s anahtar=%lu satır=%d: %s\n", \
                    g_tohum, g_yapi, (unsigned long)(anahtar), __LINE__, #kosul);\
            exit(EXIT_FAILURE);                                                  \
        }                                                                        \
    } while (0)

/* splitmix64: tohumdan tekrarlanabilir 32 bit sayılar */
static unsigned long long g_durum;
static uint32_t rastgele(void)
{
    unsigned long long z = (g_durum += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (uint32_t)((z ^ (z >> 31)) >> 32);
}

static int karsilastir(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}

/* Bağımsız AVL denetimi: anahtar (alt, ust) aralığında mı, yükseklik doğru mu,
 * denge farkı en çok 1 mi? Kayıtlı yüksekliklere güvenmeden hesaplar. */
static int avl_denetle(const Dugum *d, long long alt, long long ust)
{
    if (!d)
        return 0;
    KONTROL(d->anahtar > alt && d->anahtar < ust, d->anahtar);
    int s = avl_denetle(d->sol, alt, d->anahtar);
    int g = avl_denetle(d->sag, d->anahtar, ust);
    KONTROL(s - g <= 1 && g - s <= 1, d->anahtar);
    int h = 1 + (s > g ? s : g);
    KONTROL(d->yukseklik == h, d->anahtar);
    return h;
}

static void bst_denetle(const Dugum *d, long long alt, long long ust)
{
    /* özyinelemesiz: artan sırada BST derin olabilir; burada küçük kümeler var */
    while (d) {
        KONTROL(d->anahtar > alt && d->anahtar < ust, d->anahtar);
        bst_denetle(d->sol, alt, d->anahtar);
        alt = d->anahtar;
        d = d->sag;
    }
}

static void kume_testi(unsigned tohum)
{
    g_tohum = tohum;
    g_durum = tohum;
    int tur = (int)(tohum % 3);                 /* 0 genis, 1 dar, 2 artan */
    size_t m = 1 + rastgele() % 3000;
    uint32_t *eklenen = malloc(m * sizeof *eklenen);
    uint32_t *sirali = malloc(m * sizeof *sirali);
    if (!eklenen || !sirali)
        exit(EXIT_FAILURE);

    for (size_t i = 0; i < m; ++i) {
        if (tur == 1)
            eklenen[i] = rastgele() % (uint32_t)(2 * m);   /* çok tekrar */
        else
            eklenen[i] = rastgele();
    }
    eklenen[0] = 0;                                         /* sınır değerler */
    if (m > 1)
        eklenen[m - 1] = UINT32_MAX;
    if (tur == 2)
        qsort(eklenen, m, sizeof *eklenen, karsilastir);    /* artan ekleme */

    void *ref = NULL;
    Dugum *bst = NULL, *avl = NULL;
    Tablo tablo = {0};
    size_t farkli = 0;
    for (size_t i = 0; i < m; ++i) {
        uint32_t k = eklenen[i];
        uint32_t **r = tsearch(&eklenen[i], &ref, karsilastir);
        KONTROL(r != NULL, k);
        if (*r == &eklenen[i])
            ++farkli;                           /* referansa yeni eklendi */
        g_yapi = "BST";  KONTROL(bst_ekle(&bst, k), k);
        g_yapi = "AVL";  KONTROL(avl_ekle(&avl, k), k);
        avl_denetle(avl, -1, (long long)UINT32_MAX + 1);   /* her eklemeden sonra */
        g_yapi = "Özet"; KONTROL(ozet_ekle(&tablo, k), k);
        KONTROL(4 * tablo.adet <= 3 * tablo.kapasite, k);  /* doluluk <= 0,75 */
    }
    g_yapi = "Özet"; KONTROL(tablo.adet == farkli, farkli);
    g_yapi = "BST";  bst_denetle(bst, -1, (long long)UINT32_MAX + 1);

    /* sıralı dizi: kopyala, sırala, tekrarları at */
    for (size_t i = 0; i < m; ++i)
        sirali[i] = eklenen[i];
    qsort(sirali, m, sizeof *sirali, karsilastir);
    size_t n = 0;
    for (size_t i = 0; i < m; ++i)
        if (n == 0 || sirali[n - 1] != sirali[i])
            sirali[n++] = sirali[i];
    g_yapi = "Dizi"; KONTROL(n == farkli, n);

    /* sorgular: tüm üyeler, komşuları ve 2000 rastgele anahtar */
    size_t sorgu = 0;
    for (size_t i = 0; i < m + 2000; ++i) {
        uint32_t taban = i < m ? eklenen[i] : rastgele();
        for (int dk = -1; dk <= 1; ++dk) {
            uint32_t k = taban + (uint32_t)dk;  /* sarmal: 0-1 = UINT32_MAX */
            int beklenen = tfind(&k, &ref, karsilastir) != NULL;
            g_yapi = "Dizi"; KONTROL(ikili_arama(sirali, n, k) == beklenen, k);
            g_yapi = "BST";  KONTROL(agacta_ara(bst, k) == beklenen, k);
            g_yapi = "AVL";  KONTROL(agacta_ara(avl, k) == beklenen, k);
            g_yapi = "Özet"; KONTROL(ozet_ara(&tablo, k) == beklenen, k);
            ++sorgu;
        }
    }
    printf("  tohum %2u  %-6s eklenen=%4zu farklı=%4zu sorgu=%5zu  "
           "yükseklik BST=%4zu AVL=%2zu  kapasite=%zu\n",
           tohum, tur == 0 ? "geniş " : tur == 1 ? "dar   " : "artan ", m, n, sorgu,
           agac_yuksekligi(bst), agac_yuksekligi(avl), tablo.kapasite);

    for (size_t i = 0; i < m; ++i)
        tdelete(&eklenen[i], &ref, karsilastir);
    agaci_bosalt(bst);
    agaci_bosalt(avl);
    ozet_bosalt(&tablo);
    free(eklenen);
    free(sirali);
}

static void ozet_sinir_testi(void)
{
    g_tohum = 0;
    g_yapi = "Özet";
    Tablo t = {0};
    /* İlk 6 ekleme: 6/8 = 0,75 -> büyüme OLMAMALI */
    for (uint32_t k = 1; k <= 6; ++k)
        KONTROL(ozet_ekle(&t, k), k);
    KONTROL(t.kapasite == 8 && t.adet == 6, t.kapasite);
    /* Tekrar eklenen anahtar adeti ve kapasiteyi değiştirmemeli */
    KONTROL(ozet_ekle(&t, 3) && t.adet == 6 && t.kapasite == 8, 3);
    /* 7. farklı anahtar: 7/8 > 0,75 -> 16'ya büyümeli */
    KONTROL(ozet_ekle(&t, 7), 7);
    KONTROL(t.kapasite == 16 && t.adet == 7, t.kapasite);
    for (uint32_t k = 1; k <= 7; ++k)
        KONTROL(ozet_ara(&t, k), k);
    KONTROL(!ozet_ara(&t, 8) && !ozet_ara(&t, 0), 8);
    ozet_bosalt(&t);

    /* Aynı kovaya düşen anahtarlar: 8 kovalı tabloda kovası 0 olan 6 anahtar
     * bul, ekle; zincir uzunluğu 6 olmalı ve hepsi bulunmalı. */
    Tablo bos = {0};
    KONTROL(ozet_ekle(&bos, 123456789u), 0);           /* kapasite 8 oldu */
    uint32_t ayni[6];
    size_t adet = 0;
    for (uint32_t k = 0; adet < 6; ++k)
        if (ozet_kova(&bos, k) == 0 && k != 123456789u)
            ayni[adet++] = k;
    ozet_bosalt(&bos);
    for (size_t i = 0; i < 6; ++i)
        KONTROL(ozet_ekle(&t, ayni[i]), ayni[i]);
    KONTROL(t.kapasite == 8 && ozet_en_uzun_zincir(&t) == 6, t.kapasite);
    for (size_t i = 0; i < 6; ++i)
        KONTROL(ozet_ara(&t, ayni[i]), ayni[i]);
    /* Büyüme sonrası (zincir dağılır) hepsi hâlâ bulunmalı */
    KONTROL(ozet_ekle(&t, 0xFFFFFFFFu) && t.kapasite == 16, 0xFFFFFFFFu);
    for (size_t i = 0; i < 6; ++i)
        KONTROL(ozet_ara(&t, ayni[i]), ayni[i]);
    ozet_bosalt(&t);

    /* Büyük tablo: her ekleme sonrası doluluk <= 0,75, sonunda hepsi bulunur */
    for (uint32_t k = 0; k < 200000; ++k) {
        KONTROL(ozet_ekle(&t, k * 7919u), k);
        KONTROL(4 * t.adet <= 3 * t.kapasite, k);
    }
    for (uint32_t k = 0; k < 200000; ++k)
        KONTROL(ozet_ara(&t, k * 7919u), k);
    printf("  özet tablosu sınırları: 0,75'te büyümüyor, aşınca 2 kat; aynı kova ve "
           "200.000 anahtar doğru (son kapasite %zu)\n", t.kapasite);
    ozet_bosalt(&t);
}

static void bst_artan_testi(void)
{
    g_tohum = 0;
    g_yapi = "BST";
    Dugum *bst = NULL;
    for (uint32_t k = 1; k <= 20000; ++k)
        KONTROL(bst_ekle(&bst, k), k);
    KONTROL(agac_yuksekligi(bst) == 20000, 20000);
    KONTROL(agacta_ara(bst, 20000) && !agacta_ara(bst, 20001) && !agacta_ara(bst, 0), 0);
    agaci_bosalt(bst);
    g_yapi = "AVL";
    Dugum *avl = NULL;
    for (uint32_t k = 1; k <= 20000; ++k)
        KONTROL(avl_ekle(&avl, k), k);
    avl_denetle(avl, -1, (long long)UINT32_MAX + 1);
    printf("  artan 20.000 anahtar: BST yüksekliği 20000, AVL yüksekliği %zu\n",
           agac_yuksekligi(avl));
    agaci_bosalt(avl);
}

int main(void)
{
    puts("1) 60 rastgele küme (tsearch referansı):");
    for (unsigned tohum = 1; tohum <= 60; ++tohum)
        kume_testi(tohum);
    puts("2) Sınır testleri:");
    ozet_sinir_testi();
    bst_artan_testi();
    printf("TÜM TESTLER GEÇTİ (%llu kontrol)\n", g_kontrol);
    return 0;
}
