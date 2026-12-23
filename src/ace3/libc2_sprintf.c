#include "common.h"
#include "psyq/string.h"

extern unsigned char *memchr(unsigned char *, int, int);
extern char *memmove(char *, char *, int);

typedef struct {
    unsigned left : 1;
    unsigned plus : 1;
    unsigned alt : 1;
    unsigned zero : 1;
    unsigned specified : 1;
    unsigned half : 1;
    unsigned word : 1;
    unsigned extended : 1;
    signed char sign;
    int width;
    int precision;
} Format;

Format sprintfDefaults = {0};

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Format) == 12, "conversion defaults");
_Static_assert(__builtin_offsetof(Format, sign) == 1, "sign byte");
_Static_assert(__builtin_offsetof(Format, width) == 4, "width word");
_Static_assert(__builtin_offsetof(Format, precision) == 8, "precision word");
#endif

/* The SDK consumes a contiguous list of promoted 32-bit arguments. */
#if __GNUC__ == 2 && !defined(__clang__)
#define READ_ARG(dst, type) { (dst) = *(type *)args; args += sizeof(type); }

static inline void start_args(char **ap, char *first)
{
    *ap = first;
}
#else
#define READ_ARG(dst, type) ((dst) = __builtin_va_arg(args, type))
#endif

#define ADVANCE() (c = advance(&fmt))

static inline int advance(const char **p)
{
    return *(const signed char *)++*p;
}

/* As in LIBC2, numeric conversions must fit the 512-byte scratch buffer. */
int sprintf(char *dst, const char *fmt, ...)
{
    int n, len, c;
    char *s;
    char buf[512];
    Format f;
    const char *alphabet;
    unsigned int value;
#if __GNUC__ == 2 && !defined(__clang__)
    char *args;

    start_args(&args, (char *)__builtin_next_arg(fmt));
#else
    __builtin_va_list args;

    __builtin_va_start(args, fmt);
#endif
    n = 0;
    for (c = *(const signed char *)fmt; c; ADVANCE()) {
        if (c != '%')
            goto literal; /* FAKE(goto): literal bytes and %% share a store, modifiers reenter the conversion switch */
        f = sprintfDefaults;
        for (;;) {
            ADVANCE();
            if (c == '-')
                f.left = 1;
            else if (c == '+')
                f.plus = 1;
            else if (c == ' ')
                f.sign = c;
            else if (c == '#')
                f.alt = 1;
            else if (c == '0')
                f.zero = 1;
            else
                break;
        }
        if (c == '*') {
            READ_ARG(f.width, int);
            if (f.width < 0) {
                f.width = 0U - f.width;
                f.left = 1;
            }
            ADVANCE();
        } else {
            while (c >= '0' && c <= '9') {
                f.width = f.width * 10 + (c - '0');
                ADVANCE();
            }
        }
        if (c == '.') {
            if (ADVANCE() == '*') {
                READ_ARG(f.precision, int);
                ADVANCE();
            } else {
                while (c >= '0' && c <= '9') {
                    f.precision = f.precision * 10 + (c - '0');
                    ADVANCE();
                }
            }
            if (f.precision >= 0)
                f.specified = 1;
        }
        s = buf + sizeof(buf);
        if (f.left)
            f.zero = 0;
again:
        switch (c) {
        case 'h': f.half = 1; goto modifier;
        case 'l': f.word = 1; goto modifier;
        case 'L': f.extended = 1;
modifier:
            ADVANCE();
            goto again;
        case 'd': case 'i':
            if (f.word) {
                READ_ARG(value, long);
            } else {
                READ_ARG(value, int);
            }
            if (f.half)
                value = (short)value;
            if ((int)value < 0) {
                value = 0U - value;
                f.sign = '-';
            } else if (f.plus) {
                f.sign = '+';
            }
            goto decimal;
        case 'u':
            if (f.word) {
                READ_ARG(value, unsigned long);
            } else {
                READ_ARG(value, unsigned int);
            }
            if (f.half)
                value = (unsigned short)value;
            f.sign = 0;
decimal:
            if (!f.specified) {
                if (f.zero) {
                    f.precision = f.width;
                    if (f.sign)
                        f.precision--;
                }
                if (f.precision < 1)
                    f.precision = 1;
            }
            len = 0;
            while (value) {
                *--s = value % 10 + '0';
                value /= 10;
                len++;
            }
            while (len < f.precision) {
                *--s = '0';
                len++;
            }
            if (f.sign) {
                *--s = f.sign;
                len++;
            }
            break;
        case 'o':
            if (f.word) {
                READ_ARG(value, unsigned long);
            } else {
                READ_ARG(value, unsigned int);
            }
            if (f.half)
                value = (unsigned short)value;
            if (!f.specified) {
                if (f.zero)
                    f.precision = f.width;
                if (f.precision < 1)
                    f.precision = 1;
            }
            len = 0;
            while (value) {
                *--s = (value & 7) + '0';
                value >>= 3;
                len++;
            }
            if (f.alt && len && *(signed char *)s != '0') {
                *--s = '0';
                len++;
            }
            while (len < f.precision) {
                *--s = '0';
                len++;
            }
            break;
        case 'p':
            f.precision = 8;
            f.specified = f.word = 1;
            /* fall through */
        case 'X':
            alphabet = "0123456789ABCDEF";
            goto hex;
        case 'x':
            alphabet = "0123456789abcdef";
hex:
#if __GNUC__ != 2 || defined(__clang__)
            /* Only the target represents pointers as unsigned long slots. */
            if (c == 'p') {
                value = (unsigned long)__builtin_va_arg(args, void *);
            } else
#endif
            if (f.word) {
                READ_ARG(value, unsigned long);
            } else {
                READ_ARG(value, unsigned int);
            }
            if (f.half)
                value = (unsigned short)value;
            if (!f.specified) {
                if (f.zero) {
                    f.precision = f.width;
                    if (f.alt)
                        f.precision -= 2;
                }
                if (f.precision < 1)
                    f.precision = 1;
            }
            len = 0;
            while (value) {
                *--s = alphabet[value & 15];
                value >>= 4;
                len++;
            }
            while (len < f.precision) {
                *--s = '0';
                len++;
            }
            if (f.alt) {
                *--s = c;
                *--s = '0';
                len += 2;
            }
            break;
        case 'c': {
#if __GNUC__ == 2 && !defined(__clang__)
            int *slot = (int *)args;
            *--s = *slot++;
            args = (char *)slot;
#else
            READ_ARG(*--s, int);
#endif
            len = 1;
            break;
        }
        case 's':
            READ_ARG(s, char *);
            if (f.alt) {
                len = (unsigned char)*s++;
                if (f.specified && f.precision < len)
                    len = f.precision;
            } else if (!f.specified) {
                len = strlen(s);
            } else {
                unsigned char *end = memchr((unsigned char *)s, 0, f.precision);
                len = end ? (char *)end - s : f.precision;
            }
            break;
        case 'n':
#if __GNUC__ == 2 && !defined(__clang__)
            READ_ARG(s, char *);
            if (f.half)
                *(short *)s = n;
            else if (f.word)
                *(long *)s = n;
            else
                *(int *)s = n;
#else
            if (f.half)
                *__builtin_va_arg(args, short *) = n;
            else if (f.word)
                *__builtin_va_arg(args, long *) = n;
            else
                *__builtin_va_arg(args, int *) = n;
#endif
            continue;
        default:
            if (c != '%')
                goto done;
literal:
            dst[n++] = c;
            continue;
        }
        if (len < f.width && !f.left) {
            do {
                dst[n++] = ' ';
                f.width--;
            } while (len < f.width);
        }
        memmove(dst + n, s, len);
        n += len;
        while (len < f.width) {
            dst[n++] = ' ';
            len++;
        }
    }
done:
    dst[n] = 0;
#if __GNUC__ != 2 || defined(__clang__)
    __builtin_va_end(args);
#endif
    return n;
}
