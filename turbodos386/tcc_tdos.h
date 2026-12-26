/* Extra declarations needed by TinyCC on top of libc386 */
#ifndef _TCC_TDOS_H
#define _TCC_TDOS_H

#include <stddef.h>
#include <stdio.h>

extern char **environ;

char *strpbrk(const char *s, const char *accept);
FILE *freopen(const char *pathname, const char *mode, FILE *stream);
char *realpath(const char *path, char *resolved_path);
int execvp(const char *file, char *const argv[]);

double strtod(const char *nptr, char **endptr);
float strtof(const char *nptr, char **endptr);
long double strtold(const char *nptr, char **endptr);
long double ldexpl(long double x, int exp);

/* TurboDOS CCP uppercases the command line; normalize flags in tcc_tdos.c */
#define main tcc_real_main

#endif
