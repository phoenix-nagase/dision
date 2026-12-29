#ifndef OVL2_MENU_EFFECTS_H
#define OVL2_MENU_EFFECTS_H

#include "common.h"
#include "psyq/string.h"
#include "psyq/libetc.h"
#include "ovl2/structs.h"
#include "ovl2/ground_commands.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "ovl2/menu_list.h"
#include "ovl2/map_steps.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

extern char *groundView;
extern int menuFadeFrames;
extern char *stageScene;
extern PreviewEntry previewEntries[];
extern short D_80112E2C;
extern short D_80112E2E;
extern char *previewWorkBuffer;
extern void func_800A79A8(SVECTOR *, MATRIX *);

#endif
