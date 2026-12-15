/* claude-sonnet-5-5, round 3 of 6: size differs: retail 96, built 100 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

struct Q {
    char x;
    unsigned char b;
    char p[2];
    int w;
    int w2;
    short c;
    short d;
} __attribute__((packed));

void func_8002E67C(s32 id)
{
    int r;
    struct Q *q;

    r = id;
    if (r == 0xFF)
        return;
    q = (struct Q *)((char *)D_800C5830 + r * 20);
    q->b |= 0x10;
    q->w = q->w2;
    q->c = q->d;
}
