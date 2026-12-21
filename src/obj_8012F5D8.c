#include "common.h"

extern u16 D_801CEB78;

void resetVoiceReleaseOffset(void)
{
    D_801CEB78 = 0;
}
