CC     ?= gcc
CFLAGS ?= -std=gnu17 -O2 -Wall -Wextra

SRCS := $(wildcard Assignment*.c)
BINS := $(patsubst %.c,bin/%,$(SRCS))

.PHONY: all clean

all: $(BINS)

bin/%: %.c | bin
	$(CC) $(CFLAGS) -o $@ $<

bin:
	mkdir -p bin

clean:
	rm -rf bin
