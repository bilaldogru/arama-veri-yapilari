CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
SOURCES = $(wildcard src/*.c)

arama: $(SOURCES) include/arama.h
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(SOURCES) -o $@

.PHONY: clean
clean:
	$(RM) arama
