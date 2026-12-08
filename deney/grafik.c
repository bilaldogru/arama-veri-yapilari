/*
 * sonuclar/ozet.csv ve sonuclar/kucuk.csv dosyalarından SVG grafik üretir.
 * Eksenler logaritmiktir (her ana çizgi 10 kat). Noktalar 5 tekrarın
 * medyanı, dikey çubuklar en küçük-en büyük ölçüm aralığıdır.
 *
 *   ./cizim   -> sonuclar/{rastgele,artan}-{ekleme,arama}.svg,
 *               sonuclar/yukseklik.svg, sonuclar/kucuk-arama.svg
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EN_COK_NOKTA 32
#define EN_COK_SERI 8

typedef struct {
    const char *ad, *renk;
    int kesikli;
    size_t adet;
    double x[EN_COK_NOKTA], y[EN_COK_NOKTA], alt[EN_COK_NOKTA], ust[EN_COK_NOKTA];
} Seri;

typedef struct {
    char yapi[8], girdi[12];
    double n, e_med, e_min, e_max, a_med, a_min, a_max, boy;
} Satir;

static const char *RENK[] = {"#1f5fa8", "#c0392b", "#1e8449", "#7d3c98", "#7f8c8d", "#b9770e"};
static const char *YAPI[] = {"Dizi", "BST", "AVL", "Özet"};
static const char *ETIKET[] = {"Sıralı dizi", "BST", "AVL", "Özet tablosu"};

static void hata(const char *m) { fprintf(stderr, "%s\n", m); exit(EXIT_FAILURE); }

/* Eksen etiketi Türkçe yazımla: 1.000.000 ve 0,01 */
static const char *etiket(double v)
{
    static char b[2][32];
    static int sira;
    char *o = b[sira ^= 1], tmp[32];
    if (v >= 1) {
        snprintf(tmp, sizeof tmp, "%.0f", v);
        size_t L = strlen(tmp), k = 0;
        for (size_t i = 0; i < L; ++i) {
            if (i && (L - i) % 3 == 0) o[k++] = '.';
            o[k++] = tmp[i];
        }
        o[k] = 0;
    } else {
        snprintf(o, 32, "%g", v);
        for (char *c = o; *c; ++c) if (*c == '.') *c = ',';
    }
    return o;
}

/* Boş alanları koruyan basit CSV bölücü */
static int bol(char *s, char **alan, int en_cok)
{
    int k = 0;
    alan[k++] = s;
    for (; *s && k < en_cok; ++s)
        if (*s == ',') { *s = 0; alan[k++] = s + 1; }
        else if (*s == '\n' || *s == '\r') *s = 0;
    for (; *s; ++s) if (*s == '\n' || *s == '\r') *s = 0;
    return k;
}
static double sayi(const char *s) { return *s ? atof(s) : NAN; }

static void ciz(const char *dosya, const char *baslik, const char *yeksen,
                const Seri *s, int seri_sayisi)
{
    double xmin = INFINITY, xmax = -INFINITY, ymin = INFINITY, ymax = -INFINITY;
    for (int i = 0; i < seri_sayisi; ++i)
        for (size_t j = 0; j < s[i].adet; ++j) {
            xmin = fmin(xmin, s[i].x[j]); xmax = fmax(xmax, s[i].x[j]);
            double lo = isnan(s[i].alt[j]) ? s[i].y[j] : s[i].alt[j];
            double hi = isnan(s[i].ust[j]) ? s[i].y[j] : s[i].ust[j];
            ymin = fmin(ymin, lo); ymax = fmax(ymax, hi);
        }
    double lx0 = floor(log10(xmin)), lx1 = ceil(log10(xmax));
    double ly0 = floor(log10(ymin)), ly1 = ceil(log10(ymax));
    if (ly1 <= ly0) ly1 = ly0 + 1;
    const double L = 90, R = 760, T = 60, B = 420;   /* çizim alanı */
#define PX(v) (L + (R - L) * (log10(v) - lx0) / (lx1 - lx0))
#define PY(v) (B - (B - T) * (log10(v) - ly0) / (ly1 - ly0))

    FILE *f = fopen(dosya, "w");
    if (!f) hata(dosya);
    fprintf(f, "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1010 480' width='1010' height='480'>"
               "<rect width='1010' height='480' fill='white'/>"
               "<g font-family='DejaVu Sans, Arial, sans-serif' font-size='13' fill='#222'>"
               "<text x='%g' y='30' font-size='17' font-weight='bold'>%s</text>", L, baslik);
    for (double e = ly0; e <= ly1 + 1e-9; ++e) {          /* yatay ızgara */
        for (int m = 2; m <= 9 && e < ly1; ++m) {
            double y = PY(m * pow(10, e));
            fprintf(f, "<path d='M%g %.1f H%g' stroke='#f0f0f0'/>", L, y, R);
        }
        double y = PY(pow(10, e));
        fprintf(f, "<path d='M%g %.1f H%g' stroke='#cfcfcf'/><text x='%g' y='%.1f' text-anchor='end'>%s</text>",
                L, y, R, L - 8, y + 4, etiket(pow(10, e)));
    }
    for (double e = lx0; e <= lx1 + 1e-9; ++e) {          /* dikey ızgara */
        double x = PX(pow(10, e));
        fprintf(f, "<path d='M%.1f %g V%g' stroke='#cfcfcf'/><text x='%.1f' y='%g' text-anchor='middle'>%s</text>",
                x, T, B, x, B + 20, etiket(pow(10, e)));
    }
    fprintf(f, "<text x='%g' y='%g' text-anchor='middle'>Anahtar sayısı n (log ölçek)</text>", (L + R) / 2, B + 45);
    fprintf(f, "<text transform='translate(22 %g) rotate(-90)' text-anchor='middle'>%s</text>", (T + B) / 2, yeksen);

    for (int i = 0; i < seri_sayisi; ++i) {
        const Seri *z = &s[i];
        fprintf(f, "<path fill='none' stroke='%s' stroke-width='2.2'%s d='", z->renk,
                z->kesikli ? " stroke-dasharray='6 4'" : "");
        for (size_t j = 0; j < z->adet; ++j)
            fprintf(f, "%c%.1f %.1f", j ? 'L' : 'M', PX(z->x[j]), PY(z->y[j]));
        fputs("'/>", f);
        for (size_t j = 0; j < z->adet; ++j) {
            double x = PX(z->x[j]);
            if (!isnan(z->alt[j]))
                fprintf(f, "<path d='M%.1f %.1f V%.1f M%.1f %.1f h8 M%.1f %.1f h8' stroke='%s'/>",
                        x, PY(z->alt[j]), PY(z->ust[j]), x - 4, PY(z->alt[j]), x - 4, PY(z->ust[j]), z->renk);
            if (!z->kesikli)
                fprintf(f, "<circle cx='%.1f' cy='%.1f' r='3.5' fill='%s'/>", x, PY(z->y[j]), z->renk);
        }
        double ly = T + 10 + 24 * i;                        /* açıklama kutusu */
        fprintf(f, "<path d='M780 %.1f h30' stroke='%s' stroke-width='3'%s/><text x='818' y='%.1f'>%s</text>",
                ly, z->renk, z->kesikli ? " stroke-dasharray='6 4'" : "", ly + 4, z->ad);
    }
    fputs("</g></svg>\n", f);
    if (fclose(f)) hata(dosya);
#undef PX
#undef PY
}

int main(void)
{
    static Satir v[128];
    size_t adet = 0;
    char satir[1024], *a[20];
    FILE *f = fopen("sonuclar/ozet.csv", "r");
    if (!f || !fgets(satir, sizeof satir, f)) hata("sonuclar/ozet.csv okunamadı (önce ./olcum çalıştırın).");
    while (fgets(satir, sizeof satir, f) && adet < 128) {
        if (bol(satir, a, 20) < 10) continue;
        Satir *s = &v[adet++];
        snprintf(s->yapi, sizeof s->yapi, "%s", a[0]);
        snprintf(s->girdi, sizeof s->girdi, "%s", a[1]);
        s->n = sayi(a[2]);
        s->e_med = sayi(a[3]); s->e_min = sayi(a[4]); s->e_max = sayi(a[5]);
        s->a_med = sayi(a[6]); s->a_min = sayi(a[7]); s->a_max = sayi(a[8]);
        s->boy = sayi(a[9]);
    }
    fclose(f);

    const char *girdiler[] = {"rastgele", "artan"};
    for (int g = 0; g < 2; ++g)
        for (int islem = 0; islem < 2; ++islem) {      /* 0 ekleme, 1 arama */
            Seri s[4] = {{0}};
            int k = 0;
            for (int y = islem ? 0 : 1; y < 4; ++y) {
                Seri *z = &s[k];
                z->ad = ETIKET[y]; z->renk = RENK[y];
                for (size_t i = 0; i < adet; ++i) {
                    if (strcmp(v[i].yapi, YAPI[y]) || strcmp(v[i].girdi, girdiler[g])) continue;
                    double m = islem ? v[i].a_med : v[i].e_med;
                    if (isnan(m) || m <= 0) continue;
                    z->x[z->adet] = v[i].n; z->y[z->adet] = m;
                    z->alt[z->adet] = islem ? v[i].a_min : v[i].e_min;
                    z->ust[z->adet] = islem ? v[i].a_max : v[i].e_max;
                    ++z->adet;
                }
                if (z->adet) ++k;
            }
            char dosya[64], baslik[128];
            snprintf(dosya, sizeof dosya, "sonuclar/%s-%s.svg", girdiler[g], islem ? "arama" : "ekleme");
            snprintf(baslik, sizeof baslik, "%s sırayla ekleme: %s",
                     g ? "Artan" : "Rastgele", islem ? "100.000 sorgunun toplam arama süresi"
                                                      : "n anahtarın toplam ekleme süresi");
            ciz(dosya, baslik, islem ? "Toplam arama süresi (ms)" : "Toplam ekleme süresi (ms)", s, k);
        }

    /* Yükseklik grafiği + kuramsal sınırlar */
    Seri h[6] = {{0}};
    const char *had[] = {"BST rastgele", "BST artan (= n)", "AVL rastgele", "AVL artan"};
    for (int i = 0; i < 4; ++i) {
        static const char *hrenk[] = {"#c0392b", "#e59866", "#1e8449", "#58d68d"};
        h[i].ad = had[i];
        h[i].renk = hrenk[i];
        const char *yp = i < 2 ? "BST" : "AVL", *gr = (i % 2) ? "artan" : "rastgele";
        for (size_t j = 0; j < adet; ++j)
            if (!strcmp(v[j].yapi, yp) && !strcmp(v[j].girdi, gr) && !isnan(v[j].boy)) {
                h[i].x[h[i].adet] = v[j].n; h[i].y[h[i].adet] = v[j].boy;
                h[i].alt[h[i].adet] = h[i].ust[h[i].adet] = NAN; ++h[i].adet;
            }
    }
    h[4].ad = "AVL üst sınırı 1,44·log₂n"; h[4].renk = "#555"; h[4].kesikli = 1;
    h[5].ad = "alt sınır ⌈log₂(n+1)⌉"; h[5].renk = "#aaa"; h[5].kesikli = 1;
    const double ns[] = {1000, 5000, 10000, 20000, 50000, 100000, 500000, 1000000};
    for (int j = 0; j < 8; ++j) {
        h[4].x[j] = h[5].x[j] = ns[j];
        h[4].y[j] = 1.4405 * log2(ns[j] + 2) - 0.3277;
        h[5].y[j] = ceil(log2(ns[j] + 1));
        h[4].alt[j] = h[4].ust[j] = h[5].alt[j] = h[5].ust[j] = NAN;
    }
    h[4].adet = h[5].adet = 8;
    ciz("sonuclar/yukseklik.svg", "Ağaç yüksekliği (düğüm sayısıyla)", "Yükseklik (log ölçek)", h, 6);

    /* Küçük n: sorgu başına süre */
    f = fopen("sonuclar/kucuk.csv", "r");
    if (f && fgets(satir, sizeof satir, f)) {
        Seri k[4] = {{0}};
        for (int y = 0; y < 4; ++y) { k[y].ad = ETIKET[y]; k[y].renk = RENK[y]; }
        while (fgets(satir, sizeof satir, f)) {
            if (bol(satir, a, 4) < 4) continue;
            for (int y = 0; y < 4; ++y)
                if (!strcmp(a[0], YAPI[y]) && k[y].adet < EN_COK_NOKTA) {
                    Seri *z = &k[y];
                    z->x[z->adet] = atof(a[1]); z->y[z->adet] = atof(a[3]);
                    z->alt[z->adet] = z->ust[z->adet] = NAN; ++z->adet;
                }
        }
        fclose(f);
        ciz("sonuclar/kucuk-arama.svg", "Küçük n: sorgu başına ortalama arama süresi (rastgele ekleme)",
            "Sorgu başına süre (ns)", k, 4);
    }
    puts("SVG grafikler sonuclar/ klasörüne yazıldı.");
    return 0;
}
