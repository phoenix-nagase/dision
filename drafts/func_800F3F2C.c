void func_800F3F2C(int c)
{
    SPRT *p;
    int t, q, r, u, v, n;

    t = c - *(unsigned char *)(D_80112E00 + 0x8000 + 0x2902);
    q = (t & 0xFF) / *(short *)(D_80112E00 + 0x8000 + 0x28F0);
    r = (t & 0xFF) % *(short *)(D_80112E00 + 0x8000 + 0x28F0);
    u = *(unsigned short *)(D_80112E00 + 0x8000 + 0x28F8) + r * *(unsigned char *)(D_80112E00 + 0x8000 + 0x2900);
    v = *(unsigned short *)(D_80112E00 + 0x8000 + 0x28FA) + q * *(unsigned char *)(D_80112E00 + 0x8000 + 0x2901);
    p = *(SPRT **)(D_80112E00 + 0x8000 + 0xCA4);
    p->u0 = u;
    p->v0 = v;
    *(int *)&p->w = *(unsigned char *)(D_80112E00 + 0x8000 + 0x2900) | (*(unsigned char *)(D_80112E00 + 0x8000 + 0x2901) << 16);
    *(int *)&p->x0 = *(unsigned short *)(D_80112E00 + 0x8000 + 0x28E4) | (*(short *)(D_80112E00 + 0x8000 + 0x28E6) << 16);
    p->clut = *(unsigned short *)(D_80112E00 + 0x8000 + 0x28EE);
    p->r0 = *(unsigned char *)(D_80112E00 + 0x8000 + 0x28CC);
    p->g0 = *(unsigned char *)(D_80112E00 + 0x8000 + 0x28CD);
    p->b0 = *(unsigned char *)(D_80112E00 + 0x8000 + 0x28CE);
    setSemiTrans(p, *(unsigned char *)(D_80112E00 + 0x8000 + 0x2908));
    p->tag = **(u_long **)(D_80112E00 + 0x8000 + 0x28DC) | 0x4000000;
    **(u_long **)(D_80112E00 + 0x8000 + 0x28DC) = ((u_long)p << 8) >> 8;
    if (*(unsigned char *)(D_80112E00 + 0x8000 + 0x2903))
        *(unsigned short *)(D_80112E00 + 0x8000 + 0x28E4) += *(unsigned char *)(*(int *)(D_80112E00 + 0x8000 + 0x2904) + (t & 0xFF));
    else {
        n = *(unsigned char *)(D_80112E00 + 0x8000 + 0x2900) + 1;
        *(unsigned short *)(D_80112E00 + 0x8000 + 0x28E4) += n;
    }
    *(int *)(D_80112E00 + 0x8000 + 0xCA4) += 0x14;
}
