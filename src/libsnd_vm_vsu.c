#include "common.h"
#include "vab.h"

typedef struct {
    s8 bank;
    u8 pad1[4];
    s8 program, index;
} VmSelection;

extern VmSelection bootProgramSelection;

int _SsVmVSetUp(short bank, short prog)
{
    if ((u16)bank >= VAB_SLOTS || vabState[bank] != VAB_READY || prog >= vabProgramLimit)
        return -1;

    selectedVabHeader = vabHeaders[bank];
    selectedPrograms = vabProgramTables[bank];
    selectedTones = vabToneTables[bank];
    bootProgramSelection.bank = bank;
    bootProgramSelection.program = prog;
    bootProgramSelection.index = selectedPrograms[prog].index;
    return 0;
}
