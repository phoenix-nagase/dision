int func_800DF5D8(void)
{
    volatile int *p;
    Ovl2Cur v;
    Ovl2Seg *s, *t;
    Ovl2Cur *pt;
    int h, f;

    p = D_80112DC0;
    s = (Ovl2Seg *)p[0xF];
    h = ((short *)p[0x14])[s->fC];
    ((Ovl2CurW *)&v)->w0 = (unsigned short)s->f4 | (s->f6 << 16);
    ((Ovl2CurW *)&v)->w4 = (unsigned short)((Ovl2Seg *)p[0xF])->f8;
    t = (Ovl2Seg *)p[0xF];
    pt = D_80112DB4;
    f = ((short *)p[0x16])[t->fC];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.f0) {
        return 0;
    }
    if (!(h < (short)v.f2)) {
        return 1;
    }
    pt->f0 += t->f0 * (((short)v.f2 - h) * ((short)v.f2 - h)) / (((short)v.f2 - v.f0) * ((short)v.f2 - v.f0));
    pt->f2 += ((Ovl2Seg *)p[0xF])->f2 * (((short)v.f2 - h) * ((short)v.f2 - h)) / (((short)v.f2 - v.f0) * ((short)v.f2 - v.f0));
    return 1;
}
