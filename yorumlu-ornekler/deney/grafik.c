#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Özet CSV'deki medyanları okur. Logaritmik eksenlerde her adım on kattır.
typedef struct {
    char yapi[16], sira[16];
    size_t n;
    double ekleme, arama;
} Nokta;
static const char *ad[]={"Dizi","BST","AVL","Hash"};
static const char *renk[]={"#2862a3","#b54136","#298158","#764599"};

static void ciz(const Nokta *v,size_t adet,const char *sira,int ekle)
{
    char dosya[64];
    snprintf(dosya,sizeof dosya,"%s-%s.svg",sira,ekle?"ekleme":"arama");
    FILE *f=fopen(dosya,"w");
    if (!f) { perror(dosya); exit(1); }
    double alt=100,ust=-100;
    for (size_t i=0;i<adet;++i) {
        double t=ekle?v[i].ekleme:v[i].arama;
        if (strcmp(v[i].sira,sira) || t<=0) continue;
        alt=fmin(alt,floor(log10(t))); ust=fmax(ust,ceil(log10(t)));
    }
    if (ust<=alt) ust=alt+1;
    fprintf(f,"<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 760 440'><rect width='760' height='440' fill='white'/><g font-family='sans-serif' font-size='14'><text x='80' y='28' font-size='20'>%s ekleme sırası · %s süresi (ms)</text>",sira,ekle?"kurulum":"100.000 sorgu");
    for (int e=(int)alt;e<=(int)ust;++e) {
        double y=350-280*(e-alt)/(ust-alt);
        fprintf(f,"<path d='M80 %.1f H700' stroke='#ddd'/><text x='68' y='%.1f' text-anchor='end'>%g</text>",y,y+4,pow(10,e));
    }
    for (int e=3;e<=6;++e) {
        double x=80+(e-3)*200;
        fprintf(f,"<text x='%.1f' y='375' text-anchor='middle'>%.0f</text>",x,pow(10,e));
    }
    fputs("<text x='380' y='405'>Anahtar sayısı (n)</text>",f);
    for (int k=0;k<4;++k) {
        if (ekle && k==0) continue;
        fprintf(f,"<text x='%d' y='53' fill='%s'>%s</text>",80+100*k,renk[k],ad[k]);
        double once_x=0,once_y=0;
        for (size_t i=0;i<adet;++i) {
            if (strcmp(v[i].sira,sira) || strcmp(v[i].yapi,ad[k])) continue;
            double t=ekle?v[i].ekleme:v[i].arama;
            if (t<=0) continue;
            double x=80+200*(log10(v[i].n)-3), y=350-280*(log10(t)-alt)/(ust-alt);
            if (once_x) fprintf(f,"<path d='M%.2f %.2f L%.2f %.2f' stroke='%s' fill='none'/>",once_x,once_y,x,y,renk[k]);
            fprintf(f,"<circle cx='%.2f' cy='%.2f' r='3' fill='%s'><title>n=%zu, %.5g ms</title></circle>",x,y,renk[k],v[i].n,t);
            once_x=x; once_y=y;
        }
    }
    fputs("</g></svg>\n",f);
    if (fclose(f)) { perror(dosya); exit(1); }
}

int main(void)
{
    Nokta v[64];
    size_t adet=0;
    FILE *f=fopen("ozet.csv","r");
    char satir[512];
    if (!f || !fgets(satir,sizeof satir,f)) return 1;
    while (fgets(satir,sizeof satir,f)) {
        // Boş ekleme sütununu koru; strtok ardışık virgülleri birleştirirdi.
        char *alan[5], *p=satir;
        for (int j=0;j<5;++j) {
            alan[j]=p;
            p=strchr(p,',');
            if (!p) return 1;
            *p++=0;
        }
        if (adet>=64) return 1;
        Nokta *k=&v[adet++];
        snprintf(k->yapi,sizeof k->yapi,"%s",alan[0]);
        snprintf(k->sira,sizeof k->sira,"%s",alan[1]);
        k->n=strtoul(alan[2],NULL,10);
        k->ekleme=atof(alan[3]); k->arama=atof(alan[4]);
    }
    fclose(f);
    ciz(v,adet,"artan",0); ciz(v,adet,"artan",1);
    ciz(v,adet,"rastgele",0); ciz(v,adet,"rastgele",1);
}
