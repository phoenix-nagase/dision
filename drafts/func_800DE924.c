void func_800DE924(void)
{
    int i, j, off;
    int *q;
    int *r;
    int *u;
    short *g;

#define P ((int *)D_80112DC0)
    D_80112DC0 = (volatile int *)func_80027410(0x5718);
    for (off = 0, i = 0; i < 3; off += 4, i++) {
        *(int *)((int)P + off + 0x20) = func_80027410(0xD8);
        (q = (int *)((int)P + off))[0xB] = func_80027410(0x48);
        for (j = 0; j < 0x12; j++) {
            *(short *)(q[8] + j * 12) = 0;
            *(short *)(q[8] + j * 12 + 2) = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        *(int *)((int)P + (i << 2) + 0x14) = func_80027410(0x40);
    }
    P[0x18] = 0;
    g = (short *)D_80112DC4;
    g[0x184 / 2] = 0x30;
    g[0x186 / 2] = 0x83;
    g[0x188 / 2] = 0x56;
    g[0x18A / 2] = 0x58;
    g[0x18C / 2] = 0x7C;
    g[0x18E / 2] = 0x83;
    g[0x190 / 2] = 0xA2;
    g[0x192 / 2] = 0x58;
    for (j = 0; j < 4; j++) {
        g[0x194 / 2 + j] = 0xE00;
        g[0x19C / 2 + j] = 0;
    }
    r = P;
    u = r + 0x10;
    r[0xF] = (int)u;
    ((short *)u)[7] = 1;
    ((short *)r[0xF])[5] = 0;
    P[0x14] = func_80027410(0x20);
    P[0x16] = func_80027410(0x20);
    P[0x15] = func_80027410(0x20);
    r = P;
    for (j = 0; j < 0x10; j++) {
        ((short *)r[0x14])[j] = 0;
        ((short *)r[0x16])[j] = 0;
        ((short *)r[0x15])[j] = 0;
    }
    P[0x17] = func_80027410(0x40);
    for (j = 0; j < 0x40; j++) {
        ((char *)P[0x17])[j] = 0;
    }
    func_800DE79C();
    P[7] = 0;
#undef P
}
