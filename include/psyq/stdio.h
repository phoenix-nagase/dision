#ifndef PSYQ_STDIO_H
#define PSYQ_STDIO_H

/* The C library's console output.
   The unit that defines printf does so old-style, with no prototype, and
   leaves this one out (PRINTF_OLD_STYLE). */
#ifndef PRINTF_OLD_STYLE
extern int printf(const char *fmt, ...);
#endif
/* Console helpers narrow the promoted argument to a signed byte. */
extern void _putchar(int value);
extern void _putchar_flash(void);
/* The linked puts flushes without establishing a return value. */
extern void puts(const char *s);

#endif
