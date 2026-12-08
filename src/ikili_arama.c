#include "arama.h"

/*
 * Yarı açık aralık [sol, sag) ile ikili arama.
 *
 * Değişmez: anahtar dizide varsa indeksi [sol, sag) içindedir.
 * Her adımda aralık en az yarıya iner: T(n) = T(n/2) + O(1) => O(log n).
 *
 * Yarı açık aralığın iki faydası var:
 *  - sag = n ile başlarız; n = 0 (boş dizi, dizi == NULL) iken döngüye
 *    hiç girmeyiz ve hiçbir eleman okunmaz.
 *  - size_t işaretsizdir. Kapalı aralıkta "sag = orta - 1" orta = 0 iken
 *    SIZE_MAX'a taşardı; burada "sag = orta" olduğu için bu sorun yok.
 */
bool ikili_arama(const uint32_t *dizi, size_t n, uint32_t anahtar)
{
    size_t sol = 0, sag = n;
    while (sol < sag) {
        /* (sol + sag) / 2 büyük n'de taşabilir; bu yazım taşmaz. */
        size_t orta = sol + (sag - sol) / 2;
        if (dizi[orta] == anahtar)
            return true;          /* en iyi durum: ilk karşılaştırmada bulundu */
        if (dizi[orta] < anahtar)
            sol = orta + 1;       /* orta ve solundakiler elendi */
        else
            sag = orta;           /* orta ve sağındakiler elendi */
    }
    return false;
}
