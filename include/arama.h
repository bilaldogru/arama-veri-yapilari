#ifndef ARAMA_H
#define ARAMA_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* dizi artan siradadir. n sifirken dizi NULL olabilir. */
bool ikili_arama(const uint32_t *dizi, size_t n, uint32_t anahtar);
#endif
