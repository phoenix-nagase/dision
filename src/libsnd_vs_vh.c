#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_vs_vh", SsVabOpenHeadSticky);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_vs_vh", SsVabFakeHead);

int func_80131420(int a0, int a1) {
    return a1;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_vs_vh", _SsVabOpenHeadWithMode);
