/* claude-sonnet-5-5, round 1 of 4: size differs: retail 160, built 152 (11 word(s) differ word by word) (retail has 8 byte(s) of paddin */
#include "common.h"

extern char *D_801CDB48[];
extern void _SsVmSeqKeyOff(int x);

void _SsSndPause(short seq_access_num, short seq_num)
{
    char **e = &D_801CDB48[seq_access_num];
    int off = seq_num * 0xB0;
    char *p = *e + off;

    _SsVmSeqKeyOff((short)(seq_access_num | (seq_num << 8)));
    p[0x14] = 0;
    *(unsigned *)(*e + off + 0x98) &= ~2;
}
