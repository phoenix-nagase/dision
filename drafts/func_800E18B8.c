/* Needs: extern void func_800E1040(short, short, short, short, unsigned char); extern void func_800E0F88(short, short, short, short); */
void func_800E18B8(void)
{
    int s, i, h;

    func_800DEEA8(2);
    s = func_800DEE84(2);
    switch (s) {
    case 1:
    case 3:
        for (i = 0; i < 17 && i <= s; i++) {
            h = (s - i) * 7;
            if (h > 0x8C) {
                h = 0x8C;
            }
            func_800E1040(0xA8, 0x102 + i * 9, h, 2, 0);
        }
        h = s * 75 / 17;
        if (h > 0x4B) {
            h = 0x4B;
        }
        func_800E1040(0xE8, 0xA0, h, 2, 0);
        for (i = 0; i < 16 && i <= s; i++) {
            h = (s - i) * 242 / 20;
            if (h > 0xF2) {
                h = 0xF2;
            }
            func_800E0F88(0xE8 + i * 5, 0xA0, 0xE8 + i * 5, h + 0xA0);
        }
        h = s * 144 / 17;
        if (h > 0x90) {
            h = 0x90;
        }
        func_800E0F88(0xA8, 0x102, 0xA8, h + 0x102);
        break;
    case 2:
        for (i = 0; i < 17; i++) {
            func_800E1040(0xA8, 0x102 + i * 9, 0x8C, 2, 0);
        }
        func_800E1040(0xE8, 0xA0, 0x4B, 2, 0);
        for (i = 0; i < 16; i++) {
            func_800E0F88(0xE8 + i * 5, 0xA0, 0xE8 + i * 5, 0x192);
        }
        func_800E0F88(0xA8, 0x102, 0xA8, 0x192);
        break;
    }
}
