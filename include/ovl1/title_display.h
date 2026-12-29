#ifndef OVL1_TITLE_DISPLAY_H
#define OVL1_TITLE_DISPLAY_H

#include "common.h"
#include "psyq/libapi.h"
#include "psyq/string.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "ovl1/menu_audio.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
#include "ovl1/menu_draw.h"

extern MenuTextState *menuTextState;
extern RECT *menuScratchRect;
extern MenuTileBuffers *menuTileBuffers;
extern unsigned char *menuHistory;
extern s32 **relocateOffsetList(void *list, ...);

void beginMenuExit(void);
void waitForMenuCardIdle(void);

#endif
