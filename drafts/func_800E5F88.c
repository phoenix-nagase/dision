/* Needs: Ovl2Gs.f40 (pointer at 0x40) -> block with 20 line records of 16 bytes at 0x250. */
typedef struct { unsigned tag; int pad4; short x, y; int padC; } Ovl2TrailRec;
typedef struct { char pad0[0x250]; Ovl2TrailRec t[20]; } Ovl2TrailBlk;

void func_800E5F88(short px, short py)
{
    Ovl2TrailBlk *b = OVL2_GS->f40;
    unsigned *ot = (unsigned *)OVL2_CX->f8;
    short i, j;
    int a;

    for (i = 0; i < 2; i++) {
        for (j = 9; j > 0; j--) {
            Ovl2TrailRec *r = &b->t[i * 10 + j];
            r->x = b->t[j + (i * 10 - 1)].x;
            r->y = b->t[j + (i * 10 - 1)].y;
            addPrim(ot, &b->t[i * 10 + j]);
        }
        if (i == 0) {
            a = OVL2_GS->f50 << 6;
            b->t[0].x = px + func_800A60F8(a) / 600;
            b->t[0].y = py + func_800A60F8(a) / 300 + func_800A61C8(a) / 600;
        }
        if (i == 1) {
            a = (OVL2_GS->f50 << 6) + 0x400;
            b->t[10].x = px + func_800A60F8(a) / 600;
            b->t[10].y = py + -func_800A60F8(a) / 300 + func_800A61C8(a) / 600;
        }
        addPrim(ot, &b->t[i * 10]);
    }
}
