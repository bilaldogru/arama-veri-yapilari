#define _POSIX_C_SOURCE 200809L
#include "arama.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

enum { DIZI, BST, AVL, HASH };
enum { SORGU = 100000, TEKRAR = 5 };
static const char *ad[] = {"Dizi","BST","AVL","Hash"};
static const size_t boyut[] = {1000,5000,10000,20000,50000,100000,500000,1000000};

static void hata(const char *mesaj) { fprintf(stderr,"%s\n",mesaj); exit(EXIT_FAILURE); }
static void *ayir(size_t n, size_t bayt)
{
    void *p = calloc(n,bayt);
    if (!p) hata("Bellek ayrilamadi.");
    return p;
}

static double zaman(void)
{
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC,&t)) hata("Saat okunamadi.");
    return 1000.0*t.tv_sec + t.tv_nsec/1e6;
}

// Tekrarlanabilir karıştırma. Sıfır olmayan tohum xorshift32'nin şartıdır.
static uint32_t durum;
static uint32_t rastgele(void)
{
    durum ^= durum << 13;
    durum ^= durum >> 17;
    durum ^= durum << 5;
    return durum;
}
static void karistir(uint32_t *v, size_t n)
{
    while (n > 1) {
        size_t j = rastgele() % n;
        --n;
        uint32_t gecici = v[j]; v[j] = v[n]; v[n] = gecici;
    }
}

// Yığını elle tutmak, zincir biçimindeki BST'de çağrı yığınının taşmasını önler.
typedef struct { const Dugum *d; size_t seviye; } Konum;
static size_t yukseklik(const Dugum *kok, size_t n)
{
    Konum *yigin = ayir(n,sizeof *yigin);
    size_t adet = 0, en = 0;
    if (kok) yigin[adet++] = (Konum){kok,1};
    while (adet) {
        Konum k = yigin[--adet];
        if (k.seviye > en) en = k.seviye;
        if (k.d->sol) yigin[adet++] = (Konum){k.d->sol,k.seviye+1};
        if (k.d->sag) yigin[adet++] = (Konum){k.d->sag,k.seviye+1};
    }
    free(yigin);
    return en;
}

typedef struct { double ekleme, arama; size_t boy, bulunan; } Sonuc;
static Sonuc olc(int tur, const uint32_t *girdi, const uint32_t *sirali,
                 size_t n, const uint32_t *sorgu, size_t q)
{
    Dugum *kok = NULL;
    Tablo tablo = {0};
    Sonuc s = {0};
    double basla = zaman();
    if (tur != DIZI) {
        for (size_t i=0; i<n; ++i) {
            bool ok;
            if (tur == HASH) ok = hash_ekle(&tablo,girdi[i]);
            else if (tur == BST) ok = bst_ekle(&kok,girdi[i]);
            else ok = avl_ekle(&kok,girdi[i]);
            if (!ok) hata("Ekleme basarisiz.");
        }
        s.ekleme = zaman()-basla;
    }
    basla = zaman();
    for (size_t i=0; i<q; ++i) {
        if (tur == DIZI) s.bulunan += ikili_arama(sirali,n,sorgu[i]);
        else if (tur == HASH) s.bulunan += hash_ara(&tablo,sorgu[i]);
        else s.bulunan += agacta_ara(kok,sorgu[i]);
    }
    s.arama = zaman()-basla;
    if (kok) s.boy = yukseklik(kok,n);  // Zamanlamanın dışında.
    agaci_bosalt(kok);
    hash_bosalt(&tablo);
    if (s.bulunan != q/2) hata("Beklenen bulunan sayisi tutmadi.");
    return s;
}

static int sayisal(const void *a,const void *b)
{
    double x=*(const double *)a, y=*(const double *)b;
    return (x>y)-(x<y);
}

static void sentetik(void)
{
    FILE *ham=fopen("ham.csv","w"), *ozet=fopen("ozet.csv","w");
    if (!ham || !ozet) hata("CSV acilamadi.");
    fputs("yapi,girdi,n,tekrar,tohum,ekleme_ms,arama_ms,yukseklik,bulunan\n",ham);
    fputs("yapi,girdi,n,medyan_ekleme_ms,medyan_arama_ms,ekleme_orani,arama_orani\n",ozet);
    for (size_t b=0; b<sizeof boyut/sizeof *boyut; ++b) {
        size_t n=boyut[b];
        uint32_t *sirali=ayir(n,sizeof *sirali), *v=ayir(n,sizeof *v);
        uint32_t *q=ayir(SORGU,sizeof *q);
        // Benzersiz çift anahtarları bir kez sıraya koyuyoruz. Tek sayılar kesinlikle yok.
        for (size_t i=0; i<n; ++i) sirali[i]=(uint32_t)(2*i);
        for (int artan=0; artan<=1; ++artan) {
            const char *sira=artan ? "artan":"rastgele";
            double ek[4][TEKRAR], ar[4][TEKRAR];
            for (int r=0; r<TEKRAR; ++r) {
                uint32_t tohum=173u+1009u*r+(uint32_t)n;
                durum=tohum;
                memcpy(v,sirali,n*sizeof *v);
                if (!artan) karistir(v,n);
                durum=tohum+17;
                for (size_t i=0; i<SORGU; ++i)
                    q[i]=sirali[rastgele()%n]+(i%2);
                karistir(q,SORGU);
                for (int tur=DIZI; tur<=HASH; ++tur) {
                    if ((n==20000 && !(artan && tur==BST)) ||
                        (artan && tur==BST && n>20000)) continue;
                    Sonuc s=olc(tur,v,sirali,n,q,SORGU);
                    ek[tur][r]=s.ekleme; ar[tur][r]=s.arama;
                    fprintf(ham,"%s,%s,%zu,%d,%u,",ad[tur],sira,n,r+1,tohum);
                    if (tur!=DIZI) fprintf(ham,"%.8f",s.ekleme);
                    fprintf(ham,",%.8f,",s.arama);
                    if (s.boy) fprintf(ham,"%zu",s.boy);
                    fprintf(ham,",%zu\n",s.bulunan);
                }
            }
            for (int tur=DIZI; tur<=HASH; ++tur) {
                if ((n==20000 && !(artan && tur==BST)) ||
                    (artan && tur==BST && n>20000)) continue;
                qsort(ek[tur],TEKRAR,sizeof(double),sayisal);
                qsort(ar[tur],TEKRAR,sizeof(double),sayisal);
                double e=ek[tur][TEKRAR/2], a=ar[tur][TEKRAR/2];
                double adim=tur==HASH ? 1 : (tur==BST && artan ? (double)n : log2(n));
                fprintf(ozet,"%s,%s,%zu,",ad[tur],sira,n);
                if (tur!=DIZI) fprintf(ozet,"%.8f",e);
                fprintf(ozet,",%.8f,",a);
                if (tur!=DIZI) fprintf(ozet,"%.12g",e/(n*adim));
                fprintf(ozet,",%.12g\n",a/(SORGU*adim));
            }
        }
        free(q); free(v); free(sirali);
    }
    int hata1=fclose(ham), hata2=fclose(ozet);
    if (hata1 || hata2) hata("CSV kaydedilemedi.");
}

static void uygulama(const char *yol)
{
    enum { LIMIT=0x110000, Q=1000 };
    FILE *f=fopen(yol,"r");
    if (!f) hata("DerivedAge dosyasi acilamadi.");
    bool *var=ayir(LIMIT,sizeof *var);
    char satir[1024];
    // UCD dosyasındaki tekil kodları ve iki uç dahil aralıkları aç.
    while (fgets(satir,sizeof satir,f)) {
        if (satir[0]=='#' || satir[0]=='\n') continue;
        unsigned ilk, son;
        char *ayrac=strchr(satir,';');
        if (!ayrac) hata("Gecersiz Unicode satiri.");
        *ayrac='\0';
        if (sscanf(satir,"%x..%x",&ilk,&son)!=2) {
            if (sscanf(satir,"%x",&ilk)!=1) hata("Gecersiz kod.");
            son=ilk;
        }
        if (ilk>son || son>=LIMIT) hata("Gecersiz aralik.");
        for (unsigned k=ilk;k<=son;++k) var[k]=true;
    }
    if (ferror(f)) hata("Veri okunamadi.");
    fclose(f);
    uint32_t *sirali=ayir(LIMIT,sizeof *sirali), q[Q];
    size_t n=0;
    for (unsigned k=0;k<LIMIT;++k) if (var[k]) sirali[n++]=k;
    if (n<100000 || n==LIMIT) hata("Veri kumesi uygun degil.");
    durum=769;
    for (size_t i=0;i<Q;i+=2) {
        q[i]=sirali[rastgele()%n];
        do { q[i+1]=rastgele()%LIMIT; } while (var[q[i+1]]);
    }
    karistir(q,Q);
    uint32_t *v=ayir(n,sizeof *v);
    memcpy(v,sirali,n*sizeof *v);
    karistir(v,n);
    puts("yapi,kayit,sorgu,bulunan,arama_ms");
    for (int t=DIZI;t<=HASH;++t) {
        Sonuc s=olc(t,v,sirali,n,q,Q);
        printf("%s,%zu,%d,%zu,%.8f\n",ad[t],n,Q,s.bulunan,s.arama);
    }
    free(v); free(sirali); free(var);
}

int main(int argc,char **argv)
{
    if (argc==1) sentetik();
    else if (argc==2) uygulama(argv[1]);
    else hata("Kullanim: ./deney [DerivedAge.txt]");
    return 0;
}
