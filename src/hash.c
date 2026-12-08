#include "arama.h"
#include <stdlib.h>

/*
 * Ayrı zincirlemeli (separate chaining) özet tablosu.
 *
 * Kova seçimi: çarpımsal (Fibonacci) özetleme
 *     kova = (anahtar * 2654435769) mod 2^32  >> (32 - us)
 * 2654435769 ~ 2^32 / altın oran. Çarpım anahtarın TÜM bitlerini sonucun
 * üst bitlerine karıştırır; biz de üst us biti alırız.
 *
 * Neden "anahtar mod kapasite" değil? Kapasite 2'nin kuvveti olduğunda
 * mod yalnızca en düşük bitlere bakar. İlk denemede anahtarlar ardışık çift
 * sayılar (2i), bulunmayan sorgular tek sayılardı: anahtarlar çift kovalara
 * tek tek dağıldı (hiç çakışma yok), tek sayılı sorgular hep boş kovaya düştü.
 * Ölçüm gerçekçi olmayacak kadar iyimserdi. Tersine, anahtarlar 1024'ün
 * katları olsaydı (1024i) mod, hepsini birkaç kovaya yığardı. Çarpımsal
 * özet, anahtarın tüm bitlerini kullandığı için bu tür desenlere duyarsızdır.
 */

#define ALTIN 2654435769u

size_t hash_kova(const Tablo *t, uint32_t anahtar)
{
    uint32_t karisik = anahtar * ALTIN;        /* uint32_t çarpımı mod 2^32 */
    return (size_t)(karisik >> (32u - t->us)); /* us >= 3 olduğundan kayma < 32 */
}

bool hash_ara(const Tablo *t, uint32_t anahtar)
{
    if (t->kapasite == 0)
        return false;
    for (const Halka *p = t->kovalar[hash_kova(t, anahtar)]; p; p = p->sonraki)
        if (p->anahtar == anahtar)
            return true;
    return false;
}

/* Kapasiteyi ikiye katlar ve tüm halkaları yeni kovalarına taşır.
 * Halkalar yeniden ayrılmaz, yalnız bağlantıları değişir. Maliyet O(n + m). */
static bool buyut(Tablo *t)
{
    unsigned yeni_us = t->kapasite ? t->us + 1 : 3;   /* ilk kapasite 8 = 2^3 */
    if (yeni_us > 31)
        return false;
    size_t yeni_kap = (size_t)1 << yeni_us;
    Halka **yeni = calloc(yeni_kap, sizeof *yeni);
    if (!yeni)
        return false;

    Tablo gecici = {yeni, yeni_kap, t->adet, yeni_us};
    for (size_t i = 0; i < t->kapasite; ++i) {
        Halka *p = t->kovalar[i];
        while (p) {
            Halka *sonraki = p->sonraki;   /* eski zincirdeki yerimizi koru */
            size_t k = hash_kova(&gecici, p->anahtar);
            p->sonraki = yeni[k];          /* yeni zincirin başına ekle */
            yeni[k] = p;
            p = sonraki;
        }
    }
    free(t->kovalar);
    *t = gecici;
    return true;
}

bool hash_ekle(Tablo *t, uint32_t anahtar)
{
    if (hash_ara(t, anahtar))
        return true;
    /* Ekleme sonrası doluluk (adet+1)/kapasite > 3/4 olacaksa önce büyüt.
     * Tamsayı karşılaştırması: 4(adet+1) > 3 kapasite.
     * Böylece doluluk tam 0,75 olabilir; 0,75'i AŞAN ekleme büyütmeyi tetikler. */
    if (t->kapasite == 0 || 4 * (t->adet + 1) > 3 * t->kapasite)
        if (!buyut(t))
            return false;

    Halka *yeni = malloc(sizeof *yeni);
    if (!yeni)
        return false;
    size_t k = hash_kova(t, anahtar);
    yeni->anahtar = anahtar;
    yeni->sonraki = t->kovalar[k];         /* zincir başına ekleme: O(1) */
    t->kovalar[k] = yeni;
    ++t->adet;
    return true;
}

size_t hash_en_uzun_zincir(const Tablo *t)
{
    size_t en = 0;
    for (size_t i = 0; i < t->kapasite; ++i) {
        size_t u = 0;
        for (const Halka *p = t->kovalar[i]; p; p = p->sonraki)
            ++u;
        if (u > en)
            en = u;
    }
    return en;
}

void hash_bosalt(Tablo *t)
{
    for (size_t i = 0; i < t->kapasite; ++i) {
        Halka *p = t->kovalar[i];
        while (p) {
            Halka *sonraki = p->sonraki;
            free(p);
            p = sonraki;
        }
    }
    free(t->kovalar);
    *t = (Tablo){0};   /* aynı değişken yeniden kullanılabilir */
}
