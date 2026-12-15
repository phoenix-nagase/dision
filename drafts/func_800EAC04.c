void func_800EAC04(void)
{
    int i, r, m;

    m = func_800DEE84(2);
    r = func_800E267C(D_80112DF8[4]);
    func_800E6C4C(D_80112DF8[6], D_80112DF8[5], D_80112DF8[0xA]);
    ((char *)D_80112DC0[0x17])[1] = 0x40;
    for (i = 0; i < 6; i++) {
        if (D_80112DF8[6] == i) {
            if (OVL2_CX->f124 & 0x10) {
                *(char *)(i + D_80112DC0[0x17] + 2) = 3;
            } else {
                *(char *)(i + D_80112DC0[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + D_80112DC0[0x17] + 2) = 1;
        }
    }
    ((char *)D_80112DC0[0x17])[9] = D_80112DF8[6] + 1;
    ((char *)D_80112DC0[0x17])[0x1E] = D_80112DF8[6] + 1;
    if (r == 2 || r == 6) {
        D_80112DF8[0] = 3;
        D_80112DF8[1] = 0;
    }
    if (r == 0) {
        return;
    }
    if ((OVL2_CX->f12C & 0x40) || m == 0) {
        if (m != 0 && m != 3) {
            func_800DEE08(2, 3, -1, -1);
            func_800DEE08(4, 3, -1, -1);
            D_80112DF8[3] = 1;
            func_8002DB4C(0x3C);
        } else {
            if (D_80112DF8[3] == 1) {
                func_800DEE08(2, 0, 0, 0);
                func_800DEE08(4, 0, 0, 0);
                D_80112DF8[0] = 0xF;
                D_80112DF8[1] = 0;
            }
        }
    }
    if (((OVL2_CX->f12C & 0x20) && (OVL2_CX->f128 & 0x5F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            func_800DEE08(2, 3, -1, -1);
            func_800DEE08(4, 3, -1, -1);
            D_80112DF8[3] = 2;
            func_8002DB4C(0x3B);
            return;
        } else {
            if (D_80112DF8[3] == 2) {
                func_800DEE08(2, 0, 0, 0);
                func_800DEE08(4, 0, 0, 0);
                D_80112DF8[0] = 0xD;
                D_80112DF8[1] = 0;
            }
        }
    }
}
