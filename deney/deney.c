/*
 * Deney sürücüsü.
 *
 *   ./olcum          ana deney  -> sonuclar/ham.csv, sonuclar/ozet.csv
 *   ./olcum kucuk    küçük n'lerde (4..65.536) yalnız arama -> sonuclar/kucuk.csv
 *
 * Ana deney:
 *  - n = 1.000, 5.000, 10.000, 50.000, 100.000, 500.000, 1.000.000;
 *    artan sırada BST yalnız n <= 20.000 (ek nokta: 20.000).
 *  - Her tekrar için n FARKLI rastgele 32 bit anahtar üretilir. "artan" girdi
 *    bu anahtarların sıralı hâli, "rastgele" girdi karıştırılmış hâlidir:
 *    iki girdi türü aynı anahtar kümesini içerir.
 *  - 100.000 sorgu: 50.000'i yapıda bulunan (anahtarlardan rastgele seçilir),
 *    50.000'i bulunmayan (rastgele üretilip yoklukları denetlenir); karışık.
 *    Aynı tekrarda tüm yapılar aynı sorguları aynı sırada alır.
 *  - Her (yapı, girdi, n) için 5 tekrar. Ekleme ve arama süreleri ayrı ayrı
 *    toplam olarak ölçülür; yükseklik ve bellek zamanlama DIŞINDA hesaplanır.
 *  - Sıralı dizi anahtarlar bir kez sıralanarak kurulur, yalnız arama ölçülür.
 */
#define _POSIX_C_SOURCE 200809L
#include "arama.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { DIZI, BST, AVL, OZET, YAPI_SAYISI };
enum { Q = 100000, TEKRAR = 5 };
static const char *const YAPI_ADI[] = {"Dizi", "BST", "AVL", "Özet"};
static const char *const GIRDI_ADI[] = {"rastgele", "artan"};
static const size_t BOYUT[] = {1000, 5000, 10000, 20000, 50000, 100000, 500000, 1000000};
#define BOYUT_SAYISI (sizeof BOYUT / sizeof *BOYUT)

static void hata(const char *m) { fprintf(stderr, "%s\n", m); exit(EXIT_FAILURE); }

static void *ayir(size_t n, size_t b)
{
    void *p = malloc(n * b);
    if (!p) hata("Bellek ayrılamadı.");
    return p;
}

static double simdi_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

/* splitmix64: tohumla tekrarlanabilir rastgele sayılar */
static unsigned long long durum;
static uint32_t rastgele(void)
{
    unsigned long long z = (durum += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (uint32_t)((z ^ (z >> 31)) >> 32);
}
static size_t aralikta(size_t n) { return (size_t)(((unsigned long long)rastgele() * n) >> 32); }

static void karistir(uint32_t *v, size_t n)          /* Fisher-Yates */
{
    for (size_t i = n; i > 1; --i) {
        size_t j = aralikta(i);
        uint32_t g = v[i - 1]; v[i - 1] = v[j]; v[j] = g;
    }
}

static int kars(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}
static int kars_d(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

/* n farklı rastgele anahtar: üret, sırala, tekrarları at, eksik kalırsa
 * tamamla. Sonuçta 'sirali' artan sıradadır. */
static void anahtar_uret(uint32_t *sirali, size_t n)
{
    size_t dolu = 0;
    while (dolu < n) {
        for (size_t i = dolu; i < n; ++i)
            sirali[i] = rastgele();
        qsort(sirali, n, sizeof *sirali, kars);
        size_t m = 0;
        for (size_t i = 0; i < n; ++i)
            if (m == 0 || sirali[m - 1] != sirali[i])
                sirali[m++] = sirali[i];
        dolu = m;
    }
}

static void sorgu_uret(uint32_t *q, const uint32_t *sirali, size_t n)
{
    for (size_t i = 0; i < Q / 2; ++i)
        q[i] = sirali[aralikta(n)];                       /* bulunan */
    for (size_t i = Q / 2; i < Q; ++i) {
        uint32_t k;
        do k = rastgele();
        while (bsearch(&k, sirali, n, sizeof k, kars));   /* bulunmayan */
        q[i] = k;
    }
    karistir(q, Q);
}

typedef struct {
    double ekleme_ms, arama_ms;
    size_t yukseklik, bulunan, bellek, zincir;
} Olcum;

static Olcum olc(int yapi, const uint32_t *girdi, const uint32_t *sirali, size_t n,
                 const uint32_t *q, size_t qn)
{
    Olcum o = {0};
    Dugum *kok = NULL;
    Tablo t = {0};
    double t0 = simdi_ms();
    switch (yapi) {
    case BST:  for (size_t i = 0; i < n; ++i) if (!bst_ekle(&kok, girdi[i])) hata("Ekleme başarısız (bellek yetersiz)."); break;
    case AVL:  for (size_t i = 0; i < n; ++i) if (!avl_ekle(&kok, girdi[i])) hata("Ekleme başarısız (bellek yetersiz)."); break;
    case OZET: for (size_t i = 0; i < n; ++i) if (!ozet_ekle(&t, girdi[i])) hata("Ekleme başarısız (bellek yetersiz)."); break;
    }
    o.ekleme_ms = simdi_ms() - t0;

    size_t b = 0;
    t0 = simdi_ms();
    switch (yapi) {
    case DIZI: for (size_t i = 0; i < qn; ++i) b += ikili_arama(sirali, n, q[i]); break;
    case BST:
    case AVL:  for (size_t i = 0; i < qn; ++i) b += agacta_ara(kok, q[i]); break;
    case OZET: for (size_t i = 0; i < qn; ++i) b += ozet_ara(&t, q[i]); break;
    }
    o.arama_ms = simdi_ms() - t0;
    o.bulunan = b;

    /* zamanlama dışında */
    if (yapi == DIZI) o.bellek = n * sizeof(uint32_t);
    if (yapi == BST || yapi == AVL) {
        o.yukseklik = agac_yuksekligi(kok);
        o.bellek = n * sizeof(Dugum);
    }
    if (yapi == OZET) {
        o.zincir = ozet_en_uzun_zincir(&t);
        o.bellek = t.kapasite * sizeof(Halka *) + t.adet * sizeof(Halka);
    }
    agaci_bosalt(kok);
    ozet_bosalt(&t);
    return o;
}

static int calisir_mi(int yapi, int girdi, size_t n)
{
    int artan_bst = (yapi == BST && girdi == 1);
    if (n == 20000) return artan_bst;           /* 20.000 yalnız artan BST ek noktası */
    if (artan_bst) return n <= 20000;           /* yönergedeki üst sınır */
    return 1;
}

static double medyan(double *v, int k) { qsort(v, (size_t)k, sizeof *v, kars_d); return v[k / 2]; }

static void ana_deney(void)
{
    FILE *ham = fopen("sonuclar/ham.csv", "w"), *ozet = fopen("sonuclar/ozet.csv", "w");
    if (!ham || !ozet) hata("sonuclar/ klasörü açılamadı.");
    fputs("yapi,girdi,n,tekrar,tohum,ekleme_ms,arama_ms,yukseklik,bulunan,bellek_bayt,en_uzun_zincir\n", ham);
    fputs("yapi,girdi,n,ekleme_med_ms,ekleme_min_ms,ekleme_max_ms,arama_med_ms,arama_min_ms,arama_max_ms,"
          "yukseklik,bellek_bayt,"
          "ekleme_ns_bolu_n,ekleme_ns_bolu_nlogn,ekleme_ns_bolu_n2,"
          "arama_ns_bolu_Q,arama_ns_bolu_Qlogn,arama_ns_bolu_Qn\n", ozet);

    for (size_t bi = 0; bi < BOYUT_SAYISI; ++bi) {
        size_t n = BOYUT[bi];
        uint32_t *sirali = ayir(n, sizeof *sirali), *karisik = ayir(n, sizeof *karisik);
        uint32_t *q = ayir(Q, sizeof *q);
        double ek[2][YAPI_SAYISI][TEKRAR], ar[2][YAPI_SAYISI][TEKRAR];
        size_t boy[2][YAPI_SAYISI][TEKRAR], bel[2][YAPI_SAYISI] = {{0}};

        for (int r = 0; r < TEKRAR; ++r) {
            unsigned long long tohum = 20261208ull * 1000003ull + n * 10ull + (unsigned)r;
            durum = tohum;
            anahtar_uret(sirali, n);
            memcpy(karisik, sirali, n * sizeof *sirali);
            karistir(karisik, n);
            sorgu_uret(q, sirali, n);

            for (int g = 0; g < 2; ++g) {
                const uint32_t *girdi = g ? sirali : karisik;
                for (int y = 0; y < YAPI_SAYISI; ++y) {
                    if (!calisir_mi(y, g, n)) continue;
                    Olcum o = olc(y, girdi, sirali, n, q, Q);
                    if (o.bulunan != Q / 2) hata("Bulunan sayısı 50.000 değil!");
                    ek[g][y][r] = o.ekleme_ms;
                    ar[g][y][r] = o.arama_ms;
                    boy[g][y][r] = o.yukseklik;
                    bel[g][y] = o.bellek;
                    fprintf(ham, "%s,%s,%zu,%d,%llu,", YAPI_ADI[y], GIRDI_ADI[g], n, r + 1, tohum);
                    if (y != DIZI) fprintf(ham, "%.6f", o.ekleme_ms);
                    fprintf(ham, ",%.6f,", o.arama_ms);
                    if (y == BST || y == AVL) fprintf(ham, "%zu", o.yukseklik);
                    fprintf(ham, ",%zu,%zu,", o.bulunan, o.bellek);
                    if (y == OZET) fprintf(ham, "%zu", o.zincir);
                    fputc('\n', ham);
                    fflush(ham);
                }
            }
            fprintf(stderr, "  n=%zu tekrar %d/%d tamamlandı\n", n, r + 1, TEKRAR);
        }

        for (int g = 0; g < 2; ++g)
            for (int y = 0; y < YAPI_SAYISI; ++y) {
                if (!calisir_mi(y, g, n)) continue;
                double e_med = medyan(ek[g][y], TEKRAR), a_med = medyan(ar[g][y], TEKRAR);
                double lg = log2((double)n), nn = (double)n;
                fprintf(ozet, "%s,%s,%zu,", YAPI_ADI[y], GIRDI_ADI[g], n);
                if (y != DIZI)
                    fprintf(ozet, "%.6f,%.6f,%.6f,", e_med, ek[g][y][0], ek[g][y][TEKRAR - 1]);
                else
                    fputs(",,,", ozet);
                fprintf(ozet, "%.6f,%.6f,%.6f,", a_med, ar[g][y][0], ar[g][y][TEKRAR - 1]);
                if (y == BST || y == AVL) {              /* yüksekliklerin medyanı */
                    size_t h[TEKRAR];
                    memcpy(h, boy[g][y], sizeof h);
                    for (int i = 1; i < TEKRAR; ++i)         /* küçük dizi: araya ekleme sıralaması */
                        for (int j = i; j > 0 && h[j - 1] > h[j]; --j) {
                            size_t gc = h[j]; h[j] = h[j - 1]; h[j - 1] = gc;
                        }
                    fprintf(ozet, "%zu", h[TEKRAR / 2]);
                }
                fprintf(ozet, ",%zu,", bel[g][y]);
                double e_ns = e_med * 1e6, a_ns = a_med * 1e6;
                if (y != DIZI)
                    fprintf(ozet, "%.6g,%.6g,%.6g,", e_ns / nn, e_ns / (nn * lg), e_ns / (nn * nn));
                else
                    fputs(",,,", ozet);
                fprintf(ozet, "%.6g,%.6g,%.6g\n", a_ns / Q, a_ns / (Q * lg), a_ns / (Q * nn));
            }
        free(sirali); free(karisik); free(q);
    }
    if (fclose(ham) || fclose(ozet)) hata("CSV yazılamadı.");
}

/* Küçük n'lerde arama: özet tablosu hangi n'den sonra öne geçiyor? */
static void kucuk_deney(void)
{
    FILE *f = fopen("sonuclar/kucuk.csv", "w");
    if (!f) hata("sonuclar/kucuk.csv açılamadı.");
    fputs("yapi,n,arama_med_ms,ns_sorgu_basina\n", f);
    uint32_t *q = ayir(Q, sizeof *q);
    for (size_t n = 4; n <= 65536; n *= 2) {
        uint32_t *s = ayir(n, sizeof *s), *k = ayir(n, sizeof *k);
        double ar[YAPI_SAYISI][TEKRAR];
        for (int r = 0; r < TEKRAR; ++r) {
            durum = 777ull * n + (unsigned)r;
            anahtar_uret(s, n);
            memcpy(k, s, n * sizeof *s);
            karistir(k, n);
            sorgu_uret(q, s, n);
            for (int y = 0; y < YAPI_SAYISI; ++y)
                ar[y][r] = olc(y, k, s, n, q, Q).arama_ms;
        }
        for (int y = 0; y < YAPI_SAYISI; ++y) {
            double m = medyan(ar[y], TEKRAR);
            fprintf(f, "%s,%zu,%.6f,%.3f\n", YAPI_ADI[y], n, m, m * 1e6 / Q);
        }
        free(s); free(k);
    }
    free(q);
    if (fclose(f)) hata("CSV yazılamadı.");
}

int main(int argc, char **argv)
{
    if (argc == 1) ana_deney();
    else if (argc == 2 && !strcmp(argv[1], "kucuk")) kucuk_deney();
    else hata("Kullanım: ./olcum [kucuk]");
    return 0;
}
