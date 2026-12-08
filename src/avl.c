#include "arama.h"

/*
 * AVL ağacı: her düğümde |yükseklik(sol) - yükseklik(sag)| <= 1.
 *
 * Ekleme BST gibi aşağı iner; geri dönerken (özyinelemenin dönüş yolunda)
 * her atanın yüksekliği güncellenir. Denge farkı 2 olan ilk ata bulunduğunda
 * en fazla iki dönme ile yükseklik ekleme öncesine iner; bu yüzden eklemede
 * yukarıdaki atalarda başka dönme gerekmez.
 *
 * Özyineleme derinliği ağaç yüksekliği kadardır: h <= 1,44 log2(n+2),
 * n = 1.000.000 için bile en fazla ~28 çağrı.
 */

static int boy(const Dugum *d)
{
    return d ? d->yukseklik : 0;
}

static void guncelle(Dugum *d)
{
    int s = boy(d->sol), g = boy(d->sag);
    d->yukseklik = 1 + (s > g ? s : g);
}

/*      ust            yeni
 *     /   \          /    \
 *   yeni   C   =>   A     ust
 *   /  \                 /   \
 *  A    B               B     C        (sağa dönme; LL durumunu düzeltir)
 * B'deki anahtarlar yeni ile ust arasındadır; ust'un soluna taşınır. */
static Dugum *saga_don(Dugum *ust)
{
    Dugum *yeni = ust->sol;
    ust->sol = yeni->sag;
    yeni->sag = ust;
    guncelle(ust);     /* önce aşağı inen düğüm, */
    guncelle(yeni);    /* sonra onun üstündeki yeni kök */
    return yeni;
}

/* Ayna görüntüsü: sola dönme; RR durumunu düzeltir. */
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

    if (!avl_ekle(anahtar < d->anahtar ? &d->sol : &d->sag, anahtar))
        return false;
    guncelle(d);

    int fark = boy(d->sol) - boy(d->sag);
    if (fark > 1) {                        /* sol taraf ağır */
        if (anahtar > d->sol->anahtar)     /* LR: yeni anahtar sol çocuğun SAĞINDA */
            d->sol = sola_don(d->sol);     /*     önce dirseği düzleştir -> LL */
        *kok = saga_don(d);                /* LL */
    } else if (fark < -1) {                /* sağ taraf ağır */
        if (anahtar < d->sag->anahtar)     /* RL: yeni anahtar sağ çocuğun SOLUNDA */
            d->sag = saga_don(d->sag);     /*     önce dirseği düzleştir -> RR */
        *kok = sola_don(d);                /* RR */
    }
    return true;
}
