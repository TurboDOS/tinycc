# TinyCC (`TCC.386`) for TurboDOS 86 32-Bit Mode

Self-contained port of TinyCC (`TCC_TARGET_I386`) for TurboDOS 86's 32-bit Ring-3 `.386` environment (`MON32` / `LOD386.A` / `CPM386.CMD`), built against `libc386` and linked with `tlink86`.

## Design

- **Zero edits to upstream TinyCC:** All TurboDOS shims live in `turbodos386/`, so pulling from `upstream` (`https://repo.or.cz/tinycc.git`, `mob`) merges cleanly.
- **Target:** `elf32-i386` object files (`tcc -c file.c -o file.o`), linked into `.386` executables via `TLINK86.386`:
  ```text
  0A}tcc -c hello.c -o hello.o
  0A}tlink86 -o hello.386 crt0_386.o hello.o libc386.a
  0A}hello
  ```
- **Memory footprint:** ~300 KB static image inside the 2 MB Ring-3 TPA, leaving ~1.7 MB for compilation.

## Building

```sh
make -C turbodos386 LIBC386=/path/to/libc386 TLINK86=/path/to/tlink86
```
