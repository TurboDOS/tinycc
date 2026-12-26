# TinyCC (`TCC.386`) for TurboDOS 86 32-Bit Mode

Port of TinyCC (`TCC_TARGET_I386`) for TurboDOS 86's 32-bit Ring-3 `.386` environment (`MON32` / `LOD386.A` / `CPM386.CMD`), built against `libc386` and linked with `tlink86`.

## Prebuilt Executable & User Guide

- **Executable:** [`TCC.386`](TCC.386) — copy to TurboDOS drive `A:` alongside `TLINK86.386`, `CRT0_386.O`, `LIBC386.A`, and `A:\INC\*.H`.
- **User Guide:** [`TCC386.md`](TCC386.md) — operation, options, linking, and differences under TurboDOS.

## Quick Usage on TurboDOS 386

```text
0A}TCC -c TCCTEST.C -o TCCTEST.O
0A}TLINK86 -o TCCTEST.386 CRT0_386.O TCCTEST.O LIBC386.A
0A}TCCTEST
```

## Repo Layout

- `turbodos386/` — self-contained TurboDOS build, config, and POSIX/C99 shims (`tcc_tdos.c`, `tcc_tdos.h`, `include_shim/`).
- `tcc.h` — adds `#elif defined(__TURBODOS__)` (5 lines) for case-insensitive paths (`strcasecmp`), `;` path separator, and `\` + `/` directory separators. All other upstream TinyCC files are unmodified so `git fetch upstream && git merge upstream/mob` stays clean.

## Building

```sh
make -C turbodos386 LIBC386=/path/to/libc386 TLINK86=/path/to/tlink86
```
