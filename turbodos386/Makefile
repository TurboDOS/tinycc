# Build TCC.386 for TurboDOS 86 32-bit (.386) environment
#
# Usage:
#   make LIBC386=/path/to/libc386 TLINK86=/path/to/tlink86

LIBC386 ?= /tmp/tdos_tools/libc386
TLINK86 ?= /tmp/tdos_tools/tlink86/tlink86

CC      := gcc
CFLAGS  := -Os -m32 -march=i386 -D__TURBODOS__ -ffreestanding -nostdinc -nostdlib \
           -fno-pic -fno-pie -fno-builtin -fno-stack-protector \
           -fno-asynchronous-unwind-tables -fno-unwind-tables \
           -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare \
           -Wno-implicit-fallthrough -Wno-missing-field-initializers -Wno-type-limits

INCS    := -Iinclude_shim -I$(LIBC386)/include -I..

all: TCC.386

c2str: ../conftest.c
	$(CC) -DC2STR $< -o $@

include_shim/tccdefs_.h: ../include/tccdefs.h c2str
	./c2str $< $@

tcc.o: ../tcc.c ../libtcc.c ../tcc.h include_shim/config.h include_shim/tccdefs_.h tcc_tdos.h
	$(CC) $(CFLAGS) $(INCS) -include tcc_tdos.h -c ../tcc.c -o $@

tcc_tdos.o: tcc_tdos.c tcc_tdos.h
	$(CC) $(CFLAGS) $(INCS) -std=c99 -c tcc_tdos.c -o $@

TCC.386: tcc.o tcc_tdos.o $(LIBC386)/crt0_386.o $(LIBC386)/libc386.a
	$(TLINK86) -m 1024 -o $@ $(LIBC386)/crt0_386.o tcc.o tcc_tdos.o $(LIBC386)/libc386.a

clean:
	rm -f c2str include_shim/tccdefs_.h tcc.o tcc_tdos.o TCC.386

.PHONY: all clean
