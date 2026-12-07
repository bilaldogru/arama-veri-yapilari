#include "arama.h"
#include <stdlib.h>

bool hash_ara(const Tablo *t, uint32_t anahtar)
{
    if (!t->kapasite)
        return false;
    // Aynı kalanı veren sayılar aynı kovadaki zincirde saklanır.
    for (Halka *p = t->kovalar[anahtar % t->kapasite]; p; p = p->sonraki)
        if (p->anahtar == anahtar)
            return true;
    return false;
}

static bool buyut(Tablo *t)
{
    if (t->kapasite > SIZE_MAX / 2)
        return false;
    size_t kapasite = t->kapasite ? 2 * t->kapasite : 8;
    Halka **kovalar = calloc(kapasite, sizeof *kovalar);
    if (!kovalar)
        return false;
    for (size_t i = 0; i < t->kapasite; ++i) {
        Halka *p = t->kovalar[i];
        while (p) {
            Halka *sonraki = p->sonraki;  // Eski zincirdeki yerimizi kaybetme.
            size_t kova = p->anahtar % kapasite;
            p->sonraki = kovalar[kova];
            kovalar[kova] = p;
            p = sonraki;
        }
    }
    free(t->kovalar);  // Halkalar yeni kovalarda yaşamaya devam eder.
    t->kovalar = kovalar;
    t->kapasite = kapasite;
    return true;
}

bool hash_ekle(Tablo *t, uint32_t anahtar)
{
    if (hash_ara(t, anahtar))
        return true;
    Halka *yeni = malloc(sizeof *yeni);
    if (!yeni)
        return false;
    // Kapasite 8 ile başlar ve ikiye katlanır. 3/4'e ulaşıldıysa
    // sıradaki yeni anahtar eşiği aşacaktır.
    if (t->adet == t->kapasite - t->kapasite / 4 && !buyut(t)) {
        free(yeni);
        return false;
    }
    size_t kova = anahtar % t->kapasite;
    *yeni = (Halka){.anahtar = anahtar, .sonraki = t->kovalar[kova]};
    t->kovalar[kova] = yeni;
    ++t->adet;
    return true;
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
    *t = (Tablo){0};  // Aynı tablo tekrar kullanılabilir.
}
