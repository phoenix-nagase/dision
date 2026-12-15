extern void func_80100FAC(void);

void func_800EB9EC(void)
{
    int i, t;

    OVL2_GS->f86 += 1;
    D_80112DF8 = (unsigned char *)func_80027410(0x1C);
    for (i = 0; i < 2; i++) {
        *(int *)(D_80112DF8 + (i << 2) + 0x10) = func_80027410(0x2000);
    }
    t = *(int *)(D_80112DF8 + (OVL2_CX->f4 << 2) + 0x10);
    *(int *)(D_80112DF8 + 0xC) = t;
    D_80112DF8[0] = 0;
    D_80112DF8[1] = 0;
    D_80112DF8[2] = 0;
    D_80112DF8[3] = 0;
    D_80112DF8[4] = 0;
    D_80112DF8[5] = 0;
    D_80112DF8[6] = 0;
    D_80112DF8[7] = 0;
    D_80112DF8[8] = 1;
    D_80112DF8[9] = 0;
    D_80112DF8[0xA] = 0;
    *(short *)(D_80112DF8 + 0x18) = 0;
    *(short *)(D_80112DF8 + 0x1A) = 0;
    func_80100FAC();
    func_800DE908(D_80112DC4[0x158 / 4], 0xC, 1);
    func_800DEDF0(0, 0);
    func_800DEDF0(1, 0);
    func_800DEDF0(2, 0);
    func_800ECDA8(D_80112DC4[0xAC / 4]);
    func_800ECDA8(*(int *)(D_80112DC4[0x18 / 4] + 0x18));
    func_800E3E3C();
    func_800E3FCC();
    func_800E25D4();
    func_800DEE08(0xF, 1, 0, 0x14);
    func_800FF19C(*(int *)(D_80112DA8 + 0x14) != 0 ? 3 : 0);
}
