#ifndef OVL2_RESULTS_MENU_H
#define OVL2_RESULTS_MENU_H

#include "common.h"
#include "psyq/string.h"
#include "ovl2/debrief.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"

/* The two releases reserve these buffers at different points in scene setup. */
static inline void allocateMenuPalettes(void)
{
    OVL2_GS->paletteRect.x = 0x3F0;
    OVL2_GS->paletteRect.y = 0xF8;
    OVL2_GS->paletteRect.w = 0x10;
    OVL2_GS->paletteRect.h = 8;
    OVL2_GS->paletteTo = (int)allocResidentBytes(0x100);
    OVL2_GS->paletteFrom = (int)allocResidentBytes(OVL2_GS->paletteRect.h << 5);
}

#define OVL2_MN ((Ovl2Menu *)menuPicker)
typedef struct {
    int w[6];
} Ovl2Blk24;

extern long *menuPicker;
extern MenuMovieDecoder *menuMovieDecoder;
extern Ovl2Cam *stageScene;
extern MovieRequest *movieRequest;
extern char drawBundleB[];
extern short groundBundleIds[60];
extern int groundCueIds[4];
extern const char linkLostLabel[];
extern char rebootLabel[];
extern StreamSectorHeader *menuStreamHeader;
extern char modelIdLabel[];
extern char *statPanelLines[37][3];
extern u8 menuStreamChoices[240][2];
extern int (*groundLoadingScreenSteps[])(void);
extern void (*menuLoadSteps[14])(int);
extern void (*statPanelSteps[6])(void);
extern void drawOverlayString(char *);
extern int emitMenuDrawScripts(int);

TILE *emitMenuTile(Ovl2PrimSrc2 *s, TILE *p, u_long *ot);
POLY_G3 *emitMenuGouraudTriangle(Ovl2PolySrcG3 *s, POLY_G3 *p, u_long *ot);
int syncPictureMovieFrameOutput(MenuMovieDecoder *a0, int a1);
int expandPictureMovieFrameVlc(MenuMovieDecoder *p);

#endif
