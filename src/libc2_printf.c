#include "common.h"
#define PRINTF_OLD_STYLE
#include "psyq/stdio.h"

extern int prnt(int fd, const char *fmt, char *args);

typedef struct {
    unsigned int words[3];
} PrintfHome;

/* PROTO: the PSX entry captures the four o32 argument registers. The
 * callers retain the variadic declaration. CDK's ellipsis prologue would
 * spill all four before allocating the frame. Only prnt consumes the
 * argument list, including any additional words on the caller's stack. */
int printf(fmt, a1, a2, a3)
const char *fmt;
unsigned int a1, a2, a3;
{
    PrintfHome *home;

    /* FAKE(expr): CDK homes the format before reusing a0 for the descriptor. */
    (void)&fmt;
    /* FAKE(asm): the caller reserves four words at its sp. CDK spills a1
     * at sp+4. Use that address as the start of the three argument slots.
     * The first stack argument immediately follows them at sp+16. */
    __asm__ ("" : "=r"(home) : "0"(&a1));
    home->words[1] = a2;
    home->words[2] = a3;
    return prnt(1, fmt, (char *)home);
}
