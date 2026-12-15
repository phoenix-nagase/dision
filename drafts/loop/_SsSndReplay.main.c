/* claude-sonnet-5-5, round 4 of 7: 4 word(s) differ */
#include "common.h"

typedef struct {
    char pad0[0x14];
    char f14;
    char pad15[0x98 - 0x15];
    int f98;
    char pad9c[0xB0 - 0x9C];
} SndRec;

extern SndRec *D_801CDB48[];

void _SsSndReplay(short a0, short a1)
{
    SndRec **p = &D_801CDB48[a0];

    (*p)[a1].f14 = 1;
    (*p)[a1].f98 &= ~8;
}
