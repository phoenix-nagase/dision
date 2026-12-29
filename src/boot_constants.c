#include "common.h"
#include "boot.h"

const int bootPhaseFrames[3] = {3, 120, 304};
#ifdef REGION_INTERNATIONAL
const BootPath bootExecutablePath = {"\\ACE.BIN;1"};
const char bootFallbackPath[] = "cdrom:\\ACE.EXE;1";
const char bootTimOpenError[] = "Can't open TIM [%08x]\n";
const char bootTimReadError[] = "Can't read TIM [%08x]\n";
#else
const BootPath bootExecutablePath = {"\\ACE3.BIN;1"};
#endif

/* The draw routine repeats rows in symmetric pairs, starting at the
   center, then filling in progressively smaller gaps. */
#define ROW_PAIR(delta) (32 - (delta)), (32 + (delta))
const BootRowOrder bootRowOrder = {{
    32,
    ROW_PAIR(8), ROW_PAIR(16), ROW_PAIR(24),
    ROW_PAIR(4), ROW_PAIR(12), ROW_PAIR(20), ROW_PAIR(28),
    ROW_PAIR(2), ROW_PAIR(6), ROW_PAIR(10), ROW_PAIR(14),
    ROW_PAIR(18), ROW_PAIR(22), ROW_PAIR(26), ROW_PAIR(30)
}};
#undef ROW_PAIR
