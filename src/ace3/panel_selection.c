#include "common.h"
#include "ace3/structs.h"

PanelMessageSelection panelSelection;
#ifndef REGION_INTERNATIONAL
PanelCue panelCue;
#endif

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PanelMessageSelection) == 16, "paired selection");
_Static_assert(sizeof(PanelCue) == 12, "cue state");
#endif
