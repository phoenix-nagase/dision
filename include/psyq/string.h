#ifndef PSYQ_STRING_H
#define PSYQ_STRING_H

/* Target declarations. LIBC2 interprets byte counts as signed words internally. */
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void *memset(void *dst, int c, unsigned int size);
extern int strcmp(const char *a, const char *b);
extern char *strcat(char *dst, const char *src);
extern unsigned int strlen(const char *s);

#endif /* PSYQ_STRING_H */
