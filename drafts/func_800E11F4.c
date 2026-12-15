extern short D_8010ADAC[][2];

void func_800E11F4(int a, int b)
{
    short *t;
    int *c = (int *)D_80112DC0;
    Ovl2Ctx *x = (Ovl2Ctx *)D_800BCE60;
    unsigned short u0, u1;

    ((short *)c)[0xB9] = a;
    ((short *)c)[0xB8] = b;
    t = D_8010ADAC[x->f38C];
    u0 = t[0];
    u1 = t[1];
    c[0x3C + t[0]] |= 1 << t[1];
    ((unsigned short *)c)[0xBA] = u0;
    ((unsigned short *)c)[0xBB] = u1;
}
