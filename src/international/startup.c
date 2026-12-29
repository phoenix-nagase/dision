#include "common.h"

/* __main checks the guard. crt0 records the heap before calling InitHeap. */
int startupHooksCalled = 0;
void *startupHeapStart = 0;
u32 startupHeapBytes = 0;

/* The linker supplies three address/length pairs. Data ends at the GP
 * anchor, excluding aux small data. BSS skips the saved return slot
 * and the following word even though crt0 clears both. */
extern u8 startupText[], startupTextSize[];
extern u8 startupData[], startupDataSize[];
extern u8 startupBss[], startupBssSize[];

typedef struct {
    u8 *start;
    u32 bytes;
} StartupSection;

StartupSection startupSections[3] = {
    {startupText, (u32)startupTextSize},
    {startupData, (u32)startupDataSize},
    {startupBss, (u32)startupBssSize}
};

/* crt0 takes eight bytes off the top, then reserves space for the stack. */
u32 startupStackBytes = 0x8000;
u32 startupStackTop = 0x800000;
