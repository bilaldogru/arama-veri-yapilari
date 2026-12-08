/*
 * Uygulama: açık bir İngilizce sözcük listesinde yazım denetimi.
 *
 *   ./yazim_denetimi veri/words_alpha.txt [sorgu_sayisi=10000]
 *
 * Veri: dwyl/english-words, words_alpha.txt (370.105 sözcük, Unlicense).
 *   https://github.com/dwyl/english-words
 *
 * Yapılarımız 32 bit tamsayı anahtar saklar. Her sözcük 32 bit FNV-1a
 * parmak izine (özet değerine) dönüştürülür ve bu sayı dört yapıya eklenir.
 * Soru: "Bu sözcük sözlükte var mı?" -> parmak izi yapıda var mı?
 *
 * Doğrulama: sözcüklerin kendisi sıralanıp stdlib bsearch + strcmp ile
 * aranır (gerçek cevap). Farklı iki sözcüğün aynı parmak izini alması
 * (çakışma) sayılır ve raporlanır; bir yapının cevabı gerçek cevaptan
 * farklıysa "yanlış pozitif" olarak sayılır.
 */
#define _POSIX_C_SOURCE 200809L
#include "arama.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { DIZI, BST, AVL, OZET };
static const char *const AD[] = {"Dizi", "BST", "AVL", "Özet"};

static void hata(const char *m) { fprintf(stderr, "%s\n", m); exit(EXIT_FAILURE); }

static double simdi_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

static uint32_t fnv1a(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s; ++s) {
        h ^= (unsigned char)*s;
        h *= 16777619u;
    }
    return h;
}

static unsigned long long durum = 2026;
static uint32_t rastgele(void)
{
    unsigned long long z = (durum += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (uint32_t)((z ^ (z >> 31)) >> 32);
}

static int kars_str(const void *a, const void *b)
{
    return strcmp(*(char *const *)a, *(char *const *)b);
}
static int kars_d(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}
static int kars_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return (x > y) - (x < y);
}

static int sozlukte(char **sozcuk, size_t n, const char *s)
{
    return bsearch(&s, sozcuk, n, sizeof *sozcuk, kars_str) != NULL;
}

int main(int argc, char **argv)
{
    if (argc < 2) hata("Kullanım: ./yazim_denetimi veri/words_alpha.txt [sorgu_sayısı]");
    size_t Q = argc > 2 ? strtoul(argv[2], NULL, 10) : 10000;
    if (Q < 1000) hata("En az 1000 sorgu gerekli.");
    Q -= Q % 2;

    /* 1) Dosyayı oku */
    FILE *f = fopen(argv[1], "r");
    if (!f) hata("Sözcük dosyası açılamadı.");
    size_t kap = 1 << 19, ham = 0;
    char **sozcuk = malloc(kap * sizeof *sozcuk), satir[256];
    if (!sozcuk) hata("Bellek ayrılamadı.");
    while (fgets(satir, sizeof satir, f)) {
        satir[strcspn(satir, "\r\n")] = 0;
        if (!satir[0]) continue;
        if (ham == kap && !(sozcuk = realloc(sozcuk, (kap *= 2) * sizeof *sozcuk))) hata("Bellek ayrılamadı.");
        if (!(sozcuk[ham++] = strdup(satir))) hata("Bellek ayrılamadı.");
    }
    fclose(f);

    /* Ekleme sırası dosya sırası olsun (dosya alfabetiktir; parmak izleri
     * ise alfabeden bağımsız dağılır). Doğrulama için ayrı sıralı kopya. */
    uint32_t *anahtar = malloc(ham * sizeof *anahtar);
    char **sirali_soz = malloc(ham * sizeof *sirali_soz);
    if (!anahtar || !sirali_soz) hata("Bellek ayrılamadı.");
    for (size_t i = 0; i < ham; ++i) {
        anahtar[i] = fnv1a(sozcuk[i]);
        sirali_soz[i] = sozcuk[i];
    }
    qsort(sirali_soz, ham, sizeof *sirali_soz, kars_str);
    size_t farkli_soz = 0;
    for (size_t i = 0; i < ham; ++i)
        if (!farkli_soz || strcmp(sirali_soz[farkli_soz - 1], sirali_soz[i]))
            sirali_soz[farkli_soz++] = sirali_soz[i];

    /* Sıralı dizi yapısı: parmak izlerini bir kez sırala, tekrarları at. */
    uint32_t *dizi = malloc(ham * sizeof *dizi);
    if (!dizi) hata("Bellek ayrılamadı.");
    memcpy(dizi, anahtar, ham * sizeof *dizi);
    qsort(dizi, ham, sizeof *dizi, kars_u32);
    size_t n = 0;
    for (size_t i = 0; i < ham; ++i)
        if (!n || dizi[n - 1] != dizi[i]) dizi[n++] = dizi[i];
    size_t cakisma = farkli_soz - n;

    /* 2) Sorgular: yarısı sözlükte olan sözcükler, yarısı tek harfi
     * değiştirilmiş ve sözlükte OLMADIĞI denetlenmiş "yazım hataları". */
    char **sorgu = malloc(Q * sizeof *sorgu);
    uint32_t *qk = malloc(Q * sizeof *qk);
    unsigned char *gercek = malloc(Q);
    if (!sorgu || !qk || !gercek) hata("Bellek ayrılamadı.");
    for (size_t i = 0; i < Q; ++i) {
        const char *kaynak = sozcuk[rastgele() % ham];
        if (i % 2 == 0) {
            sorgu[i] = strdup(kaynak);
        } else {
            char gecici[256];
            do {
                snprintf(gecici, sizeof gecici, "%s", kaynak);
                size_t uz = strlen(gecici), p = rastgele() % (uz + 1);
                if (p == uz && uz < 250) { gecici[uz] = (char)('a' + rastgele() % 26); gecici[uz + 1] = 0; }
                else gecici[p] = (char)('a' + rastgele() % 26);
                kaynak = sozcuk[rastgele() % ham];
            } while (sozlukte(sirali_soz, farkli_soz, gecici));
            sorgu[i] = strdup(gecici);
        }
        if (!sorgu[i]) hata("Bellek ayrılamadı.");
        qk[i] = fnv1a(sorgu[i]);
        gercek[i] = (unsigned char)sozlukte(sirali_soz, farkli_soz, sorgu[i]);
    }
    for (size_t i = Q - 1; i > 0; --i) {             /* sorguları karıştır */
        size_t j = rastgele() % (i + 1);
        char *s = sorgu[i]; sorgu[i] = sorgu[j]; sorgu[j] = s;
        uint32_t k = qk[i]; qk[i] = qk[j]; qk[j] = k;
        unsigned char g = gercek[i]; gercek[i] = gercek[j]; gercek[j] = g;
    }
    size_t gercek_var = 0;
    for (size_t i = 0; i < Q; ++i) gercek_var += gercek[i];

    printf("Veri: %s\n  okunan kayit (satir): %zu\n  farkli sozcuk: %zu\n"
           "  farkli 32 bit anahtar: %zu (FNV-1a cakismasi: %zu sozcuk)\n"
           "  sorgu: %zu (sozlukte olan %zu, olmayan %zu)\n\n",
           argv[1], ham, farkli_soz, n, cakisma, Q, gercek_var, Q - gercek_var);

    /* 3) Dört yapı: 5 tekrar kur, ara, gerçek cevapla karşılaştır; medyanı raporla */
    enum { TEKRAR = 5 };
    FILE *csv = fopen("sonuclar/uygulama.csv", "w");
    if (csv) fputs("yapi,kayit,anahtar,sorgu,tekrar,kurulum_med_ms,arama_med_ms,ns_sorgu,"
                   "yukseklik,bulunan,gercek_bulunan,yanlis\n", csv);
    printf("%-6s %14s %12s %10s %10s %9s %9s %7s\n", "yapı", "kurulum_ms", "arama_ms", "ns/sorgu",
           "yükseklik", "bulunan", "gerçek", "yanlış");
    unsigned char *cevap = malloc(Q);
    if (!cevap) hata("Bellek ayrılamadı.");
    for (int y = DIZI; y <= OZET; ++y) {
        double kur[TEKRAR], ara[TEKRAR];
        size_t bulunan = 0, yanlis = 0, boy = 0;
        for (int r = 0; r < TEKRAR; ++r) {
            Dugum *kok = NULL;
            Tablo t = {0};
            double t0 = simdi_ms();
            for (size_t i = 0; i < ham && y != DIZI; ++i) {
                int basarili = y == BST ? bst_ekle(&kok, anahtar[i])
                             : y == AVL ? avl_ekle(&kok, anahtar[i]) : ozet_ekle(&t, anahtar[i]);
                if (!basarili) hata("Ekleme başarısız (bellek yetersiz).");
            }
            kur[r] = y == DIZI ? 0 : simdi_ms() - t0;
            t0 = simdi_ms();
            for (size_t i = 0; i < Q; ++i)
                cevap[i] = (unsigned char)(y == DIZI ? ikili_arama(dizi, n, qk[i])
                                         : y == OZET ? ozet_ara(&t, qk[i]) : agacta_ara(kok, qk[i]));
            ara[r] = simdi_ms() - t0;
            bulunan = yanlis = 0;                    /* her tekrarda yeniden denetle */
            for (size_t i = 0; i < Q; ++i) { bulunan += cevap[i]; yanlis += cevap[i] != gercek[i]; }
            if (yanlis) break;
            boy = agac_yuksekligi(kok);
            if (y == OZET && r == 0) {
                puts("\nÖrnek sorgular (özet tablosunun cevabı):");
                for (size_t i = 0; i < 10; ++i)
                    printf("  %-22s parmak izi %10u -> %s\n", sorgu[i], qk[i], cevap[i] ? "VAR" : "yok");
                putchar('\n');
            }
            agaci_bosalt(kok);
            ozet_bosalt(&t);
        }
        qsort(kur, TEKRAR, sizeof *kur, kars_d);
        qsort(ara, TEKRAR, sizeof *ara, kars_d);
        double k = kur[TEKRAR / 2], a = ara[TEKRAR / 2];
        printf("%-6s %14.3f %12.3f %10.1f %10zu %9zu %9zu %7zu\n", AD[y], k, a, a * 1e6 / Q,
               boy, bulunan, gercek_var, yanlis);
        if (csv) fprintf(csv, "%s,%zu,%zu,%zu,%d,%.4f,%.4f,%.2f,%zu,%zu,%zu,%zu\n", AD[y], ham, n, Q,
                         TEKRAR, k, a, a * 1e6 / Q, boy, bulunan, gercek_var, yanlis);
    }
    if (csv) fclose(csv);
    puts("(Süreler 5 tekrarın medyanıdır. Dizi kurulumu yalnızca sıralama olduğu için ölçülmedi.)");

    for (size_t i = 0; i < Q; ++i) free(sorgu[i]);
    for (size_t i = 0; i < ham; ++i) free(sozcuk[i]);
    free(sorgu); free(qk); free(gercek); free(cevap);
    free(sozcuk); free(sirali_soz); free(anahtar); free(dizi);
    return 0;
}
