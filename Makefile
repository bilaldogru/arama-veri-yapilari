# Arama veri yapıları — derleme ve çalıştırma hedefleri
#   make            tüm programları derler
#   make test       otomatik doğrulama testini çalıştırır
#   make olc        ana deney + küçük n deneyi + grafikler (sonuclar/)
#   make uygulama   sözcük listesini indirir ve yazım denetimi uygulamasını çalıştırır
#   make hepsi      test + olc + uygulama
#   make temizle    derlenmiş programları siler

CC      = cc
CFLAGS  = -std=c11 -O2 -Wall -Wextra -Wpedantic
YAPILAR = src/ikili_arama.c src/bst.c src/avl.c src/ozet.c
BASLIK  = include/arama.h
VERI_ADRESI = https://raw.githubusercontent.com/dwyl/english-words/master/words_alpha.txt

PROGRAMLAR = arama dogrula olcum cizim yazim_denetimi

.PHONY: all test olc grafik uygulama hepsi temizle clean

all: $(PROGRAMLAR)

# Gösterim programı: ikili arama izi, dört AVL dönmesi, özet tablosunun büyümesi
arama: src/main.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude src/main.c $(YAPILAR) -o $@

# Otomatik doğrulama testi
dogrula: test/dogrula.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude test/dogrula.c $(YAPILAR) -o $@

# Ölçüm programı
olcum: deney/deney.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude deney/deney.c $(YAPILAR) -lm -o $@

# CSV -> SVG grafik programı
cizim: deney/grafik.c
	$(CC) $(CFLAGS) deney/grafik.c -lm -o $@

# Sözcük listesi uygulaması
yazim_denetimi: uygulama/uygulama.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude uygulama/uygulama.c $(YAPILAR) -o $@

veri/words_alpha.txt:
	mkdir -p veri
	curl -fL --retry 2 $(VERI_ADRESI) -o $@.gecici && mv $@.gecici $@

test: dogrula
	./dogrula

olc: olcum cizim
	mkdir -p sonuclar
	./olcum
	./olcum kucuk
	./cizim

grafik: cizim
	./cizim

uygulama: yazim_denetimi veri/words_alpha.txt
	mkdir -p sonuclar
	./yazim_denetimi veri/words_alpha.txt 10000

hepsi: test olc uygulama

temizle:
	$(RM) $(PROGRAMLAR)

clean: temizle
