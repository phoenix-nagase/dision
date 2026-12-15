/* claude-sonnet-5-5, round 1 of 4: size differs: retail 340, built 344 (85 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;
extern void (*D_800B2C80[])(char *);
extern void (*D_800B2C94[])(char *);
extern void (*D_800B2CA8[])(char *);
extern void func_80069FC0(char *);

void func_80069FC8(void)
{
    char *base = D_800BD080;
    unsigned mask = *(unsigned *)(base + 0x1548);
    int i;
    char *p;
    void (*f)(char *);

    if (mask != 0) {
        p = base + 0xC8;
        for (i = 0; i < 32; i++, p += 0xA4) {
            if (~mask & (1 << i)) {
                continue;
            }
            switch (p[0xA]) {
            case 0:
                f = D_800B2C80[(unsigned char)p[0xB]];
                break;
            case 1:
                f = D_800B2C94[(unsigned char)p[0xC]];
                break;
            case 2:
                f = D_800B2CA8[(unsigned char)p[0xD]];
                break;
            default:
                f = func_80069FC0;
                break;
            }
            f(p);
            *(unsigned short *)(p + 0xA) += 1;
        }
    }
}
