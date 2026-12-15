
void func_800D26F0(void)
{
    s32 r;
    s32 m;
    s32 f;

    r = func_800D3D90(D_800DD9D0->f5A);
    m = func_800D5C80();
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        return;
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 2) {
        if (D_800DD9D0->f5D < 2) {
            D_800DD9D0->f5D = D_800DD9D0->f5D + 1;
        } else {
            D_800DD9D0->f5D = 0;
        }
        func_8002DB4C(0x3D);
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 1) {
        if (D_800DD9D0->f5D == 0) {
            D_800DD9D0->f5D = 2;
        } else {
            D_800DD9D0->f5D = D_800DD9D0->f5D - 1;
        }
        func_8002DB4C(0x3D);
    }
    func_800DA9A8(6, D_800DD9D0->f5D == 0 ? 0 : 1);
    if (D_800DD9D0->f5D == 1) {
        func_800DA9A8(7, 0);
    } else {
        func_800DA9A8(7, 1);
    }
    if (D_800DD9D0->f5D == 2) {
        func_800DA9A8(8, 0);
    } else {
        func_800DA9A8(8, 1);
    }
    f = D_800BCE60->f12C;
    if (f & 0x10) {
        if ((m >> D_800DD9D0->f5D) & 1) {
            D_800DD9D0->f4C = 8;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x59);
            func_800DA9A8(4, 5);
        } else {
            func_8002DB4C(0x30);
        }
    } else if (f & 0x20) {
        D_800DD9D0->f4C = 2;
        D_800DD9D0->f4E = 0;
        func_800DA838(2, 1, 0, 0x14);
        func_800DA838(1, 3, -1, -1);
        func_800DC028(0);
        func_8002DB4C(0x3B);
    }
}
