#include "common.h"
#include "ace3/structs.h"

Unk800C7180 panelSelection;
#ifndef REGION_INTERNATIONAL
PanelCue panelCue;
#endif

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Unk800C7180) == 16, "paired selection");
_Static_assert(sizeof(PanelCue) == 12, "cue state");
#endif
