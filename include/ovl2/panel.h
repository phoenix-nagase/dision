#ifndef OVL2_PANEL_H
#define OVL2_PANEL_H

#include "ovl2/structs.h"
#include "psyq/libgpu.h"

extern MenuCardState *menuCardState;
extern Ovl2Cam *stageScene;
extern u_long *drawSceneObjects(s32, u_long *, u_long *, s32 *);
extern CardHeader *cardHeader;
extern Ovl2Cur *drawScriptCursor;
int getDrawSlotOffset(int a, int b, unsigned short *out);
void setDrawSlotOffset(int a0, int a1, short a2, short a3);
extern LINE_F3 *emitMenuThreePointLinePair(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot);
extern LINE_F4 *emitMenuFourPointLinePair(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot);
extern void setStreamMono(int);
extern void applyStreamMix(void);
extern void printZeroFilledOverlayQuadText(char *fmt, ...);

#define OVL2_DF0 menuCardState
#define OVL2_DD ((Ovl2Dd *)panelMenuState)
#define OVL2_DC0 ((MenuGridPrefix *)menuGridState)
#define MENU_SELECTION_BYTES ((u8 *)OVL2_DC0->selection)

typedef struct {
    MenuGridPrefix prefix;
    char pad64[0x0C];
    u32 scratch[32];
    u32 active[32];
    s16 timer, mode;
    u16 word, bit;
    POLY_FT4 cells[2][273];
    POLY_FT4 cursor[2];
} MenuTimer;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuGridPrefix) == 0x64, "grid prefix");
_Static_assert(__builtin_offsetof(MenuGridPrefix, ramps[0]) == 0x50, "ramp values");
_Static_assert(__builtin_offsetof(MenuGridPrefix, ramps[1]) == 0x54, "ramp limits");
_Static_assert(__builtin_offsetof(MenuGridPrefix, ramps[2]) == 0x58, "ramp states");
_Static_assert(__builtin_offsetof(MenuGridPrefix, selection) == 0x5C, "draw selection");
_Static_assert(__builtin_offsetof(MenuGridPrefix, scrollTick) == 0x60, "scroll tick");
_Static_assert(__builtin_offsetof(MenuTimer, scratch) == 0x70, "grid scratch");
_Static_assert(__builtin_offsetof(MenuTimer, active) == 0xF0, "grid flags");
_Static_assert(__builtin_offsetof(MenuTimer, cells[0][1].y1) == 0x1B2, "seed 59");
_Static_assert(__builtin_offsetof(MenuTimer, cursor) == 0x56C8, "cursor pair");
_Static_assert(sizeof(MenuTimer) == 0x5718, "grid allocation");
#endif

int handleControlOptionsInput(void);
void drawControlButtonLabels(void);
void setControlPageTextStyle(void);
void switchControlBindingView(void);

int stepBank0DrawSlotMotion(int a);
void *emitDrawModeCommand(void *command, u_long *ot, MenuDrawMotion *record);
void *emitDrawScriptLine(void *command, u_long *ot, MenuDrawMotion *record);
void *emitDrawScriptScaledQuad(void *command, u_long *ot, MenuDrawMotion *record);
void *emitDrawScriptSprite(void *command, u_long *ot, MenuDrawMotion *record);
void *emitDrawScriptTile(void *command, u_long *ot, MenuDrawMotion *record);
void *selectDrawScriptSegment(void *command, u_long *ot, MenuDrawMotion *record);
void *skipDrawScriptOperand16(void *command, u_long *ot, MenuDrawMotion *record);
void stepMenuRamps(void);

char *formatMenuSaveTime(int idx);
char *saveDifficultyLabel(int a);
char *saveFactionLabel(int a);
char *saveMissionLabel(int a);
char *shortDifficultyLabel(int a);
int isMenuAccountOccupied(int a0);
int scanMenuCardDirectory(int idx);
int stepAccountIndexRead(int a, int b);
int stepAccountReads(int a, int b);
int stepSaveRecordReads(int a, int b, int c);

#endif
