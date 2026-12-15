extern int (*D_8010ACAC[])(char *);

void func_800DC0A0(void)
{
    int r = D_8010ACAC[((Ovl2Dd *)D_80112DDC)->f140](D_80112DDC + 0x13A);

    if (r == 1) {
        ((Ovl2Dd *)D_80112DDC)->f140 = ((Ovl2Dd *)D_80112DDC)->f140 + 1;
    }
    if (r == 2) {
        D_80112DDC[1] = 1;
        ((Ovl2Dd *)D_80112DDC)->f140 = 0;
        func_800DEE08(1, 1, 0, 0x1E);
        func_800DEDF0(2, 0x1000);
    }
}
