/* claude-sonnet-5-5, round 2 of 5: 15 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern char *D_800BCE54;
extern void func_800A8680(void *, int);

void func_80109588(void)
{
    int *d;
    char *b;
    u32 *tag;
    u32 *r;
    char *g;

    func_800A8680(*(void **)(D_800BCE54 + 0x10), 0x40);
    b = D_800BCE54;
    d = D_80112DC4;
    tag = *(u32 **)(b + 0x10);
    *tag = (*tag & 0xFF000000) | (((u32 *)d[2])[3] & 0xFFFFFF);
    r = (u32 *)d[2];
    r[3] = (r[3] & 0xFF000000) | ((*(u32 *)(b + 0x10) + 0xFC) & 0xFFFFFF);
    g = D_800BCE60;
    if ((*(int *)(g + 0x12C) & 0x20) && !(*(int *)(g + 0x128) & 0x5F)) {
        D_80112DDC[1] = 6;
    } else {
        func_801085F8(1);
        func_80108874(0);
    }
}
