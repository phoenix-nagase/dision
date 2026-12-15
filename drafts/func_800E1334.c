int func_800E1334(void)
{
    int i, j, a, b, c, m, bit;
    volatile int *p = D_80112DC0;
    volatile int *x, *y, *z;
    if (*(short *)((char *)p + 0x172) != 1) {
        return 0;
    }
    {
        x = p + 0x1C; y = p + 0x3C; z = p + 0x1D;
        for (i = 0; i < 32; i++) {
            m = y[i];
            a = z[i - 2];
            b = x[i];
            c = z[i];
            for (j = 0; j < 32; j++) {
                bit = 1 << j;
                if (m & bit) {
                    if (j > 0) b |= 1 << (j - 1);
                    if (j < 31) b |= 1 << (j + 1);
                    if (i & 1) {
                        if (i < 31) c |= bit;
                        if (i > 0) {
                            if (j == 0) a |= 3;
                            else if (j == 31) a |= 0xC0000000;
                            else a |= ((1 << (j - 1)) | bit) | (1 << (j + 1));
                        }
                    } else {
                        if (i < 31) {
                            if (j == 0) c |= 3;
                            else if (j == 31) c |= 0xC0000000;
                            else c |= ((1 << (j - 1)) | bit) | (1 << (j + 1));
                        }
                        if (i > 0) a |= 1 << j;
                    }
                }
            }
            z[i - 2] = a; x[i] = b; z[i] = c;
        }
        x = D_80112DC0 + 0x1C; y = D_80112DC0 + 0x3C;
        for (i = 0; i < 32; i++) {
            y[i] |= x[i];
            x[i] = 0;
        }
    }
}
