#include "arama.h"

static size_t boy(const Dugum *d)
{
    return d ? d->yukseklik : 0;  // Boş alt ağacın yüksekliği sıfırdır.
}

static void guncelle(Dugum *d)
{
    size_t sol = boy(d->sol), sag = boy(d->sag);
    d->yukseklik = 1 + (sol > sag ? sol : sag);
}

static Dugum *saga_don(Dugum *ust)
{
    Dugum *yeni = ust->sol;
    ust->sol = yeni->sag;  // İki anahtar arasındaki değerler eski kökün solunda kalır.
    yeni->sag = ust;
    guncelle(ust);         // Önce aşağı inen düğüm, sonra ona bağlı yeni kök.
    guncelle(yeni);
    return yeni;
}

static Dugum *sola_don(Dugum *ust)
{
    Dugum *yeni = ust->sag;
    ust->sag = yeni->sol;
    yeni->sol = ust;
    guncelle(ust);
    guncelle(yeni);
    return yeni;
}

bool avl_ekle(Dugum **kok, uint32_t anahtar)
{
    Dugum *d = *kok;
    if (!d) {
        *kok = dugum_olustur(anahtar);
        return *kok != NULL;
    }
    if (anahtar == d->anahtar)
        return true;
    // Önce uygun alt ağaca ekle. Bellek ayrılamadıysa durumu çağırana bildir.
    Dugum **dal = anahtar < d->anahtar ? &d->sol : &d->sag;
    if (!avl_ekle(dal, anahtar))
        return false;
    guncelle(d);

    if (boy(d->sol) > boy(d->sag) + 1) {
        if (anahtar > d->sol->anahtar)
            d->sol = sola_don(d->sol);  // LR: önce içteki dirseği düzelt.
        *kok = saga_don(d);              // LL veya düzeltilmiş LR.
    } else if (boy(d->sag) > boy(d->sol) + 1) {
        if (anahtar < d->sag->anahtar)
            d->sag = saga_don(d->sag);  // RL: sağ çocuğu önce sağa döndür.
        *kok = sola_don(d);              // RR veya düzeltilmiş RL.
    }
    return true;
}
