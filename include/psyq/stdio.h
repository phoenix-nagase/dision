#ifndef PSYQ_STDIO_H
#define PSYQ_STDIO_H

/* The C library's console output.
   The unit that defines printf does so old-style, with no prototype, and
   leaves this one out (PRINTF_OLD_STYLE). */
#ifndef PRINTF_OLD_STYLE
extern int printf(const char *fmt, ...);
#endif
/* The linked puts flushes without establishing a return value. */
extern void puts(const char *s);

#endif
