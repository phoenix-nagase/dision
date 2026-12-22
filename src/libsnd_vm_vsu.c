#include "common.h"
#include "vab.h"

typedef struct {
    s8 bank;
    u8 pad1[4];
    s8 program, index;
} VmSelection;

extern VmSelection D_801CEBD9;

int _SsVmVSetUp(short bank, short prog)
{
    if ((u16)bank >= VAB_SLOTS || vabState[bank] != VAB_READY || prog >= vabProgramLimit)
        return -1;

    selectedVabHeader = vabHeaders[bank];
    selectedPrograms = vabProgramTables[bank];
    selectedTones = vabToneTables[bank];
    D_801CEBD9.bank = bank;
    D_801CEBD9.program = prog;
    D_801CEBD9.index = selectedPrograms[prog].index;
    return 0;
}
