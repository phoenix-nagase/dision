extern int func_800ADD48(void);
extern void func_800E1040(int, int, int, int, int);
extern void func_800E1118(int);
extern void func_800E1334(void);
extern void func_800E14D0(void);
extern void func_800E1258(void);

void func_800E2124(void)
{
    int i;
    int s0;
    int r;
    unsigned short *u;

    func_800E1118(0);
    func_800E1040((short)(((unsigned short *)D_80112DC4[0x16C / 4])[8] + 0xE),
                  (short)(D_80112DC0[0x18] % 156 + (((unsigned short *)D_80112DC4[0x16C / 4])[9] + 0xFC)),
                  0x80, 4, 1);
    func_800E1118(3);
    D_80112DC0[0x18] += 1;
    for (i = 0; i < 0x14; i++) {
        r = func_800ADD48();
        u = (unsigned short *)D_80112DC4[0x16C / 4];
        s0 = (short)(u[8] + r % 128 + 0xE);
        func_800E1040(s0, (short)(((unsigned short *)D_80112DC4[0x16C / 4])[9] + func_800ADD48() % 156 + 0xFC), 1, 2, 1);
    }
    func_800E1118(2);
    func_800E1334();
    func_800E14D0();
    func_800E1258();
}
