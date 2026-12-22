#include "common.h"
#include "vab.h"

typedef struct {
    s8 bank;
    u8 pad1[4];
    s8 program, index;
} VmSelection;

extern VmSelection D_801CEBD9;
extern s16 D_801CEBC2;
extern VmProgram *D_801CEAF8[];
extern u8 *D_801CEB38[], *D_801CEB80[];
extern u8 *D_801CEBCC;

int _SsVmVSetUp(short bank, short prog)
{
    if ((u16)bank >= VAB_SLOTS || vabState[bank] != VAB_READY || prog >= D_801CEBC2)
        return -1;

    D_801CEBCC = D_801CEB38[bank];
    D_801CEBC4 = D_801CEAF8[bank];
    D_801CEBD0 = D_801CEB80[bank];
    D_801CEBD9.bank = bank;
    D_801CEBD9.program = prog;
    D_801CEBD9.index = D_801CEBC4[prog].index;
    return 0;
}
