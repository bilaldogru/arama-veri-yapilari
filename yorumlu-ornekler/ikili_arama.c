#include "arama.h"

bool ikili_arama(const uint32_t *dizi, size_t n, uint32_t anahtar)
{
    // Aradığımız değer varsa [sol, sag) içindedir. sag dizine dahil değildir.
    size_t sol = 0, sag = n;
    while (sol < sag) {
        size_t orta = sol + (sag - sol) / 2;
        if (dizi[orta] == anahtar)
            return true;
        if (dizi[orta] < anahtar)
            sol = orta + 1;  // Orta eleman da küçük, onu tekrar incelemeyiz.
        else
            sag = orta;      // Sağ sınır hariç olduğundan orta zaten elenir.
    }
    return false;  // Boş dizide de buraya hiç eleman okumadan ulaşılır.
}
