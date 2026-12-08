CC      = cc
CFLAGS  = -std=c11 -O2 -Wall -Wextra -Wpedantic
YAPILAR = src/ikili_arama.c src/bst.c src/avl.c src/hash.c
BASLIK  = include/arama.h
VERI_URL = https://raw.githubusercontent.com/dwyl/english-words/master/words_alpha.txt

.PHONY: all test olc grafik uygulama hepsi clean

all: arama dogrula deney_bin grafik_bin uygulama_bin

# Gösterim programı: ikili arama izi, dört AVL dönmesi, hash büyümesi
arama: src/main.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude src/main.c $(YAPILAR) -o $@

dogrula: test/dogrula.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude test/dogrula.c $(YAPILAR) -o $@

deney_bin: deney/deney.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude deney/deney.c $(YAPILAR) -lm -o $@

grafik_bin: deney/grafik.c
	$(CC) $(CFLAGS) deney/grafik.c -lm -o $@

uygulama_bin: uygulama/uygulama.c $(YAPILAR) $(BASLIK)
	$(CC) $(CFLAGS) -Iinclude uygulama/uygulama.c $(YAPILAR) -o $@

veri/words_alpha.txt:
	mkdir -p veri
	curl -fL --retry 2 $(VERI_URL) -o $@.tmp && mv $@.tmp $@

test: dogrula
	./dogrula

# Ana deney (~1 dk) + küçük n deneyi + grafikler
olc: deney_bin grafik_bin
	mkdir -p sonuclar
	./deney_bin
	./deney_bin kucuk
	./grafik_bin

grafik: grafik_bin
	./grafik_bin

uygulama: uygulama_bin veri/words_alpha.txt
	mkdir -p sonuclar
	./uygulama_bin veri/words_alpha.txt 10000

hepsi: test olc uygulama

clean:
	$(RM) arama dogrula deney_bin grafik_bin uygulama_bin
