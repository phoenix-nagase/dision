void func_800DE79C(void)
{
    int i, k;
    volatile int *p;
    POLY_FT4 *q;

    p = D_80112DC0;
    for (i = 0; i < 0x20; i++) {
        p[0x3C] = 0;
        p[0x1C] = 0;
        p++;
    }
    *(short *)((char *)D_80112DC0 + 0x170) = 0;
    *(short *)((char *)D_80112DC0 + 0x172) = 0;
    ((struct S_5C *)D_80112DC0)->f5C[2] = 0;
    for (k = 0; k < 2; k++) {
        q = (POLY_FT4 *)((char *)D_80112DC0 + 0x178 + k * 0x2AA8);
        for (i = 0; i < 0x111; i++) {
            setlen(q, 9);
            setcode(q, 0x2E);
            q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
            q->u0 = 0xF0; q->v0 = 0x7E;
            q->u1 = 0xF8; q->v1 = 0x7E;
            q->u2 = 0xF0; q->v2 = 0x8A;
            q->u3 = 0xF8; q->v3 = 0x8A;
            q->tpage = 0x47;
            q->clut = 0x2D8;
            q++;
        }
        q = (POLY_FT4 *)((char *)D_80112DC0 + 0x56C8 + k * 0x28);
        setlen(q, 9);
        setcode(q, 0x2C);
        q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
        q->u0 = 0xD4; q->v0 = 0x1B;
        q->u1 = 0xE0; q->v1 = 0x1B;
        q->u2 = 0xD4; q->v2 = 0x2F;
        q->u3 = 0xE0; q->v3 = 0x2F;
        q->tpage = 7;
        q->clut = 0x358;
    }
}
