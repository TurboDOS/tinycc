#ifndef _SYS_MMAN_H
#define _SYS_MMAN_H
#define PROT_READ  1
#define PROT_WRITE 2
#define PROT_EXEC  4
#define MAP_PRIVATE   2
#define MAP_ANONYMOUS 0x20
#define MAP_FAILED ((void *)-1)

static inline void *mmap(void *addr, unsigned long len, int prot, int flags, int fd, long off) {
    (void)addr; (void)len; (void)prot; (void)flags; (void)fd; (void)off;
    return MAP_FAILED;
}
static inline int munmap(void *addr, unsigned long len) {
    (void)addr; (void)len;
    return 0;
}
static inline int mprotect(void *addr, unsigned long len, int prot) {
    (void)addr; (void)len; (void)prot;
    return 0;
}
#endif
