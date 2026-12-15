/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 252, built 256 (63 word(s) differ word by word) */
#include "common.h"

typedef struct {
    char pad0[0x52];
    unsigned short unk52;
    unsigned short unk54;
    char pad56[0x3A];
    int unk90;
    char pad94[0x1C];
} SeqStruct;

extern SeqStruct *D_801CDB48[];
extern void _SsGetSeqData(short seq, short track);

void _SsSeqPlay(short seq, short track)
{
    SeqStruct *p;
    int temp;
    int sum;

    p = D_801CDB48[seq] + track;
    temp = p->unk90 - (short)p->unk54;
    if (temp > 0) {
        if ((short)p->unk52 > 0) {
            p->unk52--;
        } else if ((short)p->unk52 == 0) {
            p->unk52 = p->unk54;
            p->unk90--;
        } else {
            p->unk90 = temp;
        }
    } else if ((short)p->unk54 < p->unk90) {
        return;
    } else {
        sum = p->unk90;
        while (1) {
            _SsGetSeqData(seq, track);
            if (p->unk90 == 0)
                continue;
            sum += p->unk90;
            if (sum >= (short)p->unk54)
                break;
        }
        p->unk90 = sum - (short)p->unk54;
    }
}
