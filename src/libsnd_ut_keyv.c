#include "common.h"
#include "vab.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_ut_keyv", SsUtKeyOnV);

extern int D_801CDB3C;

int SsUtKeyOffV(s16 ch)
{
    int result;

    if (D_801CDB3C == 1) {
        result = -1;
    } else {
        D_801CDB3C = 1;
        if ((u16)ch >= SOUND_VOICES) {
            D_801CDB3C = 0;
            result = -1;
        } else {
            D_801CEBF0 = ch;
            _SsVmKeyOffNow(0);
            D_801CDB3C = 0;
            result = 0;
        }
    }
    return result;
}
