#include "common.h"
#include "vab.h"

VmProgram *vabProgramTables[VAB_SLOTS];
u8 *vabHeaders[VAB_SLOTS];
u16 voiceReleaseOffset;
