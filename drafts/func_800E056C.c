int func_800E056C(int a)
{
    Unk80112DC4_16C *r;
    Unk80112DC4_16C *r2;
    Unk80112DC4_16C *r3;
    int t;
    int *base = D_80112DC4;
    int *g;

    r = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
    switch (r->fA) {
    case 0:
        if (base[0x1A4 / 4] == 2)
            func_8002DB4C(0x5C);
        base = D_80112DC4;
        t = base[0x1A4 / 4];
        if (t < 0x1F) {
            r2 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
            r2->f6 += r2->f8;
            r3 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
            if ((short)r3->f8 > 0)
                r3->f8 -= 1;
        } else if (t < 0x21) {
            r2 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
            r2->f6 += 8;
        } else if (t < 0x23) {
            r2 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
            r2->f6 -= 4;
        } else {
            r2 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
            r2->fA = 1;
            *(short *)(base[0x16C / 4] + 0x5C) = -0x2C;
        }
        if (D_80112DC4[0x1A4 / 4] == 0x21)
            func_8002DB4C(0x5C);
        D_80112DC4[0x1A4 / 4] = D_80112DC4[0x1A4 / 4] + 1;
        break;
    case 1:
        t = base[0x1A4 / 4];
        if (t < 0x190)
            base[0x1A4 / 4] = t + 1;
        break;
    case 2:
        r->f6 += r->f8;
        r2 = (Unk80112DC4_16C *)(a * 12 + base[0x16C / 4]);
        if ((short)r2->f6 >= -0x1DF)
            r2->f8 -= 2;
        else
            r2->fA = 3;
        g = D_80112DC4;
        t = g[0x1A4 / 4];
        if (t > 0)
            g[0x1A4 / 4] = t - 1;
        break;
    }
}
