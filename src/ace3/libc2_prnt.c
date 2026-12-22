#include "common.h"
#include "psyq/string.h"
#include "psyq/stdio.h"

extern unsigned char *memchr(unsigned char *, int, int);
extern unsigned char D_800BCA55[];

#define DIGIT(c) ((c) < 128 && (D_800BCA55[c] & 4))
#define NEXT(type) (*(type *)((args += 4) - 4))
#define NUMBER() ((flags & LONG) ? NEXT(unsigned int) : (flags & SHORT) ? (unsigned int)(short)NEXT(int) : NEXT(unsigned int))
enum { LONG=1, LONG_DOUBLE=2, SHORT=4, ALT=8, LEFT=16, ZERO=32, PREFIX=64 };

/* Arguments occupy one 32-bit slot each. Ordinary text is emitted
   without advancing count, which tracks conversions and escaped bytes. */
int prnt(int fd, const char *fmt, char *args)
{
    const unsigned char *p;
    int flags, prec, count, digits, zeros, width;
    int i, c, size, field, padded;
    signed char sign;
    unsigned int value, base;
    char buf[40];
    char *s, *end;
    const char *alphabet;

    if (!fmt)
        return 0;
    p = (const unsigned char *)fmt;
    alphabet = "0123456789abcdef";
    count = 0;
    for (;; p++) {
        if (!(c = *p))
            goto done; /* FAKE(goto): both terminators share the flush, and flag cases reenter the conversion switch */
        flags = 0;
        if (c != '%') {
            _putchar(c);
            continue;
        }
        prec = -1;
        sign = 0;
        width = zeros = digits = 0;
again:
        switch (*++p) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto again;
        case '#':
            flags |= ALT;
            goto again;
        case '*':
            width = NEXT(int);
            if (width >= 0)
                goto again;
            width = 0U - width;
            /* fall through */
        case '-':
            flags |= LEFT;
            goto again;
        case '+':
            sign = '+';
            goto again;
        case '.':
            if (*++p == '*')
                i = NEXT(int);
            else {
                i = 0;
                while (DIGIT(*p))
                    i = i * 10 + (*p++ - '0');
                p--;
            }
            if ((prec = i) < 0)
                prec = -1;
            goto again;
        case '0':
            flags |= ZERO;
            goto again;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            i = 0;
            do {
                i = i * 10 + (*p++ - '0');
            } while (DIGIT(*p));
            width = i;
            p--;
            goto again;
        case 'L': flags |= LONG_DOUBLE; goto again;
        case 'h': flags |= SHORT; goto again;
        case 'l': flags |= LONG; goto again;
        case 'c':
            s = buf;
            *s = NEXT(int);
            size = 1;
            sign = 0;
            break;
        case 'D':
            flags |= LONG;
            /* fall through */
        case 'd': case 'i':
            value = NUMBER();
            if ((int)value < 0) {
                value = 0U - value;
                sign = '-';
            }
            base = 10;
            goto number;
        case 'n':
            if (flags & LONG)
                *NEXT(long *) = count;
            else if (flags & SHORT)
                *NEXT(short *) = count;
            else
                *NEXT(int *) = count;
            continue;
        case 'O':
            flags |= LONG;
            /* fall through */
        case 'o':
            value = NUMBER();
            base = 8;
            goto positive;
        case 'p':
            value = (unsigned int)NEXT(void *);
            base = 16;
            goto positive;
        case 's':
            s = NEXT(char *);
            if (!s)
                s = "(null)";
            if (prec >= 0) {
                end = (char *)memchr((unsigned char *)s, 0, prec);
                if (!end || (size = end - s) > prec)
                    size = prec;
            } else {
                size = strlen(s);
            }
            sign = 0;
            break;
        case 'U':
            flags |= LONG;
            /* fall through */
        case 'u':
            value = NUMBER();
            base = 10;
            goto positive;
        case 'X':
            alphabet = "0123456789ABCDEF";
            /* fall through */
        case 'x':
            value = NUMBER();
            base = 16;
            if ((flags & ALT) && value)
                flags |= PREFIX;
positive:
            sign = 0;
number:
            if ((digits = prec) >= 0)
                flags &= ~ZERO;
            s = buf + sizeof(buf);
            if (value || digits) {
                do {
                    *--s = alphabet[value % base];
                    value /= base;
                } while (value);
                alphabet = "0123456789abcdef";
                if ((flags & ALT) && base == 8 && *(signed char *)s != '0')
                    *--s = '0';
            }
            size = buf + sizeof(buf) - s;
            goto output;
        case 0:
            goto done;
        default:
            goto literal;
        }
output:
        field = size + zeros;
        if (sign)
            field++;
        if (flags & PREFIX)
            field += 2;
        padded = digits > field ? digits : field;
        if (!(flags & (LEFT | ZERO)) && width)
            for (i = padded; i < width; i++)
                _putchar(' ');
        if (sign)
            _putchar(sign);
        if (flags & PREFIX) {
            _putchar('0');
            _putchar(*(const signed char *)p);
        }
        if ((flags & (LEFT | ZERO)) == ZERO)
            for (i = padded; i < width; i++)
                _putchar('0');
        for (i = field; i < digits; i++)
            _putchar('0');
        for (i = size; --i >= 0;)
            _putchar(*(signed char *)s++);
        while (--zeros >= 0)
            _putchar('0');
        if (flags & LEFT)
            for (i = padded; i < width; i++)
                _putchar(' ');
        count += width > padded ? width : padded;
        continue;
done:
        _putchar_flash();
        return count;
literal:
        c = *(const signed char *)p;
        count++;
        _putchar(c);
    }
}
