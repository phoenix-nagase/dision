/* claude-sonnet-5-5, round 2 of 5: 52 word(s) differ */
#include "common.h"

extern char *D_801CDB48[];
extern void _SsVmSeqKeyOff(int);
extern void func_8012F5D8(void);

void _SsSndStop(short a0, short a1)
{
    char **p;
    char *s;
    int off;
    int i;
    int v0, v1, a2, a3;
    short *h;

    p = &D_801CDB48[a0];
    off = a1 * 176;
    s = *p + off;
    *(int *)(s + 0x98) &= -2;
    *(int *)(*p + off + 0x98) &= -3;
    *(int *)(*p + off + 0x98) &= -9;
    *(int *)(*p + off + 0x98) &= -0x401;
    *(int *)(*p + off + 0x98) |= 4;
    _SsVmSeqKeyOff((short)(a0 | (a1 << 8)));
    func_8012F5D8();
    v0 = *(int *)(s + 0x84);
    v1 = *(int *)(s + 0x8C);
    a2 = *(unsigned short *)(s + 0x56);
    a3 = *(int *)(s + 4);
    h = (short *)s;
    s[0x14] = 0;
    *(int *)(s + 0x88) = 0;
    s[0x1C] = 0;
    s[0x18] = 0;
    s[0x19] = 0;
    s[0x1E] = 0;
    s[0x1A] = 0;
    s[0x1B] = 0;
    s[0x1F] = 0;
    s[0x17] = 0;
    s[0x21] = 0;
    s[0x1C] = 0;
    s[0x1D] = 0;
    s[0x15] = 0;
    s[0x16] = 0;
    *(int *)(s + 0x90) = v0;
    *(int *)(s + 0x94) = v1;
    *(short *)(s + 0x54) = a2;
    *(int *)s = a3;
    *(int *)(s + 8) = *(int *)(s + 4);
    for (i = 0; i < 16; i++) {
        s[i + 0x37] = i;
        s[i + 0x27] = 0x40;
        h[0x30] = 0x7F;
        h++;
    }
    *(short *)(s + 0x5C) = 0x7F;
    *(short *)(s + 0x5E) = 0x7F;
}
