/*
 * TurboDOS 32-bit (.386) POSIX/C99 support shims for TinyCC
 * Built against libc386 + tlink86.
 */

#include <stddef.h>
#include <stdint.h>
#include <ctype.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include "include_shim/time.h"
#include "include_shim/sys/time.h"
#include "tcc_tdos.h"

char **environ = NULL;

char *strpbrk(const char *s, const char *accept) {
    for (; *s; s++) {
        for (const char *a = accept; *a; a++) {
            if (*s == *a) return (char *)s;
        }
    }
    return NULL;
}

FILE *freopen(const char *pathname, const char *mode, FILE *stream) {
    (void)pathname; (void)mode; (void)stream;
    errno = ENOSYS;
    return NULL;
}

char *realpath(const char *path, char *resolved_path) {
    (void)path; (void)resolved_path;
    return NULL; /* libtcc.c falls back to strcmp when realpath returns NULL */
}

int execvp(const char *file, char *const argv[]) {
    (void)file; (void)argv;
    errno = ENOSYS;
    return -1;
}

/* --- Hardware x87-backed ldexpl & floating-point literal parsing --- */

long double ldexpl(long double x, int exp) {
    if (x == 0.0L || exp == 0) return x;
    long double factor = (exp > 0) ? 2.0L : 0.5L;
    int n = (exp > 0) ? exp : -exp;
    while (n > 0) {
        if (n & 1) x *= factor;
        n >>= 1;
        if (n) factor *= factor;
    }
    return x;
}

double ldexp(double x, int exp) {
    return (double)ldexpl((long double)x, exp);
}

long double strtold(const char *nptr, char **endptr) {
    const char *s = nptr;
    while (isspace((unsigned char)*s)) s++;

    int neg = 0;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') { s++; }

    long double val = 0.0L;
    int any = 0;

    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2;
        int frac_bits = 0;
        int seen_dot = 0;
        while (*s) {
            int d = -1;
            if (*s >= '0' && *s <= '9') d = *s - '0';
            else if (*s >= 'a' && *s <= 'f') d = *s - 'a' + 10;
            else if (*s >= 'A' && *s <= 'F') d = *s - 'A' + 10;
            else if (*s == '.' && !seen_dot) { seen_dot = 1; s++; continue; }
            else break;
            any = 1;
            val = val * 16.0L + (long double)d;
            if (seen_dot) frac_bits += 4;
            s++;
        }
        int exp2 = -frac_bits;
        if (any && (*s == 'p' || *s == 'P')) {
            const char *ep = s + 1;
            int eneg = 0, e = 0, eany = 0;
            if (*ep == '-') { eneg = 1; ep++; }
            else if (*ep == '+') { ep++; }
            while (*ep >= '0' && *ep <= '9') { eany = 1; e = e * 10 + (*ep++ - '0'); }
            if (eany) { exp2 += eneg ? -e : e; s = ep; }
        }
        val = ldexpl(val, exp2);
    } else {
        int exp10 = 0;
        int seen_dot = 0;
        while (*s) {
            if (*s >= '0' && *s <= '9') {
                any = 1;
                val = val * 10.0L + (long double)(*s - '0');
                if (seen_dot) exp10--;
                s++;
            } else if (*s == '.' && !seen_dot) {
                seen_dot = 1;
                s++;
            } else {
                break;
            }
        }
        if (any && (*s == 'e' || *s == 'E')) {
            const char *ep = s + 1;
            int eneg = 0, e = 0, eany = 0;
            if (*ep == '-') { eneg = 1; ep++; }
            else if (*ep == '+') { ep++; }
            while (*ep >= '0' && *ep <= '9') { eany = 1; e = e * 10 + (*ep++ - '0'); }
            if (eany) { exp10 += eneg ? -e : e; s = ep; }
        }
        if (exp10 != 0) {
            long double p10 = (exp10 > 0) ? 10.0L : 0.1L;
            int n = (exp10 > 0) ? exp10 : -exp10;
            while (n > 0) {
                if (n & 1) val *= p10;
                n >>= 1;
                if (n) p10 *= p10;
            }
        }
    }

    if (!any) {
        if (endptr) *endptr = (char *)nptr;
        return 0.0L;
    }
    if (endptr) *endptr = (char *)s;
    return neg ? -val : val;
}

double strtod(const char *nptr, char **endptr) {
    return (double)strtold(nptr, endptr);
}

float strtof(const char *nptr, char **endptr) {
    return (float)strtold(nptr, endptr);
}

/* --- Minimal time/date stubs for __DATE__ / __TIME__ --- */

time_t time(time_t *tloc) {
    time_t t = 1766745600L; /* 2025-12-26 fallback */
    if (tloc) *tloc = t;
    return t;
}

struct tm *localtime(const time_t *timep) {
    static struct tm tm_buf = {0, 0, 12, 26, 11, 125, 5, 359, 0};
    (void)timep;
    return &tm_buf;
}

int gettimeofday(struct timeval *tv, void *tz) {
    (void)tz;
    if (tv) {
        tv->tv_sec = time(NULL);
        tv->tv_usec = 0;
    }
    return 0;
}

/* --- TurboDOS CCP uppercases the command line; restore lowercase flags --- */

#undef main
int tcc_real_main(int argc, char **argv);

static void tdos_lower_str(char *s) {
    for (; *s; s++) {
        if (*s >= 'A' && *s <= 'Z')
            *s = (char)(*s - 'A' + 'a');
    }
}

static int tdos_str_eq(const char *a, const char *b) {
    return strcmp(a, b) == 0;
}

int main(int argc, char **argv) {
    int i;
    int skip_next = 0;

    for (i = 1; i < argc; i++) {
        char *a = argv[i];
        if (skip_next) {
            skip_next = 0;
            continue;
        }
        if (a[0] != '-' || a[1] == '\0')
            continue;
        if (tdos_str_eq(a, "--"))
            break;

        /* Options that remain uppercase in tcc */
        if (tdos_str_eq(a, "-E") || tdos_str_eq(a, "-M") || tdos_str_eq(a, "-MM") ||
            tdos_str_eq(a, "-MD") || tdos_str_eq(a, "-MMD") || tdos_str_eq(a, "-MP") ||
            tdos_str_eq(a, "-H") || tdos_str_eq(a, "-P")) {
            continue;
        }
        if (a[1] == 'I' || a[1] == 'D' || a[1] == 'U' || a[1] == 'L' || a[1] == 'B') {
            if (a[2] == '\0') skip_next = 1;
            continue;
        }
        if (tdos_str_eq(a, "-MF")) {
            skip_next = 1;
            continue;
        }

        /* -O without digit -> -o (output file); -O0/-O1/-O2/-O3 keep -O */
        if (a[1] == 'O') {
            if (a[2] == '\0') {
                a[1] = 'o';
                skip_next = 1;
            } else if (!(a[2] >= '0' && a[2] <= '9')) {
                a[1] = 'o';
            }
            continue;
        }

        /* -WL,... / -WP,... / -W... */
        if (a[1] == 'W') {
            if (a[2] == '\0') {
                a[1] = 'w';
            } else if (a[2] == 'L' && a[3] == ',') {
                a[2] = 'l';
            } else if (a[2] == 'P' && a[3] == ',') {
                a[2] = 'p';
            } else {
                tdos_lower_str(a + 2);
            }
            continue;
        }

        /* -C -> -c, -V -> -v, -VV -> -vv, -G -> -g, -X -> -x, -R -> -r, -S -> -S? (-s is strip) */
        if (tdos_str_eq(a, "-C") || tdos_str_eq(a, "-V") || tdos_str_eq(a, "-VV") ||
            tdos_str_eq(a, "-G") || tdos_str_eq(a, "-R") || tdos_str_eq(a, "-AR") ||
            tdos_str_eq(a, "-STATIC") || tdos_str_eq(a, "-SHARED") ||
            tdos_str_eq(a, "-NOSTDINC") || tdos_str_eq(a, "-NOSTDLIB") ||
            tdos_str_eq(a, "-RDYNAMIC") || tdos_str_eq(a, "-PTHREAD") ||
            tdos_str_eq(a, "-DUMPVERSION") || tdos_str_eq(a, "-DUMPMACHINE") ||
            tdos_str_eq(a, "-PRINT-SEARCH-DIRS") || tdos_str_eq(a, "-BENCH") ||
            tdos_str_eq(a, "-VERSION")) {
            tdos_lower_str(a + 1);
            continue;
        }
        if (tdos_str_eq(a, "-X") || tdos_str_eq(a, "-INCLUDE") || tdos_str_eq(a, "-ISYSTEM")) {
            tdos_lower_str(a + 1);
            skip_next = 1;
            continue;
        }
        if (a[1] == 'F' || a[1] == 'M' ||
            strncmp(a, "-STD=", 5) == 0 || strncmp(a, "-RUN", 4) == 0) {
            tdos_lower_str(a + 1);
            continue;
        }
    }

    return tcc_real_main(argc, argv);
}
