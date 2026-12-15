int func_800DEECC(void)
{
    int i;
    int off;
    volatile int *c = D_80112DC0;
    short *st;
    short *cur;
    short *mx;

    for (i = 0, off = 0; i < 16; i++, off += 2) {
        st = (short *)(off + c[0x16]);
        if (*st == 1) {
            cur = (short *)(off + c[0x14]);
            mx = (short *)(off + c[0x15]);
            if (*cur < *mx) {
                *cur = *cur + 1;
            } else {
                *st = 2;
            }
        }
        st = (short *)(off + c[0x16]);
        if (*st == 3) {
            cur = (short *)(off + c[0x14]);
            if (*cur > 0) {
                *cur = *cur - 1;
            } else {
                *st = 0;
            }
        }
    }
}
