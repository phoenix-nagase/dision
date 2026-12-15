#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern char *D_80112DFC;
extern short *D_80112DB0;
struct S_8010B400 { short f0; short f; short pad1[2]; };
extern struct S_8010B400 D_8010B400[];
extern char *D_80112E00;
extern unsigned char *D_80112E04;
extern unsigned char D_80112750[];
extern char *D_80112DB8;
extern unsigned char D_8010B368[];

extern void func_800F4B40(char *, int, int, int);

void func_800F5834(void)
{
    int s;
    int t;
    short x;
    unsigned char *p;

    t = *(unsigned short *)(D_800BCE60 + 0x3BA);
    p = D_80112E04;
    if (p[0] == 0) s = 0;
    else if (*(short *)(p + 2) < t / 30) s = func_800ADD48() % 30 + 30;
    else s = (t % 30 * 100) / 30;
    func_800F33A8(30, 0x153);
    x = *(unsigned short *)(D_80112E04 + 2);
    func_800F4B40("%2d:%2d@%2d", (short)((short)(x / 60) % 60), (short)(x % 60), s & 0xFF);
}
