CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
ORTAK = ../ikili_arama.c ../bst.c ../avl.c ../hash.c
all: deney dogrula grafik

deney: deney.c $(ORTAK) ../arama.h
	$(CC) $(CFLAGS) -I.. deney.c $(ORTAK) -lm -o $@

dogrula: dogrula.c $(ORTAK) ../arama.h
	$(CC) $(CFLAGS) -I.. dogrula.c $(ORTAK) -o $@

grafik: grafik.c
	$(CC) $(CFLAGS) grafik.c -lm -o $@

DerivedAge.txt:
	curl -fL --retry 2 https://www.unicode.org/Public/15.1.0/ucd/DerivedAge.txt -o $@.tmp
	mv $@.tmp $@

.PHONY: test olc uygulama
test: dogrula
	./dogrula

olc: deney grafik
	./deney
	./grafik

uygulama: deney DerivedAge.txt
	./deney DerivedAge.txt
