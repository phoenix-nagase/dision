
void func_800D5290(void)
{
    Unk800DDA48_Slot *p;
    s32 k;
    s32 i;
    s32 j;

    for (k = 0; k < 4; k++) {
        if (k < 3) {
            p = (Unk800DDA48_Slot *)D_800DDA48->f2EC[k];
        } else {
            p = (Unk800DDA48_Slot *)D_800DDA48->f2F8;
        }
        strcpy(p->f8, "Nemo");
        p->f14 = 0;
        p->f16 = 0;
        for (i = 0; i < 0x3C; i++) {
            p->f18A[i] = 0;
            p->f112[i] = 0;
            p->f9A[i] = 0;
            p->f22[i] = 0;
            p->f202[i] = 0;
            p->f220[i] = 0;
            p->f23E[i] = 0;
            p->f25C[i] = 0;
        }
        p->f2C0 = 0;
        p->f2C2 = 0;
        for (i = 0; i < 6; i++) {
            Unk800DDA48_Slot2C4 *q = (Unk800DDA48_Slot2C4 *)((char *)p + i * 0x44 + 0x2C4);
            for (j = 0; j < 20; j++) {
                q->f0[j] = ((u16 *)((char *)D_800BCE60 + (j * 2 + 0x16 + i * 0x5C)))[0x15C / 2];
            }
            q->f28 = ((Unk800BCE60_15C *)((char *)D_800BCE60 + 0x15C))[i].f40;
            q->f40 = ((Unk800BCE60_15C *)((char *)D_800BCE60 + 0x15C))[i].f58;
        }
        p->f45C = 0;
        p->f45D = 0xCC;
        p->f45E = 0xCC;
        p->f462 = 0;
        p->f460 = 0;
        p->f16 = 0;
        if (*(s32 *)((char *)D_800BCE60 + 0x120) & 4) {
            p->f464 = 0;
        } else {
            p->f464 = 1;
        }
        p->f468 = 0;
        if (D_800BCE60->f39C & 1) {
            p->f468 = 1;
        }
        if (*(s32 *)((char *)D_800BCE60 + 0x120) & 1) {
            p->f468 |= 2;
        }
        if (*(s32 *)((char *)D_800BCE60 + 0x120) & 2) {
            p->f468 |= 4;
        }
        if (D_800BCE60->f95A == 1) {
            p->f468 |= 8;
        }
        for (i = 0x10; i >= 0; i--) {
            p->f46C[i] = 0;
        }
    }
}
