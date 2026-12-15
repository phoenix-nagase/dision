POLY_FT4 *func_800F4C04(POLY_FT4 *p)
{
    POLY_FT4 *q;
    int a, b, y;
    unsigned char *e;

    e = D_80112E08 + (*(short *)(D_80112E04 + 2) / 4) * 2;
    a = e[0xC];
    b = e[0xD];
    y = (0xFF - b) * 2;
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0xBE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)D_80112DC4 + 8), q);
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0x40, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0x1BE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)D_80112DC4 + 8), q);
    return p;
}
