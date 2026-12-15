void func_800D2DF0(void)
{
    unsigned int x;

    if (OVL2_CX->f130 & 8) {
        D_80112DDC[5] = D_80112DDC[5] < 3U ? D_80112DDC[5] + 1 : 1;
    }
    if (OVL2_CX->f130 & 4) {
        D_80112DDC[5] = D_80112DDC[5] < 2U ? 3 : D_80112DDC[5] - 1;
    }
    func_800DEF94(5, D_80112DDC[5]);
    if ((OVL2_CX->f12C & 0x10) && (OVL2_CX->f128 & 0x2F) == 0) {
        x = D_80112DDC[5];
        if (x == 3) {
            OVL2_GS->f1C6 = x;
        }
        D_80112DDC[1] = 6;
        func_800DEE08(1, 3, -1, -1);
        func_800DEE08(2, 3, -1, -1);
        func_800DECD4(0, 1);
    }
    if ((OVL2_CX->f12C & 0x20) && (OVL2_CX->f128 & 0x5F) == 0) {
        D_80112DDC[5] = 0;
        D_80112DDC[1] = 6;
        func_800DEE08(1, 3, -1, -1);
        OVL2_CX->f12C = 0;
    }
}
