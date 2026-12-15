/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 236, built 240 (42 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

/* helpers for func_8004D038 */
struct rec_8004D038 { u8 unk0; u8 id; short unk2; short x; short y; };
struct tbl_8004D038 { int count; int pad04; struct rec_8004D038 recs[0]; };
extern struct tbl_8004D038 *D_800BCFEC;

struct b1914_8004D038 { u8 pad0[2]; u8 val; u8 pad3; };
extern struct b1914_8004D038 D_800B1914[];

struct ent_8004D038 { unsigned short a; unsigned short b; u8 *data; };

extern int func_8004D124(int c);

void func_8004D038(struct ent_8004D038 *arg)
{
    int pad[4];
    int x, y, i, r, j;
    u8 c;
    struct tbl_8004D038 *tbl;
    struct rec_8004D038 *rec;

    x = arg->a;
    y = arg->b;
    i = 0;
    for (;;) {
        c = arg->data[i];
        if (c == 0) {
            return;
        }
        r = func_8004D124(c);
        i++;
        if (r == 0x50) {
            x += 10;
            continue;
        }
        if (r == -1) {
            return;
        }
        tbl = D_800BCFEC;
        j = tbl->count;
        tbl->count = j + 1;
        rec = &tbl->recs[j];
        rec->unk0 = 0;
        rec->id = r;
        rec->unk2 = 0;
        rec->x = x;
        rec->y = y;
        x = D_800B1914[r].val + x - 1;
    }
}
