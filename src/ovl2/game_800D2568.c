#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"
#include "psyq/string.h"
#include "psyq/libetc.h"
#include "ovl2/structs.h"
#include "ovl2/menu_banks.h"
#include "ovl2/menu_modes.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "ace3/game_frame.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern MenuCardState *menuCardState;
extern unsigned char *saveMenuState;
struct MenuSelectionView { char pad[0x5C]; unsigned char *selectionBytes; };
extern u32 panelStreamRequest[3];
extern u8 recordSelectionIds[20];
extern Ovl2Cam *stageScene;
extern GameFrame *gameFrames; /* Resident gameFrames. */
extern void updateCameraPose(Unk800BCE54_28 *);
extern u_long *drawSceneObjects(s32, u_long *, u_long *, s32 *);
extern char menuCardDirectoryPattern[];
extern CardHeader *cardHeader;
extern Ovl2Cur *drawScriptCursor;
extern int (*segmentTransforms[6])(void);
extern void (*menuLoadSteps[14])(int);
extern u8 panelOrder0[], panelOrder1[], panelOrder2[], panelOrder3[];
extern Ovl2GLine3 panelLines0[], panelLines1[], panelLines2[], panelLines3[];
extern Ovl2TexRect panelLabelRects[];
extern Ovl2TexRect panelOptionRects[];
int getDrawSlotOffset(int a, int b, unsigned short *out);
extern void setOverlayTextOrderingTable(int);
void setDrawSlotOffset(int a0, int a1, short a2, short a3);
extern unsigned char panelLineCounts[];
extern LINE_F3 *emitMenuThreePointLinePair(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot);
extern LINE_F4 *emitMenuFourPointLinePair(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot);
typedef struct { int p0, p1, p2; u8 r, g, b, abe, f10; } Ovl2GLine3Src;
typedef struct { int p0, p1, p2, p3; u8 r, g, b, abe, f14; } Ovl2GLine4Src;
extern Ovl2GLine4 panelExtraLines[];
extern void setStreamMono(int);
extern void applyStreamMix(void);
extern void printZeroFilledOverlayQuadText(char *fmt, ...);
extern const char *recordMissionNames[61];
extern const char *recordGroupNames[6];
/* menuGraphics as drawMenuChoicePointers reads it: the ordering table, the selected slot, an origin record and four pointer slots (position, angle, speed). */
typedef struct {
    char pad0[8];
    u_long *activeOrderingTable;
    char padC[0x7E - 0xC];
    u8 menuChoice;
    char pad7F[0x16C - 0x7F];
    short *bank0MotionRecords;
    char pad170[0x184 - 0x170];
    struct { short x, y; } f184[4];
    short pointerAngles[4];
    short pointerAngularSpeeds[4];
} Ovl2Dc4;
#define OVL2_DC4 ((Ovl2Dc4 *)menuGraphics)
/* Per-slot blocks copied between the context (0x5C each at 0x15C) and the save record (0x44 each at 0x2C4). */
typedef struct { short b[12]; } Ovl2SlotTail;
typedef struct { short buttons[20]; Ovl2SlotTail options; int flags; } Ovl2RecSlot;
/* The context seen from a slot's start: its halfword table at 0x15C, the tail block at 0x19C and a word at 0x1B4. */
typedef struct { char pad0[0x15C]; short buttons[32]; Ovl2SlotTail options; int flags; } Ovl2CxSlotAt;
/* The 0x480-byte save record behind MenuCardState.workingAccount, as packAccountRecord fills it. */
typedef struct {
    char pad0[4];
    int saveId;
    char pad8[0xC];
    short selectedSaveSlot;
    u16 f16;
    u8 stageOptionBits[2];
    u8 stageEntryBits[8];
    short bestFrames0[0x3C];
    short bestFrames1[0x3C];
    short bestFrames2[0x3C];
    short bestFrames3[0x3C];
    u8 packedBestRank0[0x1E];
    u8 packedBestRank1[0x1E];
    u8 packedBestRank2[0x1E];
    u8 packedBestRank3[0x1E];
    u8 f27A[0x14];
    u8 packedPictureStatus[0x2D];
    char pad2BB[5];
    short totalDebriefEvents;
    short f2C2;
    Ovl2RecSlot packedPadProfiles[6];
    u8 audioFlags;
    u8 voiceVolume;
    u8 cdVolume;
    char pad45F;
    short screenX;
    short screenY;
    u8 f464;
    char pad465[3];
    int optionBits;
    u8 f46C[0x11];
} Ovl2McFull;
extern Ovl2List *resultsList;

#define SAVE_MENU ((SaveMenuState *)saveMenuState)
#define OVL2_DF0 menuCardState

/* panelMenuState's record seen as its per-mode tables: state bytes at 0x14..0x23, 16-byte rows at 0x24, 4-byte rows at 0x84..0xB3, line lists at 0xB8, row order lists at 0xC8. */
typedef struct {
    char pad0[8];
    void *packetCursor;
    short controlPage;
    short controlRow;
    int bindingEditorActive;
    u8 f14;
    u8 f15[6];
    u8 f1B, f1C, f1D, f1E, f1F, f20, f21, axisEditStep, buttonEditStep;
    u8 buttonBindings[6][0x10];
    u8 axisBindings[3][4];
    u8 f90[3][4];
    u8 axisReversed[3][4];
    u8 fA8[3][4];
    char padB4[4];
    Ovl2GLine3 *buttonLines[4];
    u8 *buttonRowOrder[4];
    char padD8[8];
    int deviceCheckPending;
    int pageReloadPending;
    int lastDeviceKind;
    char padEC[0x106 - 0xEC];
    short savedScreenX;
    short savedScreenY;
} Ovl2DdTab;
#define OVL2_DDT ((Ovl2DdTab *)panelMenuState)
#define OVL2_DC0 ((MenuGridPrefix *)menuGridState)
#define MENU_SELECTION_BYTES (((struct MenuSelectionView *)menuGridState)->selectionBytes)

#define ROW_D2568 (panelMenuState[4])
#define PAD_HELD_D2568 (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG_D2568 (*(u32 *)(gameDisplayState + 0x12C))
#define PAD_REP_D2568 (*(u32 *)(gameDisplayState + 0x130))

void handlePanelMenuInput(void)
{
    int lock;
    int moved;

    lock = *(u32 *)(gameDisplayState + 0x96C) & 0x10;
    setDrawSelectionByte(0x3E, 1);
    moved = 0;
    switch (ROW_D2568) {
    case 0:
        if ((PAD_REP_D2568 & 3) && !lock) {
            ROW_D2568 = 2;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 1;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 4;
            moved = 1;
        }
        break;
    case 1:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 3;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 4;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 0;
            moved = 1;
        }
        break;
    case 2:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 0;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 3;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 5;
            moved = 1;
        }
        break;
    case 3:
        if (PAD_REP_D2568 & 3) {
            ROW_D2568 = 1;
            moved = 1;
        }
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 5;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            moved = 1;
            if (lock)
                ROW_D2568 = 5;
            else
                ROW_D2568 = 2;
        }
        break;
    case 4:
        setDrawSelectionByte(0x3E, 0);
        if (PAD_REP_D2568 & 8) {
            ROW_D2568 = 0;
            moved = 1;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 1;
            moved = 1;
        }
        break;
    case 5:
        setDrawSelectionByte(0x3E, 0);
        if (PAD_REP_D2568 & 8) {
            moved = 1;
            if (lock)
                ROW_D2568 = 3;
            else
                ROW_D2568 = 2;
        }
        if (PAD_REP_D2568 & 4) {
            ROW_D2568 = 3;
            moved = 1;
        }
        break;
    }
    if ((ROW_D2568 < 4 || ROW_D2568 > 5) && (PAD_REP_D2568 & 3) && moved)
        playGameSample(0x3D);
    if ((PAD_REP_D2568 & 0xC) && moved)
        playGameSample(0x3D);
    setDrawSelectionByte(5, ROW_D2568);
    if (ROW_D2568 >= 4 && ROW_D2568 <= 5) {
        if ((PAD_TRIG_D2568 & 0x40) && !(PAD_HELD_D2568 & 0x2F) && menuGraphics[0x90 / 4] != 5) {
            panelMenuState[1] = 3;
            panelMenuState[3] = 0;
            setMenuRamp(1, 3, -1, -1);
            reverseDrawSlotMotion(0, 1);
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(0xF, 3, -1, -1);
            playGameSample(0x3C);
            playGameSample(0x5B);
        }
    } else {
        if ((PAD_TRIG_D2568 & 0x10) && !(PAD_HELD_D2568 & 0x2F) && menuGraphics[0x90 / 4] != 5) {
            panelMenuState[1] = 3;
            panelMenuState[3] = 0;
            setMenuRamp(1, 3, -1, -1);
            if (ROW_D2568 == 2)
                OVL2_GS->loadStep = 1;
            if (ROW_D2568 == 3)
                setMenuRamp(0xF, 3, -1, -1);
            reverseDrawSlotMotion(0, 1);
            setMenuRamp(2, 3, -1, -1);
            playGameSample(0x3C);
            playGameSample(0x5B);
        }
    }
    if ((PAD_TRIG_D2568 & 0x20) && !(PAD_HELD_D2568 & 0x5F)) {
        panelMenuState[1] = 3;
        panelMenuState[3] = 1;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        playGameSample(0x3B);
        playGameSample(0x5B);
        PAD_TRIG_D2568 = 0;
    }
}

void finishPanelMenuSelection(void)
{
    if (getMenuRampState(1) != 0) {
        return;
    }
    if (OVL2_GS->loadStep != 0) {
        return;
    }
    if (panelMenuState[5] == 1) {
        panelMenuState[1] = 4;
        return;
    }
    switch (panelMenuState[3]) {
    case 0:
        if (panelMenuState[4] == 0) {
            panelMenuState[0] = 1;
        }
        if (panelMenuState[4] == 1) {
            panelMenuState[0] = 3;
        }
        if (panelMenuState[4] == 2) {
            panelMenuState[0] = 5;
        }
        if (panelMenuState[4] == 3) {
            OVL2_GS->menuStep = 0;
            panelMenuState[0] = 6;
            setActiveDrawSlotMask(2, 0);
            setActiveDrawSlotMask(0, 0x8000);
            initDrawSlotMotion(0, 0xF);
        }
        if ((unsigned char)(panelMenuState[4] - 4) < 2) {
            OVL2_GS->menuStep = 0;
            panelMenuState[0] = 0xA;
            setActiveDrawSlotMask(2, 0);
            setActiveDrawSlotMask(0, 0);
        }
        setMenuRamp(1, 1, 0, 0x28);
        panelMenuState[1] = 0;
        setMenuRamp(2, 1, 0, 0x28);
        playGameSample(0x5A);
        break;
    case 1:
        panelMenuState[2] = 1;
        break;
    }
}

void stepThreeWayChoiceOpening(void)
{
    if (getDrawSlotPhase(0, 1) == 0) {
        (*(int *)(*(int *)&menuGraphics + 0x1A4))++;
    }
    if (getMenuRampState(1) == 2) {
        *(char *)(*(int *)&panelMenuState + 1) = 5;
    }
    setDrawSelectionByte(5, *(unsigned char *)(*(int *)&panelMenuState + 5));
}

void stepThreeWayChoice(void)
{
    if (OVL2_CX->pressedOrRepeat & 8) {
        unsigned value = panelMenuState[5];
        panelMenuState[5] = value < 3U ? value + 1 : 1;
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        unsigned value = panelMenuState[5];
        panelMenuState[5] = value < 2U ? 3 : value - 1;
    }
    setDrawSelectionByte(5, panelMenuState[5]);
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        unsigned selected = panelMenuState[5];
        if (selected == 3) {
            OVL2_GS->loadStep = selected;
        }
        panelMenuState[1] = 6;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        reverseDrawSlotMotion(0, 1);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        panelMenuState[5] = 0;
        panelMenuState[1] = 6;
        setMenuRamp(1, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
}

int finishThreeWayChoice(void)
{
    unsigned char *p;
    unsigned char *q;
    int c;
    int d;

    if (getMenuRampState(1) != 0)
        return;
    if (OVL2_GS->loadStep != 0)
        return;

    p = panelMenuState;
    c = p[5];
    if (c == 0)
    {
        p[1] = 1;
        setMenuRamp(1, 1, 0, 0x28);
        setActiveDrawSlotMask(2, 1);
        return;
    }
    if (c == 1)
        p[0] = 7;

    q = panelMenuState;
    d = q[5];
    if (d == 2)
    {
        q[0] = 8;
        q = panelMenuState;
        d = q[5];
    }
    if (d == 3)
        q[0] = 9;

    panelMenuState[1] = 0;
}

void initControlMenu(void)
{
    int i;

    panelMenuState[1] += 1;
    panelMenuState[2] = 0;
    setMenuRamp(1, 0, 0, 0);
    setMenuRamp(2, 0, 0, 0);
    setActiveDrawSlotMask(2, 0xC);
    setActiveDrawSlotMask(0, 1);
    resetDrawSlotOffset(2, 2);
    resetDrawSlotOffset(2, 3);
    uploadMenuTimBundle(*(int *)(menuGraphics[7] + 0xC));
    OVL2_DDT->controlRow = 0;
    panelMenuState[0x14] = 0;
    for (i = 0; i < 4; i++) {
        (panelMenuState + i)[0x15] = 0;
    }
    OVL2_DDT->deviceCheckPending = 1;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[0xB] = 4;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[0xA] = 0;
    setDrawSelectionByte(0x3E, 0);
    loadControlMenu();
}

void controlPage0TextNoOp(void) {
}

void setControlPage1TextStyle(void)
{
    selectOverlayFont(6);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void setControlPage2TextStyle(void)
{
    selectOverlayFont(6);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void setControlPage3TextStyle(void)
{
    int x;

    selectOverlayFont(6);
    x = 0x80;
    setOverlayTextColor(x, x, x);
}

void setControlPageTextStyle(void)
{
    if (((Ovl2Dd *)panelMenuState)->controlPage == 0)
        controlPage0TextNoOp();
    if (((Ovl2Dd *)panelMenuState)->controlPage == 1)
        setControlPage1TextStyle();
    if (((Ovl2Dd *)panelMenuState)->controlPage == 2)
        setControlPage2TextStyle();
    if (((Ovl2Dd *)panelMenuState)->controlPage == 3)
        setControlPage3TextStyle();
}

void enableOverlayTextHighlight(void)
{
    setOverlayTextHighlight(1);
}

int resolveControlButtonLabel(int arg)
{
    if (arg == 0x13) {
        if (panelMenuState[0xB4] == 1) {
            return 0x15;
        }
    }
    if (arg == 0xE) {
        if (panelMenuState[0xB5] == 1) {
            return 0x16;
        }
    }
    if (arg == 0xF) {
        if (panelMenuState[0xB5] == 1) {
            return 0x17;
        }
    }
    return arg;
}

void drawControlPage0ButtonLabels(void)
{
    unsigned char *p;
    unsigned char *q;
    int m;
    int i;

    p = panelMenuState + 0x24;
    q = panelMenuState + 0x84;
    m = 0;
    if (panelMenuState[0x23] != 0) {
        for (i = 0xA; i < 0x20; i++) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[i] = 0;
        }
        for (i = 0; i < 0xF; i++) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[p[i] + 0xA] = 1;
        }
        for (i = 0; i < 4; i++) {
            if (q[i] < 8) {
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[q[i] + 0xA] = 1;
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[q[i] + 0xB] = 1;
            }
        }
    } else {
        for (i = 0xA; i < 0x20; i++) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[i] = 0;
        }
    }
    m |= 1 << panelMenuState[0x1F];
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x95, &panelLabelRects[resolveControlButtonLabel(p[0])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 5) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 6) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x15C, &panelLabelRects[resolveControlButtonLabel(p[6])], ((m >> 7) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x8A, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 8) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xA9, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 9) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xC7, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 10) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xE5, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 11) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x103, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 12) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x121, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 13) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x13F, &panelLabelRects[resolveControlButtonLabel(p[13])], ((m >> 14) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x15D, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 15) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
}

void drawControlPage1ButtonLabels(void)
{
    unsigned char *p;
    int m;

    p = panelMenuState + 0x34;
    m = 1 << panelMenuState[0x1F];
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 5) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xB7, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 6) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xD8, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 7) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xF9, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 8) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x11A, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 9) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x13B, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 10) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
}

void drawControlPage2ButtonLabels(void)
{
    unsigned char *p;
    int m;

    p = panelMenuState + 0x44;
    m = 1 << panelMenuState[0x1F];
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xA0, &panelLabelRects[resolveControlButtonLabel(p[0])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xC1, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0xE2, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x103, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x124, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 5) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x28, 0x145, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 6) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x95, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 7) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xB4, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 8) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xD3, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 9) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xF2, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 10) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x111, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 11) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x130, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 12) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x14F, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 13) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
}

void drawControlPage3ButtonLabels(void)
{
    unsigned char *d;
    unsigned char *p;
    int m;

    d = panelMenuState;
    p = d + 0x54;
    m = 1 << d[0x1F];
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x29, 0x96, &panelLabelRects[resolveControlButtonLabel(p[1])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x29, 0xB5, &panelLabelRects[resolveControlButtonLabel(p[8])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x29, 0xEE, &panelLabelRects[resolveControlButtonLabel(d[0x54])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x29, 0x10C, &panelLabelRects[resolveControlButtonLabel(p[7])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x29, 0x154, &panelLabelRects[resolveControlButtonLabel(p[14])], ((m >> 5) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x90, 0x91, &panelLabelRects[resolveControlButtonLabel(p[2])], ((m >> 6) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x90, 0xB1, &panelLabelRects[resolveControlButtonLabel(p[3])], ((m >> 7) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x90, 0xD0, &panelLabelRects[resolveControlButtonLabel(p[4])], ((m >> 8) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0x90, 0xF1, &panelLabelRects[resolveControlButtonLabel(p[5])], ((m >> 9) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x96, &panelLabelRects[resolveControlButtonLabel(p[11])], ((m >> 10) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xB5, &panelLabelRects[resolveControlButtonLabel(p[12])], ((m >> 11) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0xEE, &panelLabelRects[resolveControlButtonLabel(p[10])], ((m >> 12) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad(0xFC, 0x10C, &panelLabelRects[resolveControlButtonLabel(p[9])], ((m >> 13) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    if (getMenuRampState(6) == 2) {
        setOverlayTextOrderingTable(menuGraphics[2]);
    }
    setOverlayTextOrderingTable(-1);
}

void drawControlButtonLabels(void)
{
    Ovl2Dd *p;

    p = (Ovl2Dd *)*(int *)&panelMenuState;
    if (p->controlPage == 0)
        drawControlPage0ButtonLabels();
    p = (Ovl2Dd *)*(int *)&panelMenuState;
    if (p->controlPage == 1)
        drawControlPage1ButtonLabels();
    p = (Ovl2Dd *)*(int *)&panelMenuState;
    if (p->controlPage == 2)
        drawControlPage2ButtonLabels();
    p = (Ovl2Dd *)*(int *)&panelMenuState;
    if (p->controlPage == 3)
        drawControlPage3ButtonLabels();
}

void drawControlPage0AxisLabels(void)
{
    unsigned short pos[4];
    int d[4];
    unsigned char *p;
    unsigned char *q;
    int m;

    p = panelMenuState + 0x84;
    q = panelMenuState + 0x9C;
    m = 0;
    switch (p[0]) {
    case 0:
    case 6:
    case 8:
        d[0] = q[0];
        break;
    default:
        d[0] = 0;
        break;
    }
    switch (p[1]) {
    case 0:
    case 6:
    case 8:
        d[1] = q[1];
        break;
    default:
        d[1] = 0;
        break;
    }
    switch (p[2]) {
    case 0:
    case 6:
    case 8:
        d[2] = q[2];
        break;
    default:
        d[2] = 0;
        break;
    }
    switch (p[3]) {
    case 0:
    case 6:
    case 8:
        d[3] = q[3];
        break;
    default:
        d[3] = 0;
        break;
    }
    m |= 1 << panelMenuState[0x1E];
    getDrawSlotOffset(2, 9, pos);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x9B, &panelOptionRects[p[0] + d[0]], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x130, &panelOptionRects[p[0] + (1 - d[0])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] - 1), 0xE7, &panelOptionRects[p[1] + d[1]], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x52), 0xE7, &panelOptionRects[p[1] + (1 - d[1])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x9B, &panelOptionRects[p[2] + d[2]], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x130, &panelOptionRects[p[2] + (1 - d[2])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xBC), 0xE7, &panelOptionRects[p[3] + d[3]], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x10F), 0xE7, &panelOptionRects[p[3] + (1 - d[3])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
}

void drawControlPage1AxisLabels(void)
{
    unsigned char *options;
    unsigned char *direction;
    int mask;
    int other;
    int swap;
    void *next;
    int style;

    options = panelMenuState + 0x88;
    direction = panelMenuState + 0xA0;
    mask = 0;
    switch (options[3]) {
    case 0:
    case 6:
    case 8:
        swap = direction[0];
        break;
    default:
        swap = 0;
        break;
    }
    mask |= 1U << panelMenuState[0x1E];
    style = ((mask >> 4) & 1) + 1;
    next = appendTexturedPanelQuad(0x28, 0x14F, panelOptionRects + (options[3] + swap), style, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = next;
    other = options[3] + 1;
    other -= swap;
    next = appendTexturedPanelQuad(0x7A, 0x14F, panelOptionRects + other, style, next);
    ((Ovl2Dd *)panelMenuState)->packetCursor = next;
}

void drawControlPage3AxisLabels(void)
{
    unsigned short pos[4];
    int d[4];
    unsigned char *p;
    unsigned char *q;
    int m;

    p = panelMenuState + 0x90;
    q = panelMenuState + 0xA8;
    m = 0;
    switch (p[0]) {
    case 0:
    case 6:
    case 8:
        d[0] = q[0];
        break;
    default:
        d[0] = 0;
        break;
    }
    switch (p[1]) {
    case 0:
    case 6:
    case 8:
        d[1] = q[1];
        break;
    default:
        d[1] = 0;
        break;
    }
    switch (p[2]) {
    case 0:
    case 6:
    case 8:
        d[2] = q[2];
        break;
    default:
        d[2] = 0;
        break;
    }
    switch (p[3]) {
    case 0:
    case 6:
    case 8:
        d[3] = q[3];
        break;
    default:
        d[3] = 0;
        break;
    }
    m |= 1 << panelMenuState[0x1E];
    getDrawSlotOffset(2, 0xB, pos);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x9B, &panelOptionRects[p[0] + d[0]], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x2D), 0x130, &panelOptionRects[p[0] + (1 - d[0])], ((m >> 1) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] - 1), 0xE7, &panelOptionRects[p[1] + d[1]], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x52), 0xE7, &panelOptionRects[p[1] + (1 - d[1])], ((m >> 2) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x9B, &panelOptionRects[p[2] + d[2]], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xEB), 0x130, &panelOptionRects[p[2] + (1 - d[2])], ((m >> 3) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0xBC), 0xE7, &panelOptionRects[p[3] + d[3]], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
    ((Ovl2Dd *)panelMenuState)->packetCursor = appendTexturedPanelQuad((short)(pos[0] + 0x10F), 0xE7, &panelOptionRects[p[3] + (1 - d[3])], ((m >> 4) & 1) + 1, ((Ovl2Dd *)panelMenuState)->packetCursor);
}

void drawControlAxisLabels(void) {
    Ovl2Dd *p;

    p = (Ovl2Dd *)panelMenuState;
    if (p->controlPage == 0) {
        drawControlPage0AxisLabels();
    }
    p = (Ovl2Dd *)panelMenuState;
    if (p->controlPage == 1) {
        drawControlPage1AxisLabels();
    }
    p = (Ovl2Dd *)panelMenuState;
    if (p->controlPage == 3) {
        drawControlPage3AxisLabels();
    }
}

void openControlBindingEditor(void)
{
    int i;

    ((Ovl2Dd *)panelMenuState)->bindingEditorActive = 1;
    panelMenuState[0x1E] = 0;
    panelMenuState[0x1F] = 0;
    for (i = 0; i < 0xF; i++) {
        (*(char **)((char *)menuGridState + 0x5C))[i + 8] = 0;
    }
    if (((Ovl2Dd *)panelMenuState)->controlPage == 0) {
        resetDrawSlotOffset(2, 4);
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 9);
            setActiveDrawSlotMask(2, 0x210);
        } else {
            resetDrawSlotOffset(2, 5);
            setActiveDrawSlotMask(2, 0x30);
        }
    }
    if (((Ovl2Dd *)panelMenuState)->controlPage == 1) {
        resetDrawSlotOffset(2, 4);
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 0xA);
            setActiveDrawSlotMask(2, 0x410);
        } else {
            resetDrawSlotOffset(2, 6);
            setActiveDrawSlotMask(2, 0x50);
        }
    }
    if (((Ovl2Dd *)panelMenuState)->controlPage == 2) {
        resetDrawSlotOffset(2, 4);
        resetDrawSlotOffset(2, 7);
        setActiveDrawSlotMask(2, 0x90);
        panelMenuState[0x1C] = 1;
    }
    if (((Ovl2Dd *)panelMenuState)->controlPage == 3) {
        resetDrawSlotOffset(2, 4);
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 0xB);
            setActiveDrawSlotMask(2, 0x810);
        } else {
            resetDrawSlotOffset(2, 8);
            setActiveDrawSlotMask(2, 0x110);
        }
        setMenuRamp(4, 2, 0xA, 0xA);
        setMenuRamp(5, 2, 0xA, 0xA);
        setMenuRamp(6, 0, 0, 0);
        setMenuRamp(7, 0, 0, 0);
        setMenuRamp(2, 0, 0, 0);
    }
    setMenuRamp(1, 0, 0, 0);
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int handleControlOptionsInput(void)
{
    int n;

    n = OVL2_DDT->controlPage;
    if (n == 2 && (unsigned short)(OVL2_DDT->controlRow - 2) < 2) {
        OVL2_DDT->controlRow = 0;
    }
    if ((OVL2_CX->pressed & 0x40) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DDT->controlRow != 4) {
        playGameSample(0x3C);
        OVL2_CX->pressed = 0;
        OVL2_DDT->controlRow = 4;
        panelMenuState[0x1E] = 0;
        panelMenuState[0x1F] = 0;
    }
    if (n < 4) {
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (OVL2_DDT->controlRow < 4) {
                OVL2_DDT->controlRow++;
            } else {
                OVL2_DDT->controlRow = 0;
            }
            if (n == 2 && OVL2_DDT->controlRow == 2) {
                OVL2_DDT->controlRow += 2;
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DDT->controlRow > 0) {
                OVL2_DDT->controlRow--;
            } else {
                OVL2_DDT->controlRow = 4;
            }
            if (n == 2 && OVL2_DDT->controlRow == 3) {
                OVL2_DDT->controlRow -= 2;
            }
        }
    } else {
        OVL2_DDT->controlRow = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (OVL2_DDT->controlRow < 4) {
            playGameSample(0x3D);
        }
        if (OVL2_DDT->controlRow == 0 && n < 4) {
            openControlBindingEditor();
        }
        if (OVL2_DDT->controlRow == 1) {
            panelMenuState[0x14] = 1 - panelMenuState[0x14];
        }
        if (OVL2_DDT->controlRow == 2) {
            if ((panelMenuState + n)[0x15] < 2) {
                (panelMenuState + n)[0x15]++;
            } else {
                (panelMenuState + n)[0x15] = 0;
            }
        }
        if (OVL2_DDT->controlRow == 3) {
            if (panelMenuState[0x1B] < 2) {
                panelMenuState[0x1B]++;
            } else {
                panelMenuState[0x1B] = 0;
            }
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        if (OVL2_DDT->controlRow < 4) {
            playGameSample(0x3D);
        }
        if (OVL2_DDT->controlRow == 0 && n < 4) {
            openControlBindingEditor();
        }
        if (OVL2_DDT->controlRow == 1) {
            panelMenuState[0x14] = 1 - panelMenuState[0x14];
        }
        if (OVL2_DDT->controlRow == 2) {
            if ((panelMenuState + n)[0x15] != 0) {
                (panelMenuState + n)[0x15]--;
            } else {
                (panelMenuState + n)[0x15] = 2;
            }
        }
        if (OVL2_DDT->controlRow == 3) {
            if (panelMenuState[0x1B] != 0) {
                panelMenuState[0x1B]--;
            } else {
                panelMenuState[0x1B] = 2;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DDT->controlRow == 4) {
        applyControlMenu();
        playGameSample(0x3C);
        if (n == 0 || n == 2) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
        }
        if (n == 1 || n == 3) {
            setActiveDrawSlotMask(2, 8);
            panelMenuState[0] = 2;
        }
        panelMenuState[1] = 0;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        OVL2_CX->pressed = 0;
    }
    MENU_SELECTION_BYTES[1] = OVL2_DDT->controlRow;
    if (panelMenuState[0x14] == 0) {
        if (OVL2_DDT->controlRow == 1) {
            MENU_SELECTION_BYTES[2] = 2;
        } else {
            MENU_SELECTION_BYTES[2] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[2] = 1;
    }
    if (panelMenuState[0x14] == 1) {
        if (OVL2_DDT->controlRow == 1) {
            MENU_SELECTION_BYTES[3] = 2;
        } else {
            MENU_SELECTION_BYTES[3] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[3] = 1;
    }
    if ((panelMenuState + n)[0x15] == 0) {
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[4] = 2;
        } else {
            MENU_SELECTION_BYTES[4] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[4] = 1;
    }
    if ((panelMenuState + n)[0x15] == 1) {
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[5] = 2;
        } else {
            MENU_SELECTION_BYTES[5] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[5] = 1;
    }
    if ((panelMenuState + n)[0x15] == 2) {
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[6] = 2;
        } else {
            MENU_SELECTION_BYTES[6] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[6] = 1;
    }
    if (panelMenuState[0x1B] == 0) {
        if (OVL2_DDT->controlRow == 3) {
            MENU_SELECTION_BYTES[7] = 2;
        } else {
            MENU_SELECTION_BYTES[7] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[7] = 1;
    }
    if (panelMenuState[0x1B] == 1) {
        if (OVL2_DDT->controlRow == 3) {
            MENU_SELECTION_BYTES[0x22] = 2;
        } else {
            MENU_SELECTION_BYTES[0x22] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[0x22] = 1;
    }
    if (panelMenuState[0x1B] == 2) {
        if (OVL2_DDT->controlRow == 3) {
            MENU_SELECTION_BYTES[9] = 2;
        } else {
            MENU_SELECTION_BYTES[9] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (OVL2_DDT->controlRow == 4) {
        MENU_SELECTION_BYTES[0xA] = 2;
    } else {
        MENU_SELECTION_BYTES[0xA] = 0;
    }
    if (n == 0 || n == 1 || n == 3) {
        MENU_SELECTION_BYTES[0xC] = 0;
        MENU_SELECTION_BYTES[0xD] = 0;
        MENU_SELECTION_BYTES[0xE] = 0;
    }
    if (n == 2) {
        MENU_SELECTION_BYTES[0xC] = 0;
        MENU_SELECTION_BYTES[0xD] = 1;
        MENU_SELECTION_BYTES[0xE] = 1;
        MENU_SELECTION_BYTES[4] = 1;
        MENU_SELECTION_BYTES[5] = 1;
        MENU_SELECTION_BYTES[6] = 1;
        MENU_SELECTION_BYTES[7] = 1;
        MENU_SELECTION_BYTES[0x22] = 1;
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (n == 4 || n == 5) {
        MENU_SELECTION_BYTES[0xC] = 1;
        MENU_SELECTION_BYTES[0xD] = 1;
        MENU_SELECTION_BYTES[0xE] = 1;
        MENU_SELECTION_BYTES[2] = 1;
        MENU_SELECTION_BYTES[3] = 1;
        MENU_SELECTION_BYTES[4] = 1;
        MENU_SELECTION_BYTES[5] = 1;
        MENU_SELECTION_BYTES[6] = 1;
        MENU_SELECTION_BYTES[7] = 1;
        MENU_SELECTION_BYTES[0x22] = 1;
        MENU_SELECTION_BYTES[9] = 1;
    }
    if (n < 4) {
        if (OVL2_DDT->controlRow == 0) {
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DDT->controlRow == 1) {
            MENU_SELECTION_BYTES[0x14] = panelMenuState[0x14] + 1;
        }
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[0x14] = (panelMenuState + n)[0x15] + 3;
        }
        if (OVL2_DDT->controlRow == 3) {
            MENU_SELECTION_BYTES[0x14] = panelMenuState[0x1B] + 0x65;
        }
        if (OVL2_DDT->controlRow == 4) {
            if (n == 1) {
                MENU_SELECTION_BYTES[0x14] = 9;
            } else {
                MENU_SELECTION_BYTES[0x14] = 8;
            }
        }
    } else {
        if (n == 4) {
            MENU_SELECTION_BYTES[0x14] = 0x56;
        } else if (n == 5) {
            MENU_SELECTION_BYTES[0x14] = 0x57;
        }
    }
}

void switchControlBindingView(void)
{
    switch (((Ovl2Dd *)panelMenuState)->controlPage) {
    case 0:
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 5);
            setActiveDrawSlotMask(2, 0x30);
        }
        if (panelMenuState[0x1C] == 1) {
            resetDrawSlotOffset(2, 9);
            setActiveDrawSlotMask(2, 0x210);
        }
        break;
    case 1:
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 6);
            setActiveDrawSlotMask(2, 0x50);
        }
        if (panelMenuState[0x1C] == 1) {
            resetDrawSlotOffset(2, 0xA);
            setActiveDrawSlotMask(2, 0x410);
        }
        break;
    case 2:
        panelMenuState[0x1C] = 0;
        break;
    case 3:
        if (panelMenuState[0x1C] == 0) {
            resetDrawSlotOffset(2, 8);
            setActiveDrawSlotMask(2, 0x110);
        }
        if (panelMenuState[0x1C] == 1) {
            resetDrawSlotOffset(2, 0xB);
            setActiveDrawSlotMask(2, 0x810);
        }
        break;
    }
    panelMenuState[0x1C] = 1 - panelMenuState[0x1C];
}

void handleButtonTapHoldChoice(void)
{
    int i;
    int j;

    switch (panelMenuState[0x21]) {
    case 0xE:
    case 0xF:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
            panelMenuState[0xB5] = 1;
            playGameSample(0x3C);
        }
        if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
            playGameSample(0x3C);
            panelMenuState[0xB5] = 0;
        }
        break;
    case 0x13:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
            panelMenuState[0xB4] = 1;
            playGameSample(0x3C);
        }
        if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
            playGameSample(0x3C);
            panelMenuState[0xB4] = 0;
        }
        break;
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) || ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0)) {
        panelMenuState[0x23] = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
    for (i = 0xA; i < 0x1F; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    MENU_SELECTION_BYTES[0x21] = 0;
    MENU_SELECTION_BYTES[0x23] = 0;
    for (i = 0; i < 0xF; i++) {
        j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] + 0xA;
        if (j == 0x15) {
            j = 0x21;
        }
        if (j == 0xB) {
            j = 0x23;
        }
        MENU_SELECTION_BYTES[j] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] < 8) {
            j = OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] + 0xA;
            if (j == 0xA) {
                MENU_SELECTION_BYTES[0xA] = 1;
                MENU_SELECTION_BYTES[0x23] = 1;
            } else {
                MENU_SELECTION_BYTES[j] = 1;
                MENU_SELECTION_BYTES[j + 1] = 1;
            }
        }
    }
}

void handleControlButtonAssignment(void)
{
    unsigned char *p;
    unsigned char *q;
    int i;
    int j;

    p = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage];
    q = OVL2_DDT->axisBindings[OVL2_DDT->controlPage];
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        panelMenuState[0x23] = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        OVL2_CX->pressed = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        playGameSample(0x3D);
        if (panelMenuState[0x21] < 0x14) {
            panelMenuState[0x21]++;
        } else {
            panelMenuState[0x21] = 0;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (panelMenuState[0x21] != 0) {
            panelMenuState[0x21]--;
        } else {
            panelMenuState[0x21] = 0x14;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
        playGameSample(0x3C);
        for (i = 0; i < 0xF; i++) {
            if (p[i] == panelMenuState[0x21]) {
                p[i] = 0x14;
            }
        }
        for (i = 0; i < 4; i++) {
            if (q[i] == (panelMenuState[0x21] & 0xFE) && q[i] < 8) {
                q[i] = 0xC;
            }
        }
        p[OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][panelMenuState[0x1F] - 1]] = panelMenuState[0x21];
        if (panelMenuState[0x21] == 0xE || panelMenuState[0x21] == 0x13 || panelMenuState[0x21] == 0xF) {
            panelMenuState[0x23] = 2;
        } else {
            panelMenuState[0x23] = 0;
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
        }
    }
    if (panelMenuState[0x23] != 0) {
        MENU_SELECTION_BYTES[9] = panelMenuState[0x21] + 1;
    } else {
        MENU_SELECTION_BYTES[9] = 0;
    }
    MENU_SELECTION_BYTES[7] = panelMenuState[0x21] + 0x30;
    for (i = 0xA; i < 0x1F; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    MENU_SELECTION_BYTES[0x21] = 0;
    MENU_SELECTION_BYTES[0x23] = 0;
    for (i = 0; i < 0xF; i++) {
        j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] + 0xA;
        if (j == 0x15) {
            j = 0x21;
        }
        if (j == 0xB) {
            j = 0x23;
        }
        MENU_SELECTION_BYTES[j] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] < 8) {
            j = OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] + 0xA;
            if (j == 0xA) {
                MENU_SELECTION_BYTES[0xA] = 1;
                MENU_SELECTION_BYTES[0x23] = 1;
            } else {
                MENU_SELECTION_BYTES[j] = 1;
                MENU_SELECTION_BYTES[j + 1] = 1;
            }
        }
    }
}

void handleControlButtonRowInput(void)
{
    switch (((Ovl2Dd *)panelMenuState)->controlPage) {
    case 0:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
        }
        break;
    case 1:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            setMenuRamp(1, 1, 0, 0xA);
            playGameSample(0x3C);
        }
        break;
    case 2:
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
        }
        break;
    case 3:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (panelMenuState[0x1F] == 2) {
                setMenuRamp(4, 3, -1, -1);
                setMenuRamp(6, 1, 0, 0xA);
            }
            if (panelMenuState[0x1F] == 4) {
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(4, 1, 0, 0xA);
            }
            if (panelMenuState[0x1F] == 0xB) {
                setMenuRamp(5, 3, -1, -1);
                setMenuRamp(7, 1, 0, 0xA);
            }
            if (panelMenuState[0x1F] == 0xD) {
                setMenuRamp(7, 3, -1, -1);
                setMenuRamp(5, 1, 0, 0xA);
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (panelMenuState[0x1F] == 5) {
                setMenuRamp(4, 3, -1, -1);
                setMenuRamp(6, 1, 0, 0xA);
            }
            if (panelMenuState[0x1F] == 3) {
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(4, 1, 0, 0xA);
            }
            if (panelMenuState[0x1F] == 0xC) {
                setMenuRamp(7, 3, -1, -1);
                setMenuRamp(5, 1, 0, 0xA);
            }
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (panelMenuState[0x1F] < 6 || panelMenuState[0x1F] > 9) {
                setMenuRamp(1, 1, 0, 0x14);
            }
            if (panelMenuState[0x1F] >= 6 && panelMenuState[0x1F] <= 9) {
                setMenuRamp(2, 1, 0, 0x14);
            }
        }
        break;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (panelMenuState[0x1F] < panelLineCounts[((Ovl2Dd *)panelMenuState)->controlPage]) {
            panelMenuState[0x1F]++;
        } else {
            panelMenuState[0x1F] = 0;
            OVL2_DDT->controlRow = 0;
        }
        playGameSample(0x3D);
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (panelMenuState[0x1F] >= 2) {
            panelMenuState[0x1F]--;
        } else {
            panelMenuState[0x1F] = 0;
            OVL2_DDT->controlRow = 2;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        playGameSample(0x3C);
        panelMenuState[0x23] = 1;
        panelMenuState[0x21] = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][panelMenuState[0x1F] - 1]];
    }
    MENU_SELECTION_BYTES[8] = panelMenuState[0x1F];
}

int handleControlAxisReversal(void)
{
    unsigned char *p;
    int i;
    int j;

    p = &OVL2_DDT->axisReversed[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1];
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        panelMenuState[0x22] = 1;
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        playGameSample(0x3C);
        OVL2_CX->pressed = 0;
        return 0;
    }
    if ((OVL2_CX->pressedOrRepeat & 3) && ((panelMenuState[0x1E] - 1) & 1) == 0) {
        playGameSample(0x3D);
        *p = 1 - *p;
        OVL2_CX->pressedOrRepeat = 0;
    }
    if ((OVL2_CX->pressedOrRepeat & 0xC) && (panelMenuState[0x1E] - 1) % 2 == 1) {
        playGameSample(0x3D);
        *p = 1 - *p;
        OVL2_CX->pressedOrRepeat = 0;
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) & ((OVL2_CX->held & 0x40) == 0)) {
        panelMenuState[0x22] = 0;
        if (panelMenuState[0x1E] >= 1 && panelMenuState[0x1E] <= 2) {
            setMenuRamp(1, 3, -1, -1);
        }
        if (panelMenuState[0x1E] >= 3 && panelMenuState[0x1E] <= 4) {
            setMenuRamp(2, 3, -1, -1);
        }
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        playGameSample(0x3C);
        return 0;
    }
    MENU_SELECTION_BYTES[7] = panelMenuState[0x20] * 5 + 0x12;
    if (OVL2_DDT->controlPage == 1) {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = 0xF;
            MENU_SELECTION_BYTES[0x3F] = panelMenuState[0x20] + 0x10;
        } else {
            MENU_SELECTION_BYTES[0x3F] = 0xF;
            MENU_SELECTION_BYTES[0x3E] = panelMenuState[0x20] + 0x10;
        }
    } else if (OVL2_DDT->controlPage != 2) {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = (panelMenuState[0x1E] - 1) % 2 * 7 + 1;
            MENU_SELECTION_BYTES[0x3F] = panelMenuState[0x20] + ((panelMenuState[0x1E] - 1) % 2 * 7 + 2);
        } else {
            MENU_SELECTION_BYTES[0x3F] = (panelMenuState[0x1E] - 1) % 2 * 7 + 1;
            MENU_SELECTION_BYTES[0x3E] = panelMenuState[0x20] + ((panelMenuState[0x1E] - 1) % 2 * 7 + 2);
        }
    } else {
        if (*p == 0) {
            MENU_SELECTION_BYTES[0x3E] = 0xF;
            MENU_SELECTION_BYTES[0x3F] = panelMenuState[0x20] + 0x10;
        } else {
            MENU_SELECTION_BYTES[0x3F] = 0xF;
            MENU_SELECTION_BYTES[0x3E] = panelMenuState[0x20] + 0x10;
        }
    }
    for (i = 0xA; i < 0x12; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    if (OVL2_DDT->controlPage == 1) {
        j = (panelMenuState[0x8B] >> 1) + 0xA;
        if (j == 0xB) {
            j = 0x11;
        }
        MENU_SELECTION_BYTES[j] = 1;
    } else {
        for (i = 0; i < 4; i++) {
            j = (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    for (i = 0; i < panelLineCounts[OVL2_DDT->controlPage]; i++) {
        j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]];
        if (j < 8) {
            j = ((unsigned int)j >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x23;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    return 1;
}

void handleControlAxisAssignment(void)
{
    unsigned char *q;
    unsigned char *p;
    int i;
    int j;

    q = OVL2_DDT->axisBindings[OVL2_DDT->controlPage];
    p = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage];
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        panelMenuState[0x22] = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        playGameSample(0x3D);
        if (panelMenuState[0x20] < 6) {
            panelMenuState[0x20]++;
        } else {
            panelMenuState[0x20] = 0;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        playGameSample(0x3D);
        if (panelMenuState[0x20] != 0) {
            panelMenuState[0x20]--;
        } else {
            panelMenuState[0x20] = 6;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x6F) == 0) {
        playGameSample(0x3C);
        for (i = 0; i < 0xF; i++) {
            if (q[i] == panelMenuState[0x20] * 2) {
                q[i] = 0xC;
            }
        }
        for (i = 0; i < panelLineCounts[OVL2_DDT->controlPage]; i++) {
            if (panelMenuState[0x20] * 2 < 8) {
                if (p[OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] == panelMenuState[0x20] * 2) {
                    p[OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] = 0x14;
                }
                if (p[OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] == panelMenuState[0x20] * 2 + 1) {
                    p[OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]] = 0x14;
                }
            }
        }
        q[panelMenuState[0x1E] - 1] = panelMenuState[0x20] * 2;
        if (panelMenuState[0x20] == 0 || panelMenuState[0x20] == 3 || panelMenuState[0x20] == 4) {
            panelMenuState[0x22] = 2;
        } else {
            panelMenuState[0x22] = 0;
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
        }
    }
    if (panelMenuState[0x22] != 0) {
        MENU_SELECTION_BYTES[9] = panelMenuState[0x20] + 1;
    } else {
        MENU_SELECTION_BYTES[9] = 0;
    }
    if (panelMenuState[0x20] != 6) {
        MENU_SELECTION_BYTES[7] = panelMenuState[0x20] * 5 + 0x11;
    } else {
        MENU_SELECTION_BYTES[7] = 0x44;
    }
    for (i = 0xA; i < 0x12; i++) {
        MENU_SELECTION_BYTES[i] = 0;
    }
    if (OVL2_DDT->controlPage == 1) {
        j = (panelMenuState[0x8B] >> 1) + 0xA;
        if (j == 0xB) {
            j = 0x11;
        }
        MENU_SELECTION_BYTES[j] = 1;
    } else {
        for (i = 0; i < 4; i++) {
            j = (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][i] >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
    for (i = 0; i < panelLineCounts[OVL2_DDT->controlPage]; i++) {
        j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][i]];
        if (j < 8) {
            j = ((unsigned int)j >> 1) + 0xA;
            if (j == 0xB) {
                j = 0x11;
            }
            MENU_SELECTION_BYTES[j] = 1;
        }
    }
}

void handleControlAxisRowInput(void)
{
    switch (OVL2_DDT->controlPage) {
    case 0:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (panelMenuState[0x1E] < 4) {
                panelMenuState[0x1E]++;
            } else {
                panelMenuState[0x1E] = 0;
                OVL2_DDT->controlRow = 0;
            }
        }
        if (panelMenuState[0x1E] == 0) {
            setDrawSlotOffset(2, 9, 0, 0);
        }
        if (panelMenuState[0x1E] == 1) {
            setDrawSlotOffset(2, 9, 0x28, 0);
        }
        if (panelMenuState[0x1E] == 3) {
            setDrawSlotOffset(2, 9, -0x28, 0);
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (panelMenuState[0x1E] >= 2) {
                panelMenuState[0x1E]--;
            } else {
                panelMenuState[0x1E] = 0;
                OVL2_DDT->controlRow = 2;
            }
        }
        if (panelMenuState[0x1E] == 0) {
            setDrawSlotOffset(2, 9, 0, 0);
        }
        if (panelMenuState[0x1E] == 2) {
            setDrawSlotOffset(2, 9, 0x28, 0);
        }
        if (panelMenuState[0x1E] == 4) {
            setDrawSlotOffset(2, 9, -0x28, 0);
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (panelMenuState[0x1E] >= 1 && panelMenuState[0x1E] <= 2) {
                setMenuRamp(1, 1, 0, 0xA);
            }
            if (panelMenuState[0x1E] >= 3 && panelMenuState[0x1E] <= 4) {
                setMenuRamp(2, 1, 0, 0xA);
            }
            panelMenuState[0x22] = 1;
            panelMenuState[0x20] = OVL2_DDT->axisBindings[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1] >> 1;
        }
        break;
    case 1:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            panelMenuState[0x1E] = 0;
            OVL2_DDT->controlRow = 0;
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            panelMenuState[0x1E] = 0;
            OVL2_DDT->controlRow = 2;
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            setMenuRamp(1, 1, 0, 0xA);
            panelMenuState[0x22] = 1;
            panelMenuState[0x20] = OVL2_DDT->axisBindings[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1] >> 1;
        }
        break;
    case 2:
        break;
    case 3:
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            if (panelMenuState[0x1E] < 4) {
                panelMenuState[0x1E]++;
            } else {
                panelMenuState[0x1E] = 0;
                OVL2_DDT->controlRow = 0;
            }
        }
        if (panelMenuState[0x1E] == 0) {
            setDrawSlotOffset(2, 0xB, 0, 0);
        }
        if (panelMenuState[0x1E] == 1) {
            setDrawSlotOffset(2, 0xB, 0x28, 0);
        }
        if (panelMenuState[0x1E] == 3) {
            setDrawSlotOffset(2, 0xB, -0x28, 0);
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (panelMenuState[0x1E] >= 2) {
                panelMenuState[0x1E]--;
            } else {
                panelMenuState[0x1E] = 0;
                OVL2_DDT->controlRow = 2;
            }
        }
        if (panelMenuState[0x1E] == 0) {
            setDrawSlotOffset(2, 0xB, 0, 0);
        }
        if (panelMenuState[0x1E] == 2) {
            setDrawSlotOffset(2, 0xB, 0x28, 0);
        }
        if (panelMenuState[0x1E] == 4) {
            setDrawSlotOffset(2, 0xB, -0x28, 0);
        }
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
            playGameSample(0x3C);
            if (panelMenuState[0x1E] >= 1 && panelMenuState[0x1E] <= 2) {
                setMenuRamp(1, 1, 0, 0xA);
            }
            if (panelMenuState[0x1E] >= 3 && panelMenuState[0x1E] <= 4) {
                setMenuRamp(2, 1, 0, 0xA);
            }
            panelMenuState[0x22] = 1;
            panelMenuState[0x20] = OVL2_DDT->axisBindings[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1] >> 1;
        }
        break;
    }
    if (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1] != 0xC) {
        MENU_SELECTION_BYTES[7] = (OVL2_DDT->axisBindings[OVL2_DDT->controlPage][panelMenuState[0x1E] - 1] >> 1) * 5 + 0x11;
    } else {
        MENU_SELECTION_BYTES[7] = 0x44;
    }
    if (OVL2_DDT->controlPage == 1 && panelMenuState[0x1E] == 4) {
        MENU_SELECTION_BYTES[8] = 1;
    } else {
        MENU_SELECTION_BYTES[8] = panelMenuState[0x1E];
    }
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int stepControlBindingEditor(void)
{
    Ovl2GLine3Src l3;
    Ovl2GLine4Src l4;
    Ovl2GLine3 *e3;
    Ovl2GLine4 *e4;
    int n;
    int i;
    int j;
    void *prim;
    u_long *ot;

    n = OVL2_DDT->controlPage;
    if ((OVL2_CX->pressed & 0x40) && (OVL2_CX->held & 0x2F) == 0 && (OVL2_DDT->controlRow != 2 || panelMenuState[0x1D] == 1)) {
        if (OVL2_DDT->axisEditStep == 0 && OVL2_DDT->buttonEditStep == 0) {
            playGameSample(0x3C);
            OVL2_CX->pressed = 0;
            OVL2_DDT->controlRow = 2;
            panelMenuState[0x1E] = 0;
            panelMenuState[0x1F] = 0;
            panelMenuState[0x1D] = 0;
            switch (OVL2_DDT->controlPage) {
            case 0:
                setDrawSlotOffset(2, 9, 0, 0);
                break;
            case 3:
                setDrawSlotOffset(2, 0xB, 0, 0);
                break;
            }
            MENU_SELECTION_BYTES[8] = 0;
        }
    }
    if (OVL2_DDT->controlRow < 3) {
        if (OVL2_CX->pressedOrRepeat & 2) {
            playGameSample(0x3D);
            OVL2_DDT->controlRow++;
            if (OVL2_DDT->controlRow == 3) {
                if (panelMenuState[0x1C] == 0) {
                    if (OVL2_DDT->controlPage == 1) {
                        panelMenuState[0x1E] = 4;
                    } else {
                        panelMenuState[0x1E] = 1;
                    }
                } else {
                    panelMenuState[0x1F] = 1;
                }
            }
        }
        if (OVL2_CX->pressedOrRepeat & 1) {
            playGameSample(0x3D);
            if (OVL2_DDT->controlRow > 0) {
                OVL2_DDT->controlRow--;
            } else {
                OVL2_DDT->controlRow = 3;
                if (panelMenuState[0x1C] == 0) {
                    panelMenuState[0x1E] = 4;
                } else if (panelMenuState[0x1C] == 1) {
                    panelMenuState[0x1F] = panelLineCounts[OVL2_DDT->controlPage];
                    if (OVL2_DDT->controlPage == 3) {
                        setMenuRamp(5, 3, -1, -1);
                        setMenuRamp(7, 1, 0, 0xA);
                    }
                }
            }
        }
        if (OVL2_DDT->controlRow == 2 && panelMenuState[0x1D] == 1 && ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) && (OVL2_CX->held & 0x40) == 0) {
            playGameSample(0x3C);
            if (OVL2_DDT->controlPage == 0) {
                resetControlMenuPage0();
            }
            if (OVL2_DDT->controlPage == 1) {
                resetControlMenuPage1();
            }
            if (OVL2_DDT->controlPage == 2) {
                resetControlMenuPage2();
            }
            if (OVL2_DDT->controlPage == 3) {
                resetControlMenuPage3();
            }
        } else if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0 && OVL2_DDT->controlRow == 2) {
            playGameSample(0x3C);
            applyControlMenu();
            if (n == 0 || n == 2) {
                initDrawSlotMotion(0, 1);
                panelMenuState[0] = 0;
            }
            if (n == 1 || n == 3) {
                setActiveDrawSlotMask(2, 8);
                panelMenuState[0] = 2;
            }
            panelMenuState[1] = 0;
            OVL2_DDT->bindingEditorActive = 0;
        }
    } else if (panelMenuState[0x1C] == 0) {
        if (panelMenuState[0x22] == 0) {
            handleControlAxisRowInput();
        } else if (panelMenuState[0x22] == 1) {
            handleControlAxisAssignment();
        } else if (panelMenuState[0x22] == 2) {
            handleControlAxisReversal();
        }
    } else {
        if (panelMenuState[0x23] == 0) {
            handleControlButtonRowInput();
        } else if (panelMenuState[0x23] == 1) {
            handleControlButtonAssignment();
        } else if (panelMenuState[0x23] == 2) {
            handleButtonTapHoldChoice();
        }
        switch (panelMenuState[0x23]) {
        case 0:
            j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][panelMenuState[0x1F] - 1]] + 0x30;
            break;
        case 1:
            j = panelMenuState[0x21] + 0x30;
            break;
        case 2:
            j = OVL2_DDT->buttonBindings[OVL2_DDT->controlPage][OVL2_DDT->buttonRowOrder[OVL2_DDT->controlPage][panelMenuState[0x1F] - 1]] + 0x30;
            break;
        default:
            j = 0x30;
            break;
        }
        if (panelMenuState[0x23] == 2) {
            if (j == 0x3E) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x3F) {
                j = 0x58;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5D;
                }
            }
            if (j == 0x43) {
                j = 0x59;
                if (OVL2_CX->deviceKind & 0x10) {
                    j = 0x5E;
                }
            }
        } else {
            if (j == 0x3E && panelMenuState[0xB5] == 1) {
                j = 0x5B;
            }
            if (j == 0x3F && panelMenuState[0xB5] == 1) {
                j = 0x5C;
            }
            if (j == 0x43 && panelMenuState[0xB4] == 1) {
                j = 0x5A;
            }
        }
        MENU_SELECTION_BYTES[7] = j;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        OVL2_DDT->bindingEditorActive = 0;
        OVL2_CX->pressed = 0;
    }
    if (panelMenuState[0x1C] == 1) {
        l3.r = 0;
        l3.g = 0;
        l3.b = 0;
        l3.abe = 0;
        l3.f10 = 0;
        for (i = 0; i < panelLineCounts[OVL2_DDT->controlPage]; i++) {
            e3 = &OVL2_DDT->buttonLines[OVL2_DDT->controlPage][i];
            if (e3->gate == 0 || getMenuRampState(e3->gate) == 2) {
                prim = OVL2_DDT->packetCursor;
                l3.p0 = e3->p0;
                l3.p1 = e3->p1;
                ot = (u_long *)menuGraphics[2] + 1;
                l3.p2 = e3->p2;
                OVL2_DDT->packetCursor = emitMenuThreePointLinePair((Ovl2LineSrc3 *)&l3, prim, ot);
            }
        }
        if (OVL2_DDT->controlPage == 3) {
            l4.r = 0;
            l4.g = 0;
            l4.b = 0;
            l4.abe = 0;
            l4.f14 = 0;
            for (i = 0; i < 3; i++) {
                e4 = &panelExtraLines[i];
                if (e4->gate == 0 || getMenuRampState(e4->gate) == 2) {
                    prim = OVL2_DDT->packetCursor;
                    l4.p0 = e4->p0;
                    l4.p1 = e4->p1;
                    l4.p2 = e4->p2;
                    ot = (u_long *)menuGraphics[2] + 1;
                    l4.p3 = e4->p3;
                    OVL2_DDT->packetCursor = emitMenuFourPointLinePair((Ovl2LineSrc4 *)&l4, prim, ot);
                }
            }
        }
    }
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (OVL2_DDT->controlRow < 3 && !(OVL2_DDT->controlPage == 2 && OVL2_DDT->controlRow == 1)) {
            playGameSample(0x3D);
        }
        if (OVL2_DDT->controlRow == 0) {
            OVL2_DDT->bindingEditorActive = 0;
            resetDrawSlotOffset(2, 2);
            resetDrawSlotOffset(2, 3);
            setActiveDrawSlotMask(2, 0xC);
            MENU_SELECTION_BYTES[7] = 0;
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DDT->controlRow == 1) {
            switchControlBindingView();
        }
        if (OVL2_DDT->controlRow == 2) {
            panelMenuState[0x1D] = 1 - panelMenuState[0x1D];
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        if (OVL2_DDT->controlRow < 3 && !(OVL2_DDT->controlPage == 2 && OVL2_DDT->controlRow == 1)) {
            playGameSample(0x3D);
        }
        if (OVL2_DDT->controlRow == 0) {
            OVL2_DDT->bindingEditorActive = 0;
            resetDrawSlotOffset(2, 2);
            resetDrawSlotOffset(2, 3);
            setActiveDrawSlotMask(2, 0xC);
            MENU_SELECTION_BYTES[7] = 0;
            MENU_SELECTION_BYTES[0x14] = 0;
        }
        if (OVL2_DDT->controlRow == 1) {
            switchControlBindingView();
        }
        if (OVL2_DDT->controlRow == 2) {
            panelMenuState[0x1D] = 1 - panelMenuState[0x1D];
        }
    }
    if (OVL2_DDT->controlRow != 2) {
        panelMenuState[0x1D] = 0;
    }
    MENU_SELECTION_BYTES[1] = OVL2_DDT->controlRow;
    if (OVL2_DDT->controlPage == 2) {
        MENU_SELECTION_BYTES[0x3B] = 1;
    } else {
        MENU_SELECTION_BYTES[0x3B] = 0;
    }
    if (OVL2_DDT->controlRow == 0) {
        MENU_SELECTION_BYTES[2] = 0;
    } else {
        MENU_SELECTION_BYTES[2] = 1;
    }
    if (panelMenuState[0x1C] == 0) {
        if (OVL2_DDT->controlRow == 1) {
            MENU_SELECTION_BYTES[3] = 2;
        } else {
            MENU_SELECTION_BYTES[3] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[3] = 1;
    }
    if (panelMenuState[0x1C] == 1) {
        if (OVL2_DDT->controlRow == 1) {
            MENU_SELECTION_BYTES[4] = 2;
        } else {
            MENU_SELECTION_BYTES[4] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[4] = 1;
    }
    if (panelMenuState[0x1D] == 0) {
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[5] = 2;
        } else {
            MENU_SELECTION_BYTES[5] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[5] = 1;
    }
    if (panelMenuState[0x1D] == 1) {
        if (OVL2_DDT->controlRow == 2) {
            MENU_SELECTION_BYTES[6] = 2;
        } else {
            MENU_SELECTION_BYTES[6] = 0;
        }
    } else {
        MENU_SELECTION_BYTES[6] = 1;
    }
    MENU_SELECTION_BYTES[0x15] = 0;
    if (OVL2_DDT->controlRow == 0) {
        MENU_SELECTION_BYTES[0x15] = 0xB;
    }
    if (OVL2_DDT->controlRow == 1) {
        if (panelMenuState[0x1C] == 0) {
            MENU_SELECTION_BYTES[0x15] = 0xC;
        } else {
            MENU_SELECTION_BYTES[0x15] = 0xD;
        }
    }
    if (OVL2_DDT->controlRow == 2) {
        if (panelMenuState[0x1D] == 0) {
            if (OVL2_CX->deviceKind & 0x10) {
                MENU_SELECTION_BYTES[0x15] = 0xA;
            } else {
                MENU_SELECTION_BYTES[0x15] = 9;
            }
        } else {
            MENU_SELECTION_BYTES[0x15] = 0x10;
        }
    }
    if (OVL2_DDT->controlRow < 3) {
        MENU_SELECTION_BYTES[7] = 0;
    }
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int stepControlMenu(void)
{
    if (((GameDisplayState *)gameDisplayState)->input.status & 0xB) {
        OVL2_DDT->deviceCheckPending = 1;
        OVL2_DDT->bindingEditorActive = 0;
        resetDrawSlotOffset(2, 2);
        resetDrawSlotOffset(2, 3);
        setActiveDrawSlotMask(2, 0xC);
    }
    if (OVL2_DDT->bindingEditorActive == 0) {
        setControlPageTextStyle();
    }
    if (OVL2_DDT->bindingEditorActive == 1) {
        if (panelMenuState[0x1C] == 0) {
            drawControlAxisLabels();
        }
        if (panelMenuState[0x1C] == 1) {
            drawControlButtonLabels();
        }
    }
    if (OVL2_DDT->bindingEditorActive == 0) {
        handleControlOptionsInput();
    } else if (OVL2_DDT->bindingEditorActive == 1) {
        stepControlBindingEditor();
    }
    if (OVL2_DDT->deviceCheckPending != 0) {
        if (*(short *)(gameDisplayState + 0x156) == 0) {
            if (OVL2_CX->deviceKind & 4) {
                OVL2_DDT->controlPage = 0;
            }
            if (OVL2_CX->deviceKind & 2) {
                OVL2_DDT->controlPage = 0;
            }
            if (OVL2_CX->deviceKind & 0x10) {
                OVL2_DDT->controlPage = 1;
            }
            if (OVL2_CX->deviceKind & 1) {
                OVL2_DDT->controlPage = 2;
            }
            if (OVL2_CX->deviceKind & 8) {
                OVL2_DDT->controlPage = 3;
            }
            if (OVL2_CX->deviceKind & 0x20) {
                OVL2_DDT->controlPage = 5;
            }
            if (OVL2_DDT->controlPage < 4) {
                OVL2_DDT->pageReloadPending = 1;
                MENU_SELECTION_BYTES[0xB] = 4;
                OVL2_DDT->deviceCheckPending = 0;
            }
            OVL2_DDT->lastDeviceKind = OVL2_CX->deviceKind;
            if (OVL2_CX->deviceKind == 0) {
                OVL2_DDT->controlPage = 4;
            }
            return 0;
        } else if (((GameDisplayState *)gameDisplayState)->input.status & 8) {
            MENU_SELECTION_BYTES[0xB] = 5;
        }
    } else {
        if (*(short *)(gameDisplayState + 0x156) != 0 || OVL2_CX->deviceKind != OVL2_DDT->lastDeviceKind) {
            OVL2_DDT->deviceCheckPending = 1;
        }
    }
    OVL2_DDT->lastDeviceKind = OVL2_CX->deviceKind;
    if (OVL2_CX->deviceKind == 0) {
        OVL2_DDT->controlPage = 4;
    }
    if (OVL2_DDT->pageReloadPending != 0) {
        OVL2_DDT->bindingEditorActive = 0;
        resetDrawSlotOffset(2, 2);
        resetDrawSlotOffset(2, 3);
        setActiveDrawSlotMask(2, 0xC);
        if (OVL2_DDT->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x6F])[OVL2_DDT->controlPage]);
        }
        MENU_SELECTION_BYTES[0xB] = 4;
        OVL2_DDT->pageReloadPending = 0;
        panelMenuState[0x1F] = 0;
        panelMenuState[0x1E] = 0;
        panelMenuState[0x22] = 0;
        panelMenuState[0x23] = 0;
        panelMenuState[0x20] = 0;
        panelMenuState[0x21] = 0;
        OVL2_DDT->controlRow = 0;
        loadControlMenu();
        MENU_SELECTION_BYTES[0x3E] = 0;
        MENU_SELECTION_BYTES[0x3F] = 0;
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
    } else {
        MENU_SELECTION_BYTES[0xB] = OVL2_DDT->controlPage;
    }
}

#define OVL2_DD ((Ovl2Dd *)panelMenuState)

void initControlCalibration(unsigned char *context)
{
    int t;
    int i;

    for (i = 0; i < 4; i++) {
        OVL2_DD->axisHigh[i] = 0x88;
        OVL2_DD->axisLow[i] = 0x80;
        (panelMenuState + i)[0xF4] = 0x10;
        (panelMenuState + i)[0xF8] = 0xF0;
    }
    panelMenuState[0x11A] = 0xF0;
    panelMenuState[0x11B] = 0x6E;
    panelMenuState[0x11C] = 0;
    panelMenuState[0x11E] = 0xF0;
    panelMenuState[0x11F] = 0x6E;
    panelMenuState[0x120] = 0;
    panelMenuState[0x11D] = panelMenuState[0x121] = 0;
    t = panelMenuState[1];
    OVL2_DD->calibrationStep = 0;
    panelMenuState[1] = t + 1;
}

extern POLY_G3 *emitMenuGouraudTriangle(Ovl2PolySrcG3 *, POLY_G3 *, u_long *);
/* Both calibration banks store lo, middle and high samples per axis. */
typedef struct { u8 lo, mid, hi, pad; } Ovl2CalRec;

static inline int calibrationOffset(int sample)
{
    return (sample - 0x80) * 70 / 128;
}

void updateAxisCalibration(void)
{
    /* Retail leaves line.abe at sp+0x1B untouched. emitMenuLinePair reads
       the existing byte for both packets. See docs/runtime.md. */
    Ovl2PrimSrc2 line;
    int high;
    int low;
    Ovl2CalRec *saved;
    Ovl2PolySrcG4 *g;
    int axis;

    g = &OVL2_DD->gradient;
    axis = OVL2_CX->rawAxes[1];
    /* Mode 1 starts at step 0 and advances only to 1 and 2. */
    switch (OVL2_DD->calibrationStep) {
    case 0:
        if (axis >= 0x80) {
            high = calibrationOffset(axis);
            low = 0;
        } else {
            high = 0;
            low = calibrationOffset(axis);
        }
        if ((OVL2_CX->pressed & 0x40) && axis > 0x90) {
            playGameSample(0x3C);
            OVL2_DD->axisHigh[1] = axis;
            OVL2_DD->calibrationStep = 1;
        }
        break;
    case 1:
        if (axis >= 0x80) {
            high = calibrationOffset(OVL2_DD->axisHigh[1]);
            low = 0;
        } else {
            high = calibrationOffset(OVL2_DD->axisHigh[1]);
            low = calibrationOffset(axis);
        }
        if ((OVL2_CX->pressed & 0x40) && axis < 0x70) {
            playGameSample(0x3C);
            OVL2_DD->axisLow[1] = axis;
            OVL2_DD->calibrationStep = 2;
        }
        break;
    case 2:
        high = calibrationOffset(OVL2_DD->axisHigh[1]);
        low = calibrationOffset(OVL2_DD->axisLow[1]);
        if (OVL2_CX->pressed & 0x40) {
            playGameSample(0x3C);
            saved = (Ovl2CalRec *)(gameDisplayState + 0x30C);
            saved[1].lo = OVL2_DD->axisLow[1];
            saved[1].mid = gameDisplayState[0x64];
            saved[1].hi = OVL2_DD->axisHigh[1];
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            resetDrawSlotOffset(2, 0);
            initDrawSlotMotion(0, 1);
        }
        break;
    }

    MENU_SELECTION_BYTES[0x14] = panelMenuState[0xFC] + 0x4A;

    line.r = 0x80;
    line.g = 0x80;
    line.b = 0x80;
    line.x0 = 0x82;
    line.y0 = 0x28;
    line.x1 = 0x96;
    line.y1 = 0x28;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0x82;
    line.y0 = 0x6E;
    line.x1 = 0x96;
    line.y1 = 0x6E;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0x82;
    line.y0 = 0xB4;
    line.x1 = 0x96;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0x82;
    line.y0 = 0x28;
    line.x1 = 0x82;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0x96;
    line.y0 = 0x28;
    line.x1 = 0x96;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    line.x0 = 0xAA;
    line.y0 = 0x28;
    line.x1 = 0xBE;
    line.y1 = 0x28;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0xAA;
    line.y0 = 0x6E;
    line.x1 = 0xBE;
    line.y1 = 0x6E;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0xAA;
    line.y0 = 0xB4;
    line.x1 = 0xBE;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0xAA;
    line.y0 = 0x28;
    line.x1 = 0xAA;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    line.x0 = 0xBE;
    line.y0 = 0x28;
    line.x1 = 0xBE;
    line.y1 = 0xB4;
    OVL2_DD->packetCursor = emitMenuLinePair(&line, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    g->x0 = 0x82;
    g->y0 = 0x6E;
    g->x1 = 0x96;
    g->y1 = 0x6E;
    g->x2 = 0x82;
    g->y2 = high + 0x6E;
    g->x3 = 0x96;
    g->y3 = high + 0x6E;
    g->r2 = 0x40;
    g->g2 = 0x37;
    g->b2 = 0;
    g->r3 = 0x40;
    g->g3 = 0x37;
    g->b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    g->x0 = 0x82;
    g->y0 = 0x6E;
    g->x1 = 0x96;
    g->y1 = 0x6E;
    g->x2 = 0x82;
    g->y2 = low + 0x6E;
    g->x3 = 0x96;
    g->y3 = low + 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    g->x0 = 0xAA;
    g->y0 = 0x6E;
    g->x1 = 0xBE;
    g->y1 = 0x6E;
    g->x2 = 0xAA;
    g->y2 = -low + 0x6E;
    g->y3 = -low + 0x6E;
    g->x3 = 0xBE;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    g->x0 = 0xAA;
    g->y0 = 0x6E;
    g->x1 = 0xBE;
    g->y1 = 0x6E;
    g->x2 = 0xAA;
    g->y2 = -high + 0x6E;
    g->y3 = -high + 0x6E;
    g->x3 = 0xBE;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    axis = calibrationOffset(OVL2_CX->rawAxes[1]);

    g->x0 = 0x82;
    g->y0 = axis + 0x6E;
    g->x1 = 0x78;
    g->y1 = axis + 0x64;
    g->x2 = 0x78;
    g->y2 = axis + 0x78;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle((Ovl2PolySrcG3 *)g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);

    g->x0 = 0xBE;
    g->y0 = 0x6E - axis;
    g->x1 = 0xC8;
    g->y1 = 0x64 - axis;
    g->x2 = 0xC8;
    g->y2 = 0x78 - axis;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle((Ovl2PolySrcG3 *)g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
}

#define G3_D9994 ((Ovl2PolySrcG3 *)g)

void updateFourAxisCalibration(void)
{
    struct { Ovl2LineSrc4 s; u8 f14; } l;
    u8 *d;
    Ovl2PolySrcG4 *g;
    int i;
    short v;
    Ovl2CalRec *r;

    d = panelMenuState;
    g = (Ovl2PolySrcG4 *)(d + 0x10A);
    g->r0 = 0x80;
    g->g0 = 0x80;
    g->b0 = 0x80;
    g->r1 = 0x80;
    g->g1 = 0x80;
    g->b1 = 0x80;
    g->r2 = 0x80;
    g->g2 = 0x80;
    g->b2 = 0x80;
    g->r3 = 0x80;
    g->g3 = 0x80;
    g->b3 = 0x80;
    {
        int sx, sy;
        int x;

        sx = (OVL2_CX->rawAxes[3] - 0x80) * 0x23 / 128;
        x = sx + 0x69;
        sy = (OVL2_CX->rawAxes[2] - 0x80) * 0x46 / 128;
        g->x0 = x;
        g->y0 = sy + 0x68;
        g->x1 = sx + 0x6c;
        g->y1 = sy + 0x6E;
        g->x2 = sx + 0x66;
        g->y2 = sy + 0x6E;
        g->x3 = x;
        g->y3 = sy + 0x74;
        OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    }
    {
        int sx, sy;
        int x;

        sx = (OVL2_CX->rawAxes[1] - 0x80) * 0x23 / 128;
        x = sx + 0xD7;
        sy = (OVL2_CX->rawAxes[0] - 0x80) * 0x46 / 128;
        g->x0 = x;
        g->y0 = sy + 0x68;
        g->x1 = sx + 0xda;
        g->y1 = sy + 0x6E;
        g->x2 = sx + 0xd4;
        g->y2 = sy + 0x6E;
        g->x3 = x;
        g->y3 = sy + 0x74;
        OVL2_DD->packetCursor = emitMenuGouraudQuad(g, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    }
    for (i = 0; i < 4; i++) {
        v = ((short *)gameDisplayState)[i + 0x31];
        if (v < OVL2_DD->axisLow[i])
            OVL2_DD->axisLow[i] = v;
        if (OVL2_DD->axisHigh[i] < v)
            OVL2_DD->axisHigh[i] = v;
    }
    G3_D9994->r0 = 0xF0;
    G3_D9994->g0 = 0x6E;
    G3_D9994->b0 = 0;
    G3_D9994->r1 = 0x40;
    G3_D9994->g1 = 0x37;
    G3_D9994->b1 = 0;
    G3_D9994->r2 = 0x40;
    G3_D9994->g2 = 0x37;
    G3_D9994->b2 = 0;
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisLow[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisHigh[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisHigh[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0x69;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0x69;
    G3_D9994->y1 = OVL2_DD->axisLow[2] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[3] * 0x46 / 256 + 0x46;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisLow[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisHigh[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisHigh[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisHigh[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    G3_D9994->x0 = 0xD7;
    G3_D9994->y0 = 0x6E;
    G3_D9994->x1 = 0xD7;
    G3_D9994->y1 = OVL2_DD->axisLow[0] * 0x8C / 256 + 0x28;
    G3_D9994->x2 = OVL2_DD->axisLow[1] * 0x46 / 256 + 0xB4;
    G3_D9994->y2 = 0x6E;
    OVL2_DD->packetCursor = emitMenuGouraudTriangle(G3_D9994, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    l.s.r = 0x80;
    l.s.g = 0x80;
    l.s.b = 0x80;
    l.s.abe = 0;
    l.f14 = 0;
    l.s.x0 = 0x69;
    l.s.y0 = 0x28;
    l.s.x1 = 0x8C;
    l.s.y1 = 0x6E;
    l.s.x2 = 0x69;
    l.s.y2 = 0xB4;
    l.s.x3 = 0x46;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    l.s.x0 = 0x69;
    l.s.y0 = 0xB4;
    l.s.x1 = 0x69;
    l.s.y1 = 0x28;
    l.s.x2 = 0x46;
    l.s.y2 = 0x6E;
    l.s.x3 = 0x8C;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    l.s.x0 = 0xD7;
    l.s.y0 = 0x28;
    l.s.x1 = 0xFA;
    l.s.y1 = 0x6E;
    l.s.x2 = 0xD7;
    l.s.y2 = 0xB4;
    l.s.x3 = 0xB4;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    l.s.x0 = 0xD7;
    l.s.y0 = 0xB4;
    l.s.x1 = 0xD7;
    l.s.y1 = 0x28;
    l.s.x2 = 0xB4;
    l.s.y2 = 0x6E;
    l.s.x3 = 0xFA;
    l.s.y3 = 0x6E;
    OVL2_DD->packetCursor = emitMenuFourPointLinePair(&l.s, OVL2_DD->packetCursor, (u_long *)menuGraphics[2]);
    switch (OVL2_DD->calibrationStep) {
    case 0:
        if (OVL2_DD->axisLow[0] < 0x40 && OVL2_DD->axisLow[2] < 0x40)
            OVL2_DD->calibrationStep = 1;
        break;
    case 1:
        if (OVL2_DD->axisHigh[0] > 0xC0 && OVL2_DD->axisHigh[2] > 0xC0)
            OVL2_DD->calibrationStep = 2;
        break;
    case 2:
        if (OVL2_DD->axisLow[1] < 0x40 && OVL2_DD->axisLow[3] < 0x40)
            OVL2_DD->calibrationStep = 3;
        break;
    case 3:
        if (OVL2_DD->axisHigh[1] > 0xC0 && OVL2_DD->axisHigh[3] > 0xC0)
            OVL2_DD->calibrationStep = 4;
        break;
    case 4:
        if (OVL2_CX->pressed & 0x40) {
            playGameSample(0x3C);
            r = (Ovl2CalRec *)(gameDisplayState + 0x2B0);
            for (i = 0; i < 4; i++) {
                r[i].lo = OVL2_DD->axisLow[i];
                r[i].mid = gameDisplayState[i * 2 + 0x62];
                r[i].hi = OVL2_DD->axisHigh[i];
            }
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            resetDrawSlotOffset(2, 0);
            initDrawSlotMotion(0, 1);
        }
        break;
    }
    MENU_SELECTION_BYTES[0x14] = panelMenuState[0xFC] + 0x45;
}

void stepControlCalibration(unsigned char *context)
{
    if (OVL2_DD->controlPage == 1) {
        updateAxisCalibration();
    }
    if (OVL2_DD->controlPage == 3) {
        updateFourAxisCalibration();
    }
    if (*(short *)(gameDisplayState + 0x156) == 2 ||
        OVL2_CX->deviceKind != OVL2_DDT->lastDeviceKind) {
        *panelMenuState = 1;
        panelMenuState[1] = 0;
    }
}

void initSettingsMenu(void) {
    uploadMenuTimBundle(menuGraphics[40]);
    panelMenuState[1] = 1;
    resetDrawSlotOffset(2, 12);
    setActiveDrawSlotMask(0, 1);
    setActiveDrawSlotMask(2, 0x1000);
    panelMenuState[0x100] = 0;
    panelMenuState[0x101] = gameDisplayState[0x39A] & 1;
    panelMenuState[0x102] = (unsigned char)gameDisplayState[0x398];
    panelMenuState[0x103] = (unsigned char)gameDisplayState[0x399];
    panelMenuState[3] = 0;
    setDrawSelectionByte(5, panelMenuState[6]);
    setDrawSelectionByte(6, 0);
    setMenuRamp(1, 1, 0, 0x1E);
    setMenuStreamRequestTable(panelStreamRequest);
}

int stepSettingsMenuOpening(void)
{
    int s;

    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 2, 0x1E, 0x1E);
    }
    s = getMenuRampState(1);
    if (s == 2) {
        panelMenuState[1] = s;
    }
}

void handleSettingsMenuInput(void)
{
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (panelMenuState[6] < 3) {
            panelMenuState[6] = panelMenuState[6] + 1;
        } else {
            panelMenuState[6] = 0;
        }
        playGameSample(0x3D);
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        unsigned char v = panelMenuState[6];
        if (v == 0) {
            panelMenuState[6] = 3;
        } else {
            panelMenuState[6] = v - 1;
        }
        playGameSample(0x3D);
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 3, -1, -1);
        panelMenuState[1] = 3;
        panelMenuState[3] = 1;
        playGameSample(0x3C);
        playGameSample(0x5B);
    }
    setDrawSelectionByte(5, panelMenuState[6]);
    setDrawSelectionByte(6, 0);
    if (OVL2_CX->held & 1) {
        setDrawSelectionByte(6, 1);
    }
    if (OVL2_CX->held & 2) {
        setDrawSelectionByte(6, 2);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        setMenuRamp(1, 3, -1, -1);
        panelMenuState[1] = 3;
        panelMenuState[3] = 2;
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
}

void finishSettingsMenuSelection(void)
{
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 0, 0, 0);
    }
    if (getMenuRampState(1) != 0) {
        return;
    }
    if (panelMenuState[3] == 1) {
        switch (panelMenuState[6]) {
        case 0:
            panelMenuState[1] = 4;
            resetDrawSlotOffset(2, 0xD);
            setActiveDrawSlotMask(2, 0x2000);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
            requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
            break;
        case 1:
            panelMenuState[1] = 5;
            resetDrawSlotOffset(2, 0xE);
            setActiveDrawSlotMask(2, 0x4000);
            break;
        case 2:
            panelMenuState[1] = 6;
            resetDrawSlotOffset(2, 0xF);
            setActiveDrawSlotMask(0, 0);
            setActiveDrawSlotMask(2, 0x8000);
            *(unsigned short *)(panelMenuState + 0x106) = (u16)displayControl->screenX;
            *(unsigned short *)(panelMenuState + 0x108) = (u16)displayControl->screenY;
            break;
        case 3:
            panelMenuState[1] = 7;
            break;
        }
    } else if (panelMenuState[3] == 2) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
    }
}

extern TILE *emitMenuTile(Ovl2PrimSrc2 *s, TILE *p, u_long *ot);
/* The mode record as the sound screen uses it: the cursor row and the saved settings at 0x100, the bar tile source at 0x12A. */
typedef struct { char pad0[0x100]; u8 row, mode, vol1, vol2; char pad104[0x26]; Ovl2PrimSrc2 ts; } Ovl2DdSnd;
#define OVL2_SN ((Ovl2DdSnd *)panelMenuState)
#define PAD_HELD (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG (*(u32 *)(gameDisplayState + 0x12C))
#define PAD_REP (*(u32 *)(gameDisplayState + 0x130))

void updatePanelSoundOptions(void)
{
    int ret;
    u8 *mode;
    u8 *vol1;
    u8 *vol2;
    int stereo;
    int n;

    ret = 1;
    mode = (u8 *)gameDisplayState + 0x39A;
    vol1 = (u8 *)gameDisplayState + 0x398;
    vol2 = (u8 *)gameDisplayState + 0x399;
    stereo = *mode & 1;
    if (stereo == 0) {
        setStreamMono(0);
        applyStreamMix();
        if (panelMenuState[0x100] == 0)
            setDrawSelectionByte(6, 0);
        else
            setDrawSelectionByte(6, 1);
    } else {
        setDrawSelectionByte(6, 2);
    }
    if (stereo == 1) {
        setStreamMono(1);
        applyStreamMix();
        if (panelMenuState[0x100] == 0)
            setDrawSelectionByte(7, 0);
        else
            setDrawSelectionByte(7, 1);
    } else {
        setDrawSelectionByte(7, 2);
    }
    setDrawSelectionByte(0x32, 0);

    OVL2_SN->ts.x0 = *vol1 * 0xDD / 0xFF + 0x37;
    OVL2_SN->ts.y0 = 0xC2;
    OVL2_SN->ts.r = OVL2_SN->ts.g = OVL2_SN->ts.b = 0;
    OVL2_SN->ts.x1 = 2;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_SN->ts.abe = 0;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, (u_long *)menuGraphics[2] + 2);
    OVL2_SN->ts.x0 = 0x38;
    OVL2_SN->ts.y0 = 0xC2;
    if (panelMenuState[0x100] == 1) {
        OVL2_SN->ts.r = 0xCF;
        OVL2_SN->ts.g = 0x8B;
        OVL2_SN->ts.b = 0x17;
        setDrawSelectionByte(0x32, 1);
    } else {
        OVL2_SN->ts.r = 0xE5;
        OVL2_SN->ts.g = 0xE5;
        OVL2_SN->ts.b = 0xD5;
    }
    OVL2_SN->ts.x1 = *vol1 * 0xDD / 0xFF;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, (u_long *)menuGraphics[2] + 2);

    OVL2_SN->ts.x0 = *vol2 * 0xDD / 0xFF + 0x37;
    OVL2_SN->ts.y0 = 0x10C;
    OVL2_SN->ts.r = OVL2_SN->ts.g = OVL2_SN->ts.b = 0;
    OVL2_SN->ts.x1 = 2;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, (u_long *)menuGraphics[2] + 2);
    OVL2_SN->ts.x0 = 0x38;
    OVL2_SN->ts.y0 = 0x10C;
    if (panelMenuState[0x100] == 2) {
        OVL2_SN->ts.r = 0xCF;
        OVL2_SN->ts.g = 0x8B;
        OVL2_SN->ts.b = 0x17;
        setDrawSelectionByte(0x32, 2);
    } else {
        OVL2_SN->ts.r = 0xE5;
        OVL2_SN->ts.g = 0xE5;
        OVL2_SN->ts.b = 0xD5;
    }
    OVL2_SN->ts.x1 = (u32)*vol2 * 0xDD / 0xFF;
    OVL2_SN->ts.y1 = 0x40;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, (u_long *)menuGraphics[2] + 2);

    n = measureMenuCdLevel();
    n = n * 0xF / 0x7FFF;
    OVL2_SN->ts.x0 = 0x32;
    OVL2_SN->ts.y0 = 0xBD;
    OVL2_SN->ts.x1 = n * 7;
    OVL2_SN->ts.y1 = 0xC;
    OVL2_SN->ts.r = 0xCF;
    OVL2_SN->ts.g = 0x8B;
    OVL2_SN->ts.b = 0x17;
    OVL2_DD->packetCursor = emitMenuTile(&OVL2_SN->ts, OVL2_DD->packetCursor, (u_long *)menuGraphics[2] + 1);

    if (PAD_REP & 2) {
        if (panelMenuState[0x100] < 2)
            panelMenuState[0x100]++;
        else
            panelMenuState[0x100] = 0;
        playGameSample(0x3D);
    }
    if (PAD_REP & 1) {
        if (panelMenuState[0x100] != 0)
            panelMenuState[0x100]--;
        else
            panelMenuState[0x100] = 2;
        playGameSample(0x3D);
    }
    setDrawSelectionByte(5, 0);
    if (PAD_HELD & 1)
        setDrawSelectionByte(5, 1);
    else if (PAD_HELD & 2)
        setDrawSelectionByte(5, 2);

    if (PAD_REP & 8) {
        if (panelMenuState[0x100] == 0) {
            if (stereo == 0)
                *mode |= 1;
            else
                *mode = 0;
            playGameSample(0x3D);
        } else if (panelMenuState[0x100] == 1) {
            if (*vol1 < 0xF0) {
                *vol1 += 0x10;
                playGameSample(0x2E);
            } else if (*vol1 != 0xFF) {
                *vol1 = 0xFF;
                playGameSample(0x2E);
            }
        } else if (panelMenuState[0x100] == 2) {
            if (*vol2 < 0xF0) {
                *vol2 += 0x10;
                playGameSample(0x2E);
            } else if (*vol2 != 0xFF) {
                *vol2 = 0xFF;
                playGameSample(0x2E);
            }
        }
    }
    if (PAD_REP & 4) {
        if (panelMenuState[0x100] == 0) {
            if (stereo == 0)
                *mode |= 1;
            else
                *mode = 0;
            playGameSample(0x3D);
        } else if (panelMenuState[0x100] == 1) {
            if (*vol1 > 0x10) {
                *vol1 -= 0x10;
                playGameSample(0x2E);
            } else if (*vol1 != 0) {
                *vol1 = 0;
                playGameSample(0x2E);
            }
        } else if (panelMenuState[0x100] == 2) {
            if (*vol2 > 0x10) {
                *vol2 -= 0x10;
                playGameSample(0x2E);
            } else if (*vol2 != 0) {
                *vol2 = 0;
                playGameSample(0x2E);
            }
        }
    }

    if ((PAD_TRIG & 0x10) && !(PAD_HELD & 0x2F)) {
        panelMenuState[0x101] = gameDisplayState[0x39A] & 1;
        panelMenuState[0x102] = gameDisplayState[0x398];
        panelMenuState[0x103] = gameDisplayState[0x399];
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3C);
        setDrawSelectionByte(5, panelMenuState[6]);
        setDrawSelectionByte(6, 0);
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
        OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
        ret = 3;
    }
    if ((PAD_TRIG & 0x20) && !(PAD_HELD & 0x5F)) {
        if (panelMenuState[0x101] == 1)
            gameDisplayState[0x39A] |= 1;
        else
            gameDisplayState[0x39A] &= ~1;
        gameDisplayState[0x398] = panelMenuState[0x102];
        gameDisplayState[0x399] = panelMenuState[0x103];
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3B);
        setDrawSelectionByte(5, panelMenuState[6]);
        setDrawSelectionByte(6, 0);
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
        OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
        ret = 3;
    }
    updateMenuStream(ret, 0);
}

/* Four opaque black-to-color ramps use the same top and bottom Y coordinates. */
void drawColorRamps(void)
{
    if (OVL2_CX->pressed & 0x30) {
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(2, 0x1000);
        playGameSample(0x3B);
    }
    OVL2_DD->gradient.abe = 0;
    OVL2_DD->gradient.x0 = 0x3C;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x41;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x3C;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x41;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r0 = 0;
    OVL2_DD->gradient.g0 = 0;
    OVL2_DD->gradient.b0 = 0;
    OVL2_DD->gradient.r1 = 0;
    OVL2_DD->gradient.g1 = 0;
    OVL2_DD->gradient.b1 = 0;
    OVL2_DD->gradient.r2 = 0xFF;
    OVL2_DD->gradient.g2 = 0;
    OVL2_DD->gradient.b2 = 0;
    OVL2_DD->gradient.r3 = 0xFF;
    OVL2_DD->gradient.g3 = 0;
    OVL2_DD->gradient.b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, (u_long *)(menuGraphics[2] + 4));

    OVL2_DD->gradient.x0 = 0x48;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x4D;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x48;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x4D;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0;
    OVL2_DD->gradient.g2 = 0xFF;
    OVL2_DD->gradient.b2 = 0;
    OVL2_DD->gradient.r3 = 0;
    OVL2_DD->gradient.g3 = 0xFF;
    OVL2_DD->gradient.b3 = 0;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, (u_long *)(menuGraphics[2] + 4));

    OVL2_DD->gradient.x0 = 0x53;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x58;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x53;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x58;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0;
    OVL2_DD->gradient.g2 = 0;
    OVL2_DD->gradient.b2 = 0xFF;
    OVL2_DD->gradient.r3 = 0;
    OVL2_DD->gradient.g3 = 0;
    OVL2_DD->gradient.b3 = 0xFF;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, (u_long *)(menuGraphics[2] + 4));

    OVL2_DD->gradient.x0 = 0x63;
    OVL2_DD->gradient.y0 = 0x98;
    OVL2_DD->gradient.x1 = 0x68;
    OVL2_DD->gradient.y1 = 0x98;
    OVL2_DD->gradient.x2 = 0x63;
    OVL2_DD->gradient.y2 = 0x140;
    OVL2_DD->gradient.x3 = 0x68;
    OVL2_DD->gradient.y3 = 0x140;
    OVL2_DD->gradient.r2 = 0xFF;
    OVL2_DD->gradient.g2 = 0xFF;
    OVL2_DD->gradient.b2 = 0xFF;
    OVL2_DD->gradient.r3 = 0xFF;
    OVL2_DD->gradient.g3 = 0xFF;
    OVL2_DD->gradient.b3 = 0xFF;
    OVL2_DD->packetCursor = emitMenuGouraudQuad(&OVL2_DD->gradient, OVL2_DD->packetCursor, (u_long *)(menuGraphics[2] + 4));
}

/* PROTO: integer result for retail branch scheduling. Callers must ignore fallthrough. */
int updatePanelScreenPosition(void)
{
    int played;

    played = 0;
    if ((OVL2_CX->pressedOrRepeat & 8) && displayControl->screenX < 0xC) {
        displayControl->screenX++;
        setDrawSelectionByte(7, 1);
        playGameSample(0x2E);
        played = 1;
    } else {
        setDrawSelectionByte(7, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 4) && displayControl->screenX >= -0xB) {
        displayControl->screenX--;
        setDrawSelectionByte(9, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(9, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 2) && displayControl->screenY < 8) {
        displayControl->screenY++;
        setDrawSelectionByte(8, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(8, 0);
    }
    if ((OVL2_CX->pressedOrRepeat & 1) && displayControl->screenY > 0) {
        displayControl->screenY--;
        setDrawSelectionByte(6, 1);
        if (!played) {
            playGameSample(0x2E);
        }
        played = 1;
    } else {
        setDrawSelectionByte(6, 0);
    }
    if (GetODE() != 0) {
        displayControl->requestFlags |= 2;
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(0, 3);
        setActiveDrawSlotMask(2, 0x1000);
        displayControl->requestFlags |= 2;
        playGameSample(0x3C);
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        displayControl->screenX = OVL2_DDT->savedScreenX;
        displayControl->screenY = OVL2_DDT->savedScreenY;
        setMenuRamp(1, 1, 0, 0x1E);
        panelMenuState[1] = 1;
        setActiveDrawSlotMask(0, 3);
        setActiveDrawSlotMask(2, 0x1000);
        displayControl->requestFlags |= 2;
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    } else {
        if (OVL2_CX->deviceKind & 0x10) {
            if (OVL2_CX->rawAxes[3] > 0x80) {
                displayControl->screenX = -2;
                displayControl->screenY = 0;
            }
        }
        if (!(OVL2_CX->deviceKind & 0x10)) {
            if (((GameDisplayState *)gameDisplayState)->padInput[0].pressed & 0x1000) {
                displayControl->screenX = -2;
                displayControl->screenY = 0;
                playGameSample(0x30);
            }
        }
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800D2568", func_800DBAEC);

int handleOptionMenuInput(unsigned char *p)
{
    int pad;
    int t;

    pad = OVL2_CX->pressedOrRepeat;
    if (pad & 0xF) {
        playGameSample(0x3D);
        if (pad & 2) {
            p[3] = (p[3] + 1) % 3;
        }
        if (pad & 1) {
            p[3] = (p[3] + 2) % 3;
        }
        if (pad & 0xC) {
            switch (p[3]) {
            case 0:
                p[0] ^= 1;
                break;
            case 1:
                t = p[1];
                if (pad & 8) {
                    t += 1;
                } else {
                    t += 2;
                }
                t %= 3;
                p[1] = t;
                break;
            case 2:
                p[2] = p[2] == 0;
                break;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        playGameSample(0x3C);
        return 1;
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
        return 2;
    }
    if (p[3] == 0) {
        OVL2_DC0->selection->view.options.highlight = p[0];
    } else if (p[3] == 1) {
        OVL2_DC0->selection->view.options.highlight = p[1] + 2;
    } else if (p[3] == 2) {
        OVL2_DC0->selection->view.options.highlight = p[2] + 5;
    }
    if (OVL2_CX->held & 1) {
        OVL2_DC0->selection->view.options.direction = 1;
    } else if (OVL2_CX->held & 2) {
        OVL2_DC0->selection->view.options.direction = 2;
    } else {
        OVL2_DC0->selection->view.options.direction = 0;
    }
    OVL2_DC0->selection->view.options.inputPanel = p[0];
    OVL2_DC0->selection->view.options.padEffect = p[1];
    OVL2_DC0->selection->view.options.radarMap = p[2];
    OVL2_DC0->selection->view.options.row = p[3];
    return 0;
}

int applyOptionMenuValues(unsigned char *a)
{
    int c;

    if (a[0] == 0) {
        ((GameDisplayState *)gameDisplayState)->f39C = 1;
    } else {
        ((GameDisplayState *)gameDisplayState)->f39C = 0;
    }

    if (a[1] == 2) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = *p & -4;
    } else if (a[1] == 1) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = (*p | 1) & -3;
    } else if (a[1] == 0) {
        int *p = &((GameDisplayState *)gameDisplayState)->input.flags;
        *p = *p | 3;
    }

    c = a[2];
    if (c == 0) {
        ((GameDisplayState *)gameDisplayState)->f95A = 0;
    } else if (c == 1) {
        ((GameDisplayState *)gameDisplayState)->f95A = c;
    }

    return 2;
}

extern int (*optionMenuSteps[3])(u8 *);

void stepOptionMenu(void)
{
    Ovl2Dd *p;
    int r;

    r = optionMenuSteps[OVL2_DD->optionMenuStep](OVL2_DD->options);
    if (r == 1)
        OVL2_DD->optionMenuStep++;
    if (r == 2) {
        p = OVL2_DD;
        p->optionsDone = 1;
        p->optionMenuStep = 0;
        setMenuRamp(1, 1, 0, 30);
        setActiveDrawSlotMask(2, 0x1000);
    }
}

void initResultsList(void)
{
    int i;
    int *r;
    MenuRecordBlock *records = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;

    r = (int *)relocateOffsetList((void *)(menuGraphics[10] = displayScene->streamReadSlot));
    uploadMenuTimBundle(r[1]);
    uploadMenuTimBundle(*(int *)(menuGraphics[6] + 0x18));
    setResidentArenaCursor(r[1]);
    menuGraphics[0x77] = (int)relocateOffsetList((void *)r[0]);
    resultsList = (Ovl2List *)allocResidentBytes(sizeof(Ovl2List));
    resultsList->missionCount = 0;
    for (i = 0; i < 0x3B; i++) {
        if (((GameDisplayState *)gameDisplayState)->menuRecordBlock.lastRank[i] != 0) {
            resultsList->missionSlots[resultsList->missionCount] = i;
            resultsList->missionCount++;
        }
    }
    resultsList->missionSlots[resultsList->missionCount] = (u8)((GameDisplayState *)gameDisplayState)->missionSlot;
    resultsList->missionCount++;
    resultsList->stageEntryCount = 0;
    for (i = 0; i < 0x40; i++) {
        if (records->stageEntryFlags[i] == 1) {
            resultsList->stageEntryCount++;
        }
    }
    resultsList->stageOptionCount = 0;
    for (i = 0; i < 0x10; i++) {
        if (records->stageOptionFlags[i] == 1) {
            resultsList->stageOptionCount++;
        }
    }
    resultsList->selectedIndex = resultsList->missionCount - 1;
    uploadMenuTimAt(*(int *)(menuGraphics[0x77] + selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]) * 4), 0x3C0, 0x100, 0x300, 1);
    panelMenuState[1] += 1;
    resetDrawSlotOffset(2, 0x11);
    resetDrawSlotOffset(2, 0x12);
    setActiveDrawSlotMask(2, 0x60000);

    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.lastRank = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.lastRank[resultsList->missionSlots[resultsList->selectedIndex]];
    ((MenuDrawSelection *)menuGridState[0x17])->view.results.difficulty = (u8)((GameDisplayState *)gameDisplayState)->difficulty;
    ((MenuDrawSelection *)menuGridState[0x17])->view.results.selectedSaveSlot = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.selectedSaveSlot;
}

void stepResultsList(void)
{
    MenuRecordBlock *r;
    int code;
    int k;
    int m;
    int t;

    r = (MenuRecordBlock *)(gameDisplayState + 0x95C);
    code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    setOverlayTextColor(0x80, 0x80, 0x80);
    setOverlayTextPosition(0x1D, 0x41);
    printOverlayQuadText((((GameDisplayState *)gameDisplayState)->playerName));
    setOverlayTextBlend(-1);
    selectOverlayFont(8);
    k = resultsList->missionSlots[resultsList->selectedIndex];
    if (((GameDisplayState *)gameDisplayState)->difficulty == 0) {
        t = r->bestFrames[0][k];
    } else if (((GameDisplayState *)gameDisplayState)->difficulty == 1) {
        t = r->bestFrames[1][k];
    } else if (((GameDisplayState *)gameDisplayState)->difficulty == 2) {
        t = r->bestFrames[2][k];
    }
    if (t < 0) {
        t = 0;
    }
    if (t > 107999999) {
        t = 107999999;
    }
    setOverlayTextPosition(0xEA, 0x98);
    printZeroFilledOverlayQuadText("%2d:%2d;%2d", t / 1800, t / 30 - t / 1800 * 60, t % 30 * 100 / 30);
    selectOverlayFont(3);
    setOverlayTextBlend(2);
    setOverlayTextPosition(0xB4, 0x6E);
    printOverlayQuadText("%d\n", r->totalDebriefEvents);
    setOverlayTextPosition(0xB4, 0x80);
    printOverlayQuadText("%d\n", r->totalCrashes);
    setOverlayTextPosition(0xB4, 0x93);
    printOverlayQuadText("%d/%d\n", resultsList->stageEntryCount, 0x14);
    setOverlayTextPosition(0xB4, 0xA7);
    printOverlayQuadText("%d/%d\n", resultsList->stageOptionCount, 0xD);
    setOverlayTextPosition(0x91, 0xD7);
    printOverlayQuadText(recordMissionNames[resultsList->missionSlots[resultsList->selectedIndex]]);
    setOverlayTextPosition(0x5E, 0xFD);
    printOverlayQuadText(recordGroupNames[code]);
    setOverlayTextBlend(1);
    setOverlayTextPosition(0xFD, 0xFB);
    t = r->lastFrames[resultsList->missionSlots[resultsList->selectedIndex]];
    printZeroFilledOverlayQuadText("%2d:%2d.%2d\n", t / 1800, t / 30 - t / 1800 * 60, t % 30 * 100 / 30);
    setOverlayTextPosition(0xAF, 0x11A);
    printOverlayQuadText("%d\n", r->lastDebriefEventCount[resultsList->missionSlots[resultsList->selectedIndex]]);
    setOverlayTextPosition(0xAF, 0x12F);
    printOverlayQuadText("%d\n", r->missionCrashes[resultsList->missionSlots[resultsList->selectedIndex]]);
    selectOverlayFont(8);
    setOverlayTextBlend(2);
    setOverlayTextPosition(0x91, 0x167);
    t = r->totalMissionFrames;
    if (t < 0) {
        t = 0;
    }
    if (t > 107999999) {
        t = 107999999;
    }
    printZeroFilledOverlayQuadText("%3d:%2d:%2d", t / 108000, t / 1800 - t / 108000 * 60, t / 30 - t / 1800 * 60);
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.lastRank = r->lastRank[resultsList->missionSlots[resultsList->selectedIndex]];
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.difficulty = ((GameDisplayState *)gameDisplayState)->difficulty;
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.selectedSaveSlot = r->selectedSaveSlot;
    m = (resultsList->selectedIndex < resultsList->missionCount - 1) << 1;
    if (resultsList->selectedIndex != 0) {
        m |= 1;
    }
    setDrawSelectionByte(0x31, m);
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 0;
    if (OVL2_CX->pressedOrRepeat & 8) {
        if (resultsList->selectedIndex < resultsList->missionCount - 1) {
            resultsList->selectedIndex++;
            playGameSample(0x3D);
            ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 1;
            code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
            uploadMenuTimAt(((int *)menuGraphics[0x77])[code], 0x3C0, 0x100, 0x300, 1);
        }
    } else if (OVL2_CX->pressedOrRepeat & 4) {
        if (resultsList->selectedIndex != 0) {
            resultsList->selectedIndex--;
            playGameSample(0x3D);
            ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.movement = 2;
            code = selectMenuStageGroup(resultsList->missionSlots[resultsList->selectedIndex]);
            uploadMenuTimAt(((int *)menuGraphics[0x77])[code], 0x3C0, 0x100, 0x300, 1);
        }
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        setResidentArenaCursor(menuGraphics[0xA]);
        playGameSample(0x3B);
        OVL2_CX->pressed = 0;
    }
    ((MenuDrawSelection *)MENU_SELECTION_BYTES)->view.results.selectedSaveSlot = OVL2_CX->selectedSaveSlot;
}

void beginPanelSaveMenu(void)
{
    Ovl2Gs *g;

    panelMenuState[1] = panelMenuState[1] + 1;
    g = OVL2_GS;
    g->records[0][15].phase = 1;
    g->viewerBank = 6;
    g->menuStep = 0;
    if (OVL2_CX->menuModeFlags & 0x10) {
        g->fE0 = 3;
    } else {
        g->fE0 = 1;
    }
    setActiveDrawSlotMask(0, 0x8000);
}

void stepPanelSaveMenu(void)
{
    menuBank6.dispatch[OVL2_GS->menuStep]();
    if (OVL2_GS->viewerBank == 7) {
        setActiveDrawSlotMask(1, 0);
        OVL2_GS->viewerBank = 0;
        panelMenuState[1] = panelMenuState[1] + 1;
        setMenuRamp(1, 1, 0, 0x1E);
        requestSaveMenuTrailStop();
    }
}

void fadePanelBackFromSaveMenu(void)
{
    int v;
    unsigned char *p;

    v = getMenuRampValue(1);
    if (getMenuRampState(1) == 2) {
        initDrawSlotMotion(0, 1);
        reverseDrawSlotMotion(0, 0xF);
        startMenuTrail();
        p = panelMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(1, 1, 0, 0x19);
    } else {
        displayControl->clearR = (v * 143) / 29;
        displayControl->clearG = (v * 135) / 29;
        displayControl->clearB = (v * 83) / 29;
        displayControl->requestFlags |= 8;
    }
}

int finishPanelSaveReturn(void)
{
    if (getMenuRampState(1) == 2) {
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
    }
}

extern char *audioMeter;
extern int meterSounds[34][3];

/* The two packet banks share five marker orbits. */
typedef struct {
    SPRT left[2][108];
    SPRT right[2][108];
    DR_MODE sep0[2];
    DR_MODE sep1[2];
    SPRT mark[2][5];
    char pad22B8[0x2380 - 0x22B8];
    DR_MODE sep2[2];
    short xDivisor[5];
    short yDivisor[5];
    short angleStep[5];
    short frame;
    u8 selectedControl;
    u8 trackSelectionMode;
} Ovl2Meter;
#define OVL2_MT ((Ovl2Meter *)audioMeter)

void initAudioMeter(void)
{
    SPRT *pa;
    SPRT *pb;
    SPRT *pe;
    int i;
    int j;
    int k;

    audioMeter = (char *)allocResidentBytes(sizeof(Ovl2Meter));
    OVL2_MT->frame = 0;
    OVL2_MT->selectedControl = 2;
    OVL2_MT->trackSelectionMode = 0;
    setMenuStreamRequestTable(meterSounds);
    for (i = 0; i < 2; i++) {
        pa = OVL2_MT->left[i];
        pb = OVL2_MT->right[i];
        for (j = 0; j < 18; j++) {
            for (k = 0; k < 6; k++) {
                setSprt(pa);
                setSemiTrans(pa, 1);
                pa->r0 = 0x80;
                pa->g0 = 0x80;
                pa->b0 = 0x80;
                pa->x0 = j * 8 + 0x9C;
                pa->y0 = 0x15E - k * 0x10;
                pa->w = 8;
                pa->h = 0x10;
                if (k < 3) {
                    pa->u0 = 0xDC;
                    pa->v0 = 0x24;
                    pa->clut = 0xEDB;
                } else {
                    pa->u0 = 0xE4;
                    pa->v0 = 0x14;
                    pa->clut = 0xF1B;
                }
                pa++;
                pb->u0 = 0xEC;
                pb->v0 = 0x18;
                setSprt(pb);
                setSemiTrans(pb, 1);
                pb->r0 = 0x80;
                pb->g0 = 0x80;
                pb->b0 = 0x80;
                pb->x0 = j * 8 + 0x9C;
                pb->y0 = 0x15E - k * 0x10;
                pb->w = 8;
                pb->h = 0x10;
                pb->clut = 0xE9B;
                pb++;
            }
        }
        SetDrawMode(&OVL2_MT->sep0[i], 0, 0, 0x1D, 0);
        SetDrawMode(&OVL2_MT->sep1[i], 0, 0, 0x5D, 0);
    }
    for (i = 0; i < 2; i++) {
        pe = OVL2_MT->mark[i];
        for (k = 0; k < 5; k++) {
            setSprt(pe);
            setSemiTrans(pe, 1);
            pe->r0 = 0x80;
            pe->g0 = 0x80;
            pe->b0 = 0x80;
            pe->w = 0x4C;
            pe->h = 0x54;
            pe->u0 = 0;
            pe->v0 = 0;
            pe->clut = 0xD5B;
            pe++;
        }
        SetDrawMode(&OVL2_MT->sep2[i], 0, 0, 0x5D, 0);
    }
    OVL2_MT->xDivisor[0] = OVL2_MT->yDivisor[0] = 4;
    OVL2_MT->angleStep[0] = 32;
    OVL2_MT->xDivisor[1] = OVL2_MT->yDivisor[1] = 4;
    OVL2_MT->angleStep[1] = -48;
    OVL2_MT->xDivisor[2] = OVL2_MT->yDivisor[2] = 12;
    OVL2_MT->angleStep[2] = 56;
    OVL2_MT->xDivisor[3] = OVL2_MT->yDivisor[3] = 12;
    OVL2_MT->angleStep[3] = -24;
    OVL2_MT->xDivisor[4] = OVL2_MT->yDivisor[4] = 8;
    OVL2_MT->angleStep[4] = 64;
    resetDrawSlotOffset(2, 0x13);
    setActiveDrawSlotMask(2, 0x80000);
    resetDrawSlotOffset(0, 0xE);
    setActiveDrawSlotMask(0, 0x4001);
    uploadMenuTimBundle(menuGraphics[0x2A]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
    panelMenuState[1]++;
}

extern const char *soundTrackNames[33];
extern int getCdRequestFlags(void);
extern int syncStreamQueue(int);

#define OVL2_SND menuSoundState
#define OT_DD1D0 ((u_long *)(OVL2_GS->activeOrderingTable + 4))
#define CX20_DD1D0 (*(int *)(gameDisplayState + 0x20))

void stepAudioMeter(void)
{
    int sums[20];
    int sel;
    short *a;
    short *b;
    SPRT *left;
    SPRT *right;
    SPRT *m;
    short *q;
    int i;
    int j;
    int k;
    int t;
    short c, w, h;
    int n;
    int e;

    sel = 0;
    for (k = 17; k >= 0; k--)
        sums[k] = 0;
    a = readMenuCdChannelWindow(0);
    b = readMenuCdChannelWindow(1);
    left = OVL2_MT->left[OVL2_CX->displayBufferIndex];
    right = OVL2_MT->right[OVL2_CX->displayBufferIndex];
    n = 5;
    k = 0;
    for (i = 0; i < 100; i++) {
        j = i / n;
        sums[k] += abs(*a++);
        sums[k] += abs(*b++);
        if (i % n == n - 1) {
            sums[k] /= n * 2;
            sums[k] = sums[k] * 7 / 0x8000;
            if (j < 18)
                k++;
        }
    }
    for (i = 0; i < 18; i++) {
        for (k = 0; k < sums[i]; k++) {
            addPrim(OT_DD1D0, &left[i * 6 + k]);
        }
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep0[OVL2_CX->displayBufferIndex]);
    for (i = 0; i < 18; i++) {
        for (k = 0; k < sums[i]; k++) {
            addPrim(OT_DD1D0, &right[i * 6 + k]);
        }
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep1[OVL2_CX->displayBufferIndex]);
    m = OVL2_MT->mark[OVL2_CX->displayBufferIndex];
    measureMenuCdLevel();
    q = &m->y0;
    for (e = 0; e < 5; e++) {
        c = OVL2_MT->angleStep[e];
        w = OVL2_MT->xDivisor[e];
        h = OVL2_MT->yDivisor[e];
        q[-1] = rcos(OVL2_MT->frame * c) * 0x4C / w / 4096 + 0x25;
        q[0] = rsin(OVL2_MT->frame * c) * 0x54 / h / 4096 + 0x12E;
        q += 10;
        addPrim(OT_DD1D0, m);
        m++;
    }
    addPrim(OT_DD1D0, &OVL2_MT->sep2[OVL2_CX->displayBufferIndex]);
    if (OVL2_CX->pressedOrRepeat & 8) {
        switch (OVL2_MT->selectedControl) {
        case 1:
            OVL2_MT->selectedControl = 0;
            break;
        case 7:
            OVL2_MT->selectedControl = 2;
            break;
        default:
            OVL2_MT->selectedControl++;
            break;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 4) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            OVL2_MT->selectedControl = 1;
            break;
        case 2:
            OVL2_MT->selectedControl = 7;
            break;
        default:
            OVL2_MT->selectedControl--;
            break;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 3) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            OVL2_MT->selectedControl = 2;
            break;
        case 1:
            OVL2_MT->selectedControl = 4;
            break;
        case 2:
        case 3:
            OVL2_MT->selectedControl = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            OVL2_MT->selectedControl = 1;
            break;
        }
    }
    if ((OVL2_CX->pressedOrRepeat & 0x10) && !(OVL2_CX->held & 0x20)) {
        switch (OVL2_MT->selectedControl) {
        case 0:
            if (OVL2_MT->trackSelectionMode == 0)
                OVL2_SND->requestedStreamIndex--;
            if (OVL2_MT->trackSelectionMode == 1)
                OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
            break;
        case 1:
            if (OVL2_MT->trackSelectionMode == 0)
                OVL2_SND->requestedStreamIndex++;
            if (OVL2_MT->trackSelectionMode == 1)
                OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
            break;
        case 2:
            OVL2_MT->trackSelectionMode = 0;
            break;
        case 3:
            OVL2_MT->trackSelectionMode = 1;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        case 7:
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            requestStreamReset(0, 0);
            OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
            OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
            OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
            OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
            OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
            break;
        }
    }
    MENU_SELECTION_BYTES[1] = OVL2_MT->selectedControl;
    if (syncStreamQueue(1) == 0 && (OVL2_SND->streamFlags & 1)) {
        if (OVL2_MT->trackSelectionMode == 0)
            OVL2_SND->requestedStreamIndex++;
        if (OVL2_MT->trackSelectionMode == 1)
            OVL2_SND->requestedStreamIndex = CX20_DD1D0 % 32;
    }
    if (OVL2_SND->requestedStreamIndex < 0)
        OVL2_SND->requestedStreamIndex = 0x20;
    if (OVL2_SND->requestedStreamIndex > 0x20)
        OVL2_SND->requestedStreamIndex = 0;
    if (getCdRequestFlags() & 0x40000000)
        OVL2_SND->streamFlags |= 2;
    else
        OVL2_SND->streamFlags &= ~2;
    updateMenuStream(sel, OVL2_SND->requestedStreamIndex);
    t = getCdStreamTicks();
    selectOverlayFont(3);
    setOverlayTextBlend(2);
    setOverlayTextColor(0x80, 0x80, 0x80);
    setOverlayTextPosition(0x66, 0x90);
    printZeroFilledOverlayQuadText("%2d", OVL2_SND->requestedStreamIndex);
    setOverlayTextPosition(0x7C, 0x90);
    printOverlayQuadText(soundTrackNames[OVL2_SND->requestedStreamIndex]);
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    setOverlayTextPosition(200, 0x18A);
    if (getCdRequestFlags() & 0x40000000) {
        if (CX20_DD1D0 % 60 / 30)
            printZeroFilledOverlayQuadText("%2d:%2d.%2d", t / 3600, t / 60 - t / 3600 * 60, t % 60 * 100 / 60);
    } else {
        printZeroFilledOverlayQuadText("%2d:%2d.%2d", t / 3600, t / 60 - t / 3600 * 60, t % 60 * 100 / 60);
    }
    if (!(getCdRequestFlags() & 0x2000000) || (getCdRequestFlags() & 0x40000000))
        OVL2_MT->frame++;
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        initDrawSlotMotion(0, 1);
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        requestStreamReset(0, 0);
        /* This exit restarts only the first three voices. */
        OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
        OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
        OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
        OVL2_CX->pressed = 0;
    }
}

void finishRecordConfirmSetup(unsigned char *context)
{
    int *s0;
    int t;
    int **pp;

    resetDrawSlotOffset(2, 0x16);
    setActiveDrawSlotMask(2, 0x400000);
    pp = &menuGraphics;
    if (OVL2_CX->assetReadPending == 1)
        return;
    t = displayScene->streamReadSlot;
    (*pp)[10] = t;
    s0 = (int *)relocateOffsetList((void *)t);
    uploadMenuTimBundle(s0[2]);
    setResidentArenaCursor(s0[2]);
    t = (int)relocateOffsetList((void *)s0[0]);
    (*pp)[0x75] = t;
    t = (int)relocateOffsetList((void *)s0[1]);
    (*pp)[0x77] = t;
    panelMenuState[1]++;
}

void handleRecordConfirmInput(unsigned char *context)
{
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0) {
            *(int *)((char *)menuGraphics + 0x11C) = 1;
            gameDisplayState[0x95F] = 1;
            gameDisplayState[0x3A8] = recordSelectionIds[0];
        }
    }
    if (OVL2_CX->pressed & 0x20) {
        if ((OVL2_CX->held & 0x5F) == 0) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            ((Unk80112DC4_84 *)menuGraphics)->viewerBank = 0;
            ((Unk80112DC4_84 *)menuGraphics)->menuStep = 0;
            gameDisplayState[0x95F] = 0;
            setResidentArenaCursor(*(int *)((char *)menuGraphics + 0x28));
            OVL2_CX->pressed = 0;
        }
    }
    stageScene->f4 = 0;
}

int initPanelMenu(void)
{
    int *p;

    OVL2_GS->f270 = OVL2_GS->f270 + 1;
    if (OVL2_GS->f270 < 2) {
        return 0;
    }
    {
        OVL2_GS->f270 = 0;
        ((Ovl2Dd *)panelMenuState)->controlPage = 0;
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        panelMenuState[4] = 0;
        panelMenuState[5] = 0;
        panelMenuState[6] = 0;
        panelMenuState[2] = 0;
        ((Ovl2Dd *)panelMenuState)->optionMenuStep = 0;
        ((Ovl2Dd *)panelMenuState)->bindingEditorActive = 0;
        panelMenuState[0x1C] = 0;
        panelMenuState[0x1D] = 0;
        panelMenuState[0x1E] = 0;
        panelMenuState[0x1F] = 0;
        panelMenuState[0x20] = 0;
        panelMenuState[0x21] = 0;
        panelMenuState[0x22] = 0;
        panelMenuState[0x23] = 0;
        retractMenuPathSprites();
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[0] = panelOrder0;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[1] = panelOrder1;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[2] = panelOrder2;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[3] = panelOrder3;
        ((Ovl2Dd *)panelMenuState)->buttonLines[0] = panelLines0;
        ((Ovl2Dd *)panelMenuState)->buttonLines[1] = panelLines1;
        ((Ovl2Dd *)panelMenuState)->buttonLines[2] = panelLines2;
        ((Ovl2Dd *)panelMenuState)->pageReloadPending = 0;
        ((Ovl2Dd *)panelMenuState)->buttonLines[3] = panelLines3;
        if (((Ovl2Dd *)panelMenuState)->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x1BC / 4])[((Ovl2Dd *)panelMenuState)->controlPage]);
        }
        resetControlMenuPage0();
        resetControlMenuPage1();
        resetControlMenuPage2();
        resetControlMenuPage3();
        OVL2_GS->f50 = 0;
        OVL2_GS->menuPhase = 1;
        OVL2_GS->loadStep = 0;
        p = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
        OVL2_GS->f1C = p;
        setDrawScriptBank(relocateOffsetList((void *)p[1]), 0x16, 2);
        OVL2_GS->f98 = OVL2_GS->f1C[2];
        OVL2_GS->fA0 = OVL2_GS->f1C[4];
        OVL2_GS->fA4 = OVL2_GS->f1C[5];
        OVL2_GS->fA8 = OVL2_GS->f1C[6];
    }
}

extern void (*panelLoadSteps[])(void);

void updatePanelMenu(void)
{
    ((Ovl2Dd *)panelMenuState)->packetCursor = (void *)OVL2_GS->packetCursor;
    ((MenuModeDispatch const *)menuModeBanks[panelMenuState[0]])[panelMenuState[1]](panelMenuState);
    if (panelMenuState[2] == 1) {
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        OVL2_GS->choiceStep = 0;
        OVL2_GS->loadStep = 0;
        setResidentArenaCursor((int)panelMenuState);
    }
    panelLoadSteps[OVL2_GS->loadStep]();
    OVL2_GS->packetCursor = (int)((Ovl2Dd *)panelMenuState)->packetCursor;
}

void startPanelMenuReload(void)
{
    OVL2_GS->menuPhase = OVL2_GS->menuPhase + 1;
    displayControl->clearR = 0x8F;
    displayControl->clearG = 0x87;
    displayControl->clearB = 0x53;
    displayControl->requestFlags |= 8;
    setMenuTrailState(2);
    OVL2_GS->loadStep = 0xA;
}

void reloadPanelMenuForRecordConfirm(void)
{
    menuLoadSteps[OVL2_GS->loadStep](0);
    if (OVL2_GS->loadStep == 3) {
        panelMenuState[0] = 9;
        panelMenuState[1] = 0;
        ((Ovl2Dd *)panelMenuState)->controlPage = 0;
        panelMenuState[4] = 0;
        panelMenuState[5] = 0;
        panelMenuState[6] = 0;
        panelMenuState[2] = 0;
        ((Ovl2Dd *)panelMenuState)->bindingEditorActive = 0;
        panelMenuState[0x1C] = 0;
        panelMenuState[0x1D] = 0;
        panelMenuState[0x1E] = 0;
        panelMenuState[0x1F] = 0;
        panelMenuState[0x20] = 0;
        panelMenuState[0x21] = 0;
        panelMenuState[0x22] = 0;
        panelMenuState[0x23] = 0;
        retractMenuPathSprites();
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[0] = panelOrder0;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[1] = panelOrder1;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[2] = panelOrder2;
        ((Ovl2Dd *)panelMenuState)->buttonRowOrder[3] = panelOrder3;
        ((Ovl2Dd *)panelMenuState)->buttonLines[0] = panelLines0;
        ((Ovl2Dd *)panelMenuState)->buttonLines[1] = panelLines1;
        ((Ovl2Dd *)panelMenuState)->buttonLines[2] = panelLines2;
        ((Ovl2Dd *)panelMenuState)->pageReloadPending = 0;
        ((Ovl2Dd *)panelMenuState)->buttonLines[3] = panelLines3;
        if (((Ovl2Dd *)panelMenuState)->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x1BC / 4])[((Ovl2Dd *)panelMenuState)->controlPage]);
        }
        resetControlMenuPage0();
        resetControlMenuPage1();
        resetControlMenuPage2();
        resetControlMenuPage3();
        OVL2_GS->f50 = 0;
        OVL2_GS->menuPhase = 1;
    }
}

void initMenuBank5(void)
{
    Ovl2Gs *g = OVL2_GS;
    g->menuChoice = 0;
    g->f50 = 0;
    OVL2_GS->menuPhase = 1;
}

void handleMenuBank5Cancel(void)
{
    char *a;

    a = *(char **)&gameDisplayState;
    if ((((Ovl2Ctx *)a)->pressed & 0x20) && !(((Ovl2Ctx *)a)->held & 0x5F)) {
        (*(char **)&menuGraphics)[0x7C] = 0;
        (*(char **)&menuGraphics)[0x7D] = 0;
        (*(char **)&menuGraphics)[0x7E] = 4;
    }
}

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

void initMenuGrid(void)
{
    int i, k;
    volatile int *p;
    POLY_FT4 *q;

    p = menuGridState;
    for (i = 0; i < 0x20; i++) {
        p[0x3C] = 0;
        p[0x1C] = 0;
        p++;
    }
    ((MenuTimer *)menuGridState)->timer = 0;
    ((MenuTimer *)menuGridState)->mode = 0;
    MENU_SELECTION_BYTES[2] = 0;
    for (k = 0; k < 2; k++) {
        q = ((MenuTimer *)menuGridState)->cells[k];
        for (i = 0; i < 273; i++, q++) {
            setPolyFT4(q);
            setSemiTrans(q, 1);
            q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
            q->u0 = 0xF0; q->v0 = 0x7E;
            q->u1 = 0xF8; q->v1 = 0x7E;
            q->u2 = 0xF0; q->v2 = 0x8A;
            q->u3 = 0xF8; q->v3 = 0x8A;
            q->tpage = 0x47;
            q->clut = 0x2D8;
        }
        q = &((MenuTimer *)menuGridState)->cursor[k];
        setPolyFT4(q);
        setSemiTrans(q, 0);
        q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
        q->u0 = 0xD4; q->v0 = 0x1B;
        q->u1 = 0xE0; q->v1 = 0x1B;
        q->u2 = 0xD4; q->v2 = 0x2F;
        q->u3 = 0xE0; q->v3 = 0x2F;
        q->tpage = 7;
        q->clut = 0x358;
    }
}

int getCurrentMenuOrderingTable(void) {
    return menuGraphics[2];
}

void setDrawScriptBank(s32 **scripts, int unused, int idx)
{
    OVL2_GS->scripts[idx & 0xFF] = scripts;
}


void allocateMenuGrid(void)
{
    int i, j, k;
    MenuGridPrefix *q;
    Ovl2Dc4 *g;

    menuGridState = (int *)allocResidentBytes(sizeof(MenuTimer));
    for (i = 0; i < 3; i++) {
        OVL2_DC0->entries[i] = (MenuGridEntry *)allocResidentBytes(0xD8);
        OVL2_DC0->f2C[i] = (void *)allocResidentBytes(0x48);
        q = OVL2_DC0;
        for (j = 0; j < 0x12; j++) {
            q->entries[i][j].f0 = 0;
            q->entries[i][j].f2 = 0;
        }
    }
    for (k = 0; k < 2; k++) {
        OVL2_DC0->f14[k] = (void *)allocResidentBytes(0x40);
    }
    OVL2_DC0->scrollTick = 0;
    g = OVL2_DC4;
    g->f184[0].x = 0x30;
    g->f184[0].y = 0x83;
    g->f184[1].x = 0x56;
    g->f184[1].y = 0x58;
    g->f184[2].x = 0x7C;
    g->f184[2].y = 0x83;
    g->f184[3].x = 0xA2;
    g->f184[3].y = 0x58;
    for (j = 0; j < 4; j++) {
        g->pointerAngles[j] = 0xE00;
        g->pointerAngularSpeeds[j] = 0;
    }
    OVL2_DC0->segment = &OVL2_DC0->initial;
    OVL2_DC0->segment->orderingTableIndex = 1;
    OVL2_DC0->segment->transformIndex = 0;
    OVL2_DC0->ramps[0] = (s16 *)allocResidentBytes(0x20);
    OVL2_DC0->ramps[2] = (s16 *)allocResidentBytes(0x20);
    OVL2_DC0->ramps[1] = (s16 *)allocResidentBytes(0x20);
    q = OVL2_DC0;
    for (j = 0; j < 16; j++) {
        q->ramps[0][j] = 0;
        q->ramps[2][j] = 0;
        q->ramps[1][j] = 0;
    }
    OVL2_DC0->selection = (MenuDrawSelection *)allocResidentBytes(sizeof(MenuDrawSelection));
    for (j = 0; j < (int)sizeof(MenuDrawSelection); j++)
        ((u8 *)OVL2_DC0->selection)[j] = 0;
    initMenuGrid();
    OVL2_DC0->f1C = 0;
}

void setDrawSlotMotion(int a, int b, int c, short d, short e, short f)
{
    Ovl2Gs *gs = OVL2_GS;

    gs->records[a][b].phase = c;
    gs->records[a][b].offsetX = d;
    gs->records[a][b].offsetY = e;
    gs->records[a][b].velocity = f;
}

void initDrawSlotMotion(int a, unsigned int b)
{
    short x, y, z, w;

    switch (b) {
    case 0:
        z = 0; x = 0x37; w = z; y = 0xA;
        break;
    case 1:
        z = -0x149; x = 0; w = x; y = 0x19;
        break;
    case 5:
        z = 0; x = -0x1F8; w = z; y = 0x1F;
        break;
    case 8:
    case 13:
        z = 0x145; x = 0; w = x; y = -0x19;
        break;
    case 15:
        z = 0; x = 0x200; w = z; y = -0x1F;
        break;
    case 18:
    default:
        z = 0; x = z; w = z; y = z;
        break;
    }

    setDrawSlotMotion(a, b, w, z, x, y);
    OVL2_GS->f1A4 = 0;
}

void resetDrawSlotOffset(int a0, int a1)
{
    setDrawSlotMotion(a0, a1, 1, 0, 0, 0);
}

void reverseDrawSlotMotion(int a, int b)
{
    MenuDrawMotion *base = OVL2_GS->records[a];
    short e = base[b].offsetY;
    short f = -base[b].velocity;

    setDrawSlotMotion(a, b, 2, base[b].offsetX, e, f);
}

int getDrawSlotPhase(int a, int b)
{
    return OVL2_GS->records[a][b].phase;
}

void setDrawSlotOffset(int a0, int a1, short a2, short a3)
{
    setDrawSlotMotion(a0, a1, 1, a2, a3, 0);
}

int getDrawSlotOffset(int a, int b, unsigned short *out)
{
    Ovl2Gs *gs = OVL2_GS;

    out[0] = gs->records[a][b].offsetX;
    out[1] = gs->records[a][b].offsetY;
    return 1;
}

void setActiveDrawSlotMask(int bank, int mask)
{
    OVL2_GS->activeSlots[bank] = mask;
}

void setMenuRamp(int idx, int state, int value, int limit)
{
    /* The grid's pointer slots are volatile, the halfwords are ordinary data. */
    s16 *volatile *row;

    row = &OVL2_DC0->ramps[2];
    (*row)[idx] = state;
    if (limit >= 0) {
        row = &OVL2_DC0->ramps[1];
        (*row)[idx] = limit;
    }
    if (value >= 0) {
        row = &OVL2_DC0->ramps[0];
        (*row)[idx] = value;
    }
}

int getDrawSelectionByte(int idx) {
    return ((u8 *)OVL2_DC0->selection)[idx];
}

int getMenuRampState(int idx)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    return grid->ramps[2][idx];
}

int getMenuRampValue(int idx)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    return grid->ramps[0][idx];
}

void stepMenuRamps(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (OVL2_DC0->ramps[2][i] == 1) {
            if (OVL2_DC0->ramps[0][i] < OVL2_DC0->ramps[1][i]) {
                OVL2_DC0->ramps[0][i]++;
            } else {
                OVL2_DC0->ramps[2][i] = 2;
            }
        }

        if (OVL2_DC0->ramps[2][i] == 3) {
            if (OVL2_DC0->ramps[0][i] > 0) {
                OVL2_DC0->ramps[0][i]--;
            } else {
                OVL2_DC0->ramps[2][i] = 0;
            }
        }
    }
}

void setDrawSelectionByte(int a0, int a1)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    ((u8 *)grid->selection)[a0] = a1;
}
#undef OVL2_DC0

void clearDrawSelectionBytes(void)
{
    int i;

    for (i = 0; i < 0x40; i++)
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[i] = 0;
}

int passSegmentUnchanged(void) { return 1; }

int expandSegmentWidthThenHeight(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t, *u;
    Ovl2Cur *pt;
    int h, f, d;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->w0 = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->w4 = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h < (short)v.firstPhaseEnd) {
        pt->rect.x = t->transformX + (pt->rect.x - t->transformX) * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        u = (MenuDrawSegment *)p[0xF];
        d = pt->rect.y - u->transformY;
        pt->rect.y = u->transformY + d / abs(d);
        pt->rect.w = pt->rect.w * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        pt->rect.h = 2;
        return 1;
    }
    if (h < (short)v.secondPhaseEnd) {
        pt->rect.y = t->transformY + (pt->rect.y - t->transformY) * (h - (short)v.firstPhaseEnd) / ((short)v.secondPhaseEnd - (short)v.firstPhaseEnd);
        pt->rect.h = pt->rect.h * (h - (short)v.firstPhaseEnd) / ((short)v.secondPhaseEnd - (short)v.firstPhaseEnd);
        return 1;
    }
    return 1;
}

int isSegmentRampComplete(void) {
    MenuGridPrefix *p = (MenuGridPrefix *)menuGridState;
    int x = p->segment->rampIndex;
    short *t = p->ramps[2];
    int v = t[x];
    return ((v ^ 2) == 0);
}

int expandSegmentWidth(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->w0 = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->w4 = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h >= (short)v.firstPhaseEnd) {
        return 1;
    }
    pt->rect.x = t->transformX + (pt->rect.x - t->transformX) * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
    pt->rect.w = pt->rect.w * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
    return 1;
}

int offsetSegmentLinear(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->w0 = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->w4 = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h < (short)v.firstPhaseEnd) {
        pt->rect.x += t->transformX * ((short)v.firstPhaseEnd - h) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        pt->rect.y += ((MenuDrawSegment *)p[0xF])->transformY * ((short)v.firstPhaseEnd - h) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        return 1;
    }
    return 1;
}

int offsetSegmentQuadratic(void)
{
    volatile int *p;
    union { MenuDrawPhases phases; Ovl2CurW words; } v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f, remaining, span;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    v.words.w0 = (unsigned short)s->firstPhaseStart | ((u32)s->firstPhaseEnd << 16);
    v.words.w4 = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.phases.firstPhaseStart) {
        return 0;
    }
    if (h < v.phases.firstPhaseEnd) {
        remaining = v.phases.firstPhaseEnd - h;
        span = v.phases.firstPhaseEnd - v.phases.firstPhaseStart;
        remaining *= remaining;
        span *= span;
        pt->rect.x += t->transformX * remaining / span;
        pt->rect.y += ((MenuDrawSegment *)p[0xF])->transformY * remaining / span;
        return 1;
    }
    return 1;
}

void *emitDrawScriptTile(void *command, u_long *ot, MenuDrawMotion *record)
{
    TILE *q;
    Ovl2PrimSrcG *r = command;
    int t;
    volatile int *p;

    command = r + 1;
    if (r->selectionIndex != 0 && r->selectionValue != ((u8 *)menuGridState[0x17])[r->selectionIndex]) {
        return command;
    }
    q = (TILE *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->w0 = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->w4 = (unsigned short)r->x1 | ((u32)r->y1 << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    *(int *)&q->x0 = ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF) | ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16);
    *(int *)&q->w = (unsigned short)drawScriptCursor->rect.w | ((u32)drawScriptCursor->rect.h << 16);
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 3);
    *(int *)&q->r0 = t;
    setcode(q, 0x60);
    setSemiTrans(q, r->abe);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x03000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *emitDrawScriptSprite(void *command, u_long *ot, MenuDrawMotion *record)
{
    SPRT *q;
    Ovl2SprSrcG *r = command;
    int t;
    volatile int *p;

    command = r + 1;
    if (r->selectionIndex != 0 && r->selectionValue != ((u8 *)menuGridState[0x17])[r->selectionIndex]) {
        return command;
    }
    q = (SPRT *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->w0 = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->w4 = (unsigned short)r->w | ((u32)r->h << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    *(int *)&q->x0 = ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF) | ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16);
    *(int *)&q->w = (((u32)r->w << 2) & 0xFFFF) | ((u32)r->h << 16);
    *(int *)&q->u0 = ((u32)(r->textureX % 64) << 2) | ((u32)(r->textureY % 256) << 8)
        | (((u32)r->clutY << 6 | ((r->clutX >> 4) & 0x3F)) << 16);
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 4);
    *(int *)&q->r0 = t;
    setcode(q, 0x64);
    setSemiTrans(q, r->abe);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x04000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *emitDrawModeCommand(void *command, u_long *ot, MenuDrawMotion *record)
{
    DR_MODE *prim;
    int page;
    unsigned x;
    int bits;
    unsigned short *q;
    volatile int *ctx;

    prim = (DR_MODE *)menuGridState[1];
    menuGridState[1] = (int)(prim + 1);
    q = command;
    command = (char *)command + 12;
    bits = (((unsigned char *)q)[7] & 3) << 5;
    page = q[1];
    x = q[0];
    bits |= (short)(((page & 0x100) << 16) >> 20);
    bits |= (x & 0x3FF) >> 6;
    page = bits | ((short)(page & 0x200) << 2);
    SetDrawMode(prim, 0, 0, page, 0);
    ctx = menuGridState;
    addPrim(&ot[((MenuDrawSegment *)ctx[15])->orderingTableIndex], prim);
    return command;
}

/* Source record for the scaled textured quad built by emitDrawScriptScaledQuad (0x20 bytes). */
typedef struct {
    short x0, y0;
    u8 r, g, b, abe;
    u16 clutX;
    short clutY, texX, texY;
    short w, h;
    short drawWidth, drawHeight;
    short slot, selection;
    char pad1C[2];
    u8 textureMode;
    u8 f1F;
} Ovl2SprSrcF;

#if defined(__clang__)
_Static_assert(sizeof(Ovl2SprSrcF) == 0x20, "scaled quad operand");
_Static_assert(__builtin_offsetof(Ovl2SprSrcF, textureMode) == 0x1E, "texture mode");
#endif

void *emitDrawScriptScaledQuad(void *command, u_long *ot, MenuDrawMotion *record)
{
    POLY_FT4 *q;
    Ovl2SprSrcF *r = command;
    short abe, opaque;
    int dx, span;
    short semi;
    int scale;
    int t;
    short u;
    short v;
    short w;
    short h;
    volatile int *p;

    command = r + 1;
    if (r->slot != 0 && r->selection != ((u8 *)menuGridState[0x17])[r->slot]) {
        return command;
    }

    q = (POLY_FT4 *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    opaque = 255;
    abe = 0;
    semi = r->abe != opaque;
    if (r->abe != opaque)
        abe = r->abe;
    ((Ovl2CurW *)drawScriptCursor)->w0 = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->w4 = (unsigned short)r->drawWidth | ((u32)r->drawHeight << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }

    /* Only modes 0 and 1 set the scale. Other modes retain the caller's
       s2, which holds the script bank in runDrawScript. */
    if (r->textureMode == 0) {
        scale = 4;
    } else if (r->textureMode == 1) {
        scale = 2;
    }
    if (r->drawWidth < 0) {
        u = (short)(r->texX % 64) * scale - 1;
    } else {
        u = (short)(r->texX % 64) * scale;
    }
    if (r->drawHeight < 0) {
        v = r->texY % 256 - 1;
    } else {
        v = r->texY % 256;
    }
    span = r->w * scale;
    dx = r->drawWidth;
    w = (dx == span) ? dx : span - 1;
    if (r->drawHeight == r->h) {
        h = r->h;
    } else {
        h = r->h - 1;
    }
    if (u + w == 0x100) {
        w--;
    }
    if (v + h == 0x100) {
        h--;
    }

    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 9);
    *(int *)&q->r0 = t;
    setcode(q, 0x2C);
    setSemiTrans(q, semi);
    *(int *)&q->u0 = u | ((u32)v << 8) | (((u32)r->clutY << 6 | ((r->clutX >> 4) & 0x3F)) << 16);
    *(int *)&q->u1 = (u + w) | ((u32)v << 8)
        | (((r->textureMode & 3) << 7 | (abe & 3) << 5
            | (short)(r->texY & 0x100) >> 4 | (r->texX & 0x3FF) >> 6
            | (short)(r->texY & 0x200) << 2) << 16);
    *(int *)&q->u2 = u | ((u32)(v + h) << 8);
    *(int *)&q->u3 = (u + w) | ((u32)(v + h) << 8);

    *(int *)&q->x0 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16) | ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF);
    *(int *)&q->x1 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16) | ((drawScriptCursor->rect.x + record->offsetX + drawScriptCursor->rect.w) & 0xFFFF);
    *(int *)&q->x2 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY + drawScriptCursor->rect.h) << 16) | ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF);
    *(int *)&q->x3 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY + drawScriptCursor->rect.h) << 16) | ((drawScriptCursor->rect.x + record->offsetX + drawScriptCursor->rect.w) & 0xFFFF);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x09000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *skipDrawScriptOperand16(void *command, u_long *ot, MenuDrawMotion *record)
{
    int pad[6]; /* FAKE(pad): frame size; no instruction touches it */
    (void)pad; /* FAKE(expr): the cast uses the local so it is kept */
    return (char *)command + 16;
}

void *selectDrawScriptSegment(void *command, u_long *ot, MenuDrawMotion *record)
{
    MenuDrawSegment *segment = command;

    ((MenuGridPrefix *)menuGridState)->segment = segment;
    return segment + 1;
}

void *emitDrawScriptLine(void *command, u_long *ot, MenuDrawMotion *record)
{
    LINE_F2 *q;
    Ovl2PrimSrcG *r = command;
    int t;

    command = r + 1;
    if (r->selectionIndex != 0 && r->selectionValue != ((u8 *)menuGridState[0x17])[r->selectionIndex]) {
        return command;
    }
    q = (LINE_F2 *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->w0 = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->w4 = (unsigned short)r->x1 | ((u32)r->y1 << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    q->x0 = drawScriptCursor->line.x0 + record->offsetX;
    q->y0 = drawScriptCursor->line.y0 + (s16)record->offsetY;
    q->x1 = drawScriptCursor->line.x1 + record->offsetX;
    q->y1 = drawScriptCursor->line.y1 + (s16)record->offsetY;
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 3);
    *(int *)&q->r0 = t;
    setcode(q, 0x40);
    setSemiTrans(q, r->abe);
    addPrim(&ot[((MenuDrawSegment *)menuGridState[0xF])->orderingTableIndex], q);
    return command;
}

void drawBank0Slot0MotionNoOp(int unused) {
}

int stepDrawSlot1HorizontalMotion(int a)
{
    MenuDrawMotion *r;
    MenuDrawMotion *r2;
    int t;
    int *base = menuGraphics;

    r = (MenuDrawMotion *)(a * 12 + base[0x16C / 4]);
    switch (r->phase) {
    case 0:
        t = base[0x1A4 / 4];
        if (t > 0) {
            if (t < 0x1B) {
                r->offsetX += r->velocity;
                r2 = (MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]);
                if ((short)r2->velocity > 0)
                    r2->velocity -= 1;
            } else if (t < 0x1D) {
                r->offsetX += 3;
            } else if (t < 0x1F) {
                if (t == 0x1D)
                    playGameSample(0x5C);
                ((MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]))->offsetX -= 1;
            } else {
                r->velocity = 0;
                ((MenuDrawMotion *)(a * 12 + base[0x16C / 4]))->phase = 1;
            }
        }
        break;
    case 1:
        break;
    case 2:
        r->offsetX -= r->velocity;
        r2 = (MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]);
        if (r2->offsetX >= -0x13F)
            r2->velocity += 2;
        else
            r2->phase = 3;
        break;
    }
}

/* PROTO: the result register stays live for delay slots. Callers ignore it. */
int stepMenuRecord5(int a)
{
    MenuDrawMotion *r;
    int t;
    Ovl2Gs *base = OVL2_GS;

    r = (MenuDrawMotion *)(a * sizeof(*r) + (unsigned long)base->records[0]);
    switch (r->phase) {
    case 0:
        if (base->f1A4 == 0x2B)
            playGameSample(0x5C);
        base = OVL2_GS;
        t = base->f1A4;
        if (t < 0x1F) {
            base->records[0][a].offsetY += base->records[0][a].velocity;
            if ((short)base->records[0][a].velocity > 0)
                base->records[0][a].velocity -= 1;
        } else if (t < 0x21) {
            base->records[0][a].offsetY += 8;
        } else if (t < 0x23) {
            base->records[0][a].offsetY -= 4;
        } else {
            base->records[0][a].phase = 1;
            *(short *)&base->records[0][7].velocity = -0x2C;
        }
        if (OVL2_GS->f1A4 == 0x21)
            playGameSample(0x5C);
        OVL2_GS->f1A4++;
        break;
    case 1:
        t = base->f1A4;
        if (t < 0x190)
            base->f1A4 = t + 1;
        break;
    case 2:
        r->offsetY += r->velocity;
        if ((short)base->records[0][a].offsetY >= -0x1DF)
            base->records[0][a].velocity -= 2;
        else
            base->records[0][a].phase = 3;
        if (OVL2_GS->f1A4 > 0)
            OVL2_GS->f1A4--;
        break;
    }
}

void stepDrawSlot7VerticalMotion(int a)
{
    MenuDrawMotion *r;
    MenuDrawMotion *r2;
    MenuDrawMotion *r3;
    int t;
    int *base = menuGraphics;


    r = (MenuDrawMotion *)(a * 12 + base[0x16C / 4]);
    switch (r->phase) {
    case 0:
        t = OVL2_GS->records[0][5].phase;
        if (t == 1) {
            r->offsetY += r->velocity;
            r2 = (MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]);
            if ((short)r2->offsetY < 0)
                r2->offsetY = 0;
            r3 = (MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]);
            if ((short)r3->velocity < 0)
                r3->velocity += 2;
            else
                r3->phase = t;
        }
        break;
    case 1:
        if ((short)r->offsetY < 0)
            r->offsetY = 0;
        break;
    case 2:
        r->offsetY += r->velocity;
        r2 = (MenuDrawMotion *)(a * 12 + menuGraphics[0x16C / 4]);
        if ((short)r2->offsetY < 0x1E0)
            r2->velocity += 4;
        else
            r2->phase = 3;
        break;
    }
}

#define REC_E08D4(a, b) ((MenuDrawMotion *)((a) * 12 + (b)[0x16C / 4]))
#define PAD_HELD_E08D4 (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG_E08D4 (*(u32 *)(gameDisplayState + 0x12C))

/* PROTO: no return statement; the result register is live at the end, which keeps the branch delay slots empty. */
int stepBank0DrawSlotMotion(int a)
{
    switch (a) {
    case 0:
        drawBank0Slot0MotionNoOp(a);
        break;
    case 1:
        stepDrawSlot1HorizontalMotion(a);
        break;
    case 5:
        stepMenuRecord5(a);
        break;
    case 11: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        MenuDrawMotion *r3;
        int *base = menuGraphics;

        r = REC_E08D4(a, base);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = REC_E08D4(a, base);
            if ((short)r->velocity < 0)
                r->velocity += 1;
            r3 = REC_E08D4(a, menuGraphics);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            REC_E08D4(a, base)->velocity += 1;
            r2 = REC_E08D4(a, base);
            if ((short)r2->velocity >= 0x1A)
                r2->phase = 3;
            break;
        }
        break;
    }
    case 12: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        MenuDrawMotion *r3;
        MenuDrawMotion *r4;
        MenuDrawMotion *r5;
        int *base = menuGraphics;

        r = REC_E08D4(a, base);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = REC_E08D4(a, base);
            if ((short)r->velocity > 0)
                r->velocity -= 1;
            r3 = REC_E08D4(a, menuGraphics);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            if ((PAD_HELD_E08D4 & 8) && (PAD_TRIG_E08D4 & 8)) {
                r4 = REC_E08D4(a, menuGraphics);
                r4->velocity = -r4->velocity;
                REC_E08D4(a, menuGraphics)->phase = 2;
            }
            if ((PAD_HELD_E08D4 & 4) && (PAD_TRIG_E08D4 & 4)) {
                r5 = REC_E08D4(a, menuGraphics);
                r5->velocity = -r5->velocity;
                REC_E08D4(a, menuGraphics)->phase = 2;
            }
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            REC_E08D4(a, base)->velocity -= 1;
            r2 = REC_E08D4(a, base);
            if ((short)r2->velocity < -0x18)
                r2->phase = 3;
            break;
        }
        break;
    }
    case 13: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        MenuDrawMotion *r3;
        int *base = menuGraphics;

        r = REC_E08D4(a, base);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = REC_E08D4(a, base);
            if ((short)r->velocity < 0)
                r->velocity += 1;
            r3 = REC_E08D4(a, menuGraphics);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            REC_E08D4(a, base)->velocity += 1;
            break;
        }
        break;
    }
    case 14: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        int *base = menuGraphics;

        r = REC_E08D4(a, base);
        switch (r->phase) {
        case 0:
            r->offsetY += r->velocity;
            r2 = REC_E08D4(a, base);
            if ((short)r2->velocity > 0)
                r2->velocity -= 1;
            else
                r2->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetY += r->velocity;
            r2 = REC_E08D4(a, base);
            if ((short)r2->velocity >= -0x18)
                r2->velocity -= 1;
            else
                r2->phase = 3;
            break;
        }
        break;
    }
    case 7:
        stepDrawSlot7VerticalMotion(a);
        break;
    case 15: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        int t;
        int *base = menuGraphics;

        r = REC_E08D4(a, base);
        switch (r->phase) {
        case 0:
            t = base[0x1A4 / 4];
            if (t < 0x21) {
                r->offsetY += r->velocity;
                r2 = REC_E08D4(a, base);
                if ((short)r2->velocity < 0)
                    r2->velocity += 1;
            } else if (t < 0x24) {
                r->offsetY -= 8;
            } else if (t < 0x26) {
                if (t == 0x24)
                    playGameSample(0x5C);
                REC_E08D4(a, menuGraphics)->offsetY += 4;
            } else {
                r->phase = 1;
            }
            menuGraphics[0x1A4 / 4]++;
            break;
        case 1:
            break;
        case 2:
            r->offsetY += r->velocity;
            r2 = REC_E08D4(a, base);
            if ((short)r2->offsetY < 0x1E0)
                r2->velocity += 2;
            else
                r2->phase = 3;
            if (menuGraphics[0x1A4 / 4] > 0)
                menuGraphics[0x1A4 / 4]--;
            break;
        }
        break;
    }
    }
}

void drawMenuLine(int x0, int y0, int x1, int y1)
{
    Ovl2Gs *g = OVL2_GS;
    LINE_F2 *p = (LINE_F2 *)g->packetCursor;
    unsigned *ot = (unsigned *)(g->activeOrderingTable + 0x20);
    volatile int *c;

    g->packetCursor = (int)(p + 1);
    setlen(p, 3);
    p->code = 0x40;
    p->r0 = 0x60;
    p->g0 = 0x60;
    p->b0 = 0x60;
    c = menuGridState;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    addPrim(&ot[((short *)c[0xF])[7] + 1], p);
}

void drawMenuTile(int x, int y, int w, int h, u8 abe)
{
    TILE *p = (TILE *)OVL2_GS->packetCursor;
    u_long *ot;

    OVL2_GS->packetCursor = (int)(p + 1);
    ot = (u_long *)OVL2_GS->activeOrderingTable + 8;
    setTile(p);
    setSemiTrans(p, abe);
    p->r0 = 0x60;
    p->g0 = 0x60;
    p->b0 = 0x60;
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    addPrim(&ot[((s16 *)menuGridState[0xF])[7] + 1], p);
}

void emitMenuGridBlendMode(int abr)
{
    int *base;
    int *tbl;
    int *p;
    int *q;
    int z;

    tbl = (int *)menuGraphics[2];
    base = (int *)menuGridState;
    p = (int *)base[1];
    base[1] = (int)(p + 3);
    z = 0;
    SetDrawMode((DR_MODE *)p, z, z, (abr & 3) << 5, 0);
    q = (int *)menuGridState;
    addPrim(&tbl[((short *)q[15])[7]], p);
}

void drawScriptNoOp(void) {
}

void func_800E11EC(void) {
}

extern short menuGridSeeds[][2];

void seedMenuGrid(int mode, int timer)
{
    short *t;
    short (*list)[2] = menuGridSeeds;
    MenuTimer *c = (MenuTimer *)menuGridState;
    Ovl2Ctx *x = (Ovl2Ctx *)gameDisplayState;
    unsigned short u0, u1;

    c->mode = mode;
    c->timer = timer;
    t = list[x->missionSlot];
    u0 = t[0];
    u1 = t[1];
    /* Seed 59 has word and bit 48. The R3000 masks the bit to 16.
       Host builds must mask the shift count and retain the raw indices. */
    *(u32 *)((char *)c + (t[0] << 2) + 0xF0) |= 1u << t[1];
    c->word = u0;
    c->bit = u1;
}

#define MENU_GRID ((MenuTimer *)menuGridState)

/* PROTO: Idle states return zero. Active paths leave 1 or the selection
   pointer in v0. Both callers end here and return void. */
int updateMenuGridTimer(void)
{
    int t = MENU_GRID->mode;

    if (t == 0 || t == 2) return 0;

    if (t == 1) {
        if (MENU_GRID->timer < 0x78)
            MENU_GRID->timer = MENU_GRID->timer + 1;
        else {
            MENU_GRID->mode = 2;
            startMenuPathSprites();
        }
    }

    if (MENU_GRID->mode == 3) {
        if (MENU_GRID->timer > 0)
            MENU_GRID->timer = MENU_GRID->timer - 1;
        else
            MENU_GRID->mode = 0;
    }

    {
        MenuTimer *p = MENU_GRID;
        if (p->timer >= 0x1F)
            p->prefix.selection->f2 = 1;
        else
            p->prefix.selection->f2 = 0;
    }
}

int expandMenuGrid(void)
{
    int adjacentRow, more, row, col;
    unsigned current, above, below, source, bit;
    volatile int *block = menuGridState;
    volatile int *scratch, *active, *next;

    if (((MenuTimer *)block)->mode != 1)
        return 0;

    scratch = block + 0x1C;
    active = block + 0x3C;
    row = 0;
    adjacentRow = 0; /* FAKE(var): separate neighbour index advances before the scratch cursors */
    next = block + 0x1D;
    /* The two edge neighbours are read and written back unchanged. */
    for (; row < 32; row++, adjacentRow++, scratch++, active++) {
        source = *active;
        above = next[adjacentRow - 2];
        current = *scratch;
        below = next[adjacentRow];
        for (col = 0; col < 32; col++) {
            bit = 1u << col;
            if (source & bit) {
                if (col > 0)
                    current |= 1u << (col - 1);
                if (col < 31)
                    current |= 1u << (col + 1);
                if (row & 1) {
                    if (row < 31)
                        below |= bit;
                    if (row > 0) {
                        if (col == 0)
                            above |= 3;
                        else if (col == 31)
                            above |= 0xC0000000;
                        else
                            above |= (1u << (col - 1)) | bit | (1u << (col + 1));
                    }
                } else {
                    if (row < 31) {
                        if (col == 0)
                            below |= 3;
                        else if (col == 31)
                            below |= 0xC0000000;
                        else
                            below |= (1u << (col - 1)) | bit | (1u << (col + 1));
                    }
                    if (row > 0)
                        above |= 1u << col;
                }
            }
        }
        next[adjacentRow - 2] = above;
        *scratch = current;
        next[adjacentRow] = below;
    }
    scratch = menuGridState + 0x1C;
    active = menuGridState + 0x3C;
    row = 0;
    do {
        *active |= *scratch;
        *scratch = 0;
        row++;
        scratch++;
        active++;
    } while ((more = row < 32));
    return more;
}

extern unsigned int menuGridMasks[32];

void drawMenuGrid(void)
{
    Ovl2Gs *gs;
    POLY_FT4 *cursor, *cell;
    u_long *ot;
    unsigned int mask, active, bit;
    int brightness, i, j, timer;

    cursor = &MENU_GRID->cursor[OVL2_CX->displayBufferIndex];
    /* FAKE(expr): both Y offsets use a short cast to keep the row calculation separate. */
    setXYWH(cursor, (short)MENU_GRID->word * 5 + 150,
        (short)MENU_GRID->bit * 10 + (short)(((short)MENU_GRID->word + 1) % 2 * 5 + 190), 12, 20);
    brightness = abs(64 - OVL2_CX->vsyncTick % 128) * 2;
    cursor->r0 = brightness;
    cursor->g0 = brightness;
    cursor->b0 = brightness;
    gs = OVL2_GS;
    addPrim(&((u_long *)gs->activeOrderingTable)[((MenuGridPrefix *)menuGridState)->segment->orderingTableIndex], cursor);

    timer = MENU_GRID->timer;
    cell = MENU_GRID->cells[OVL2_CX->displayBufferIndex];
    ot = (u_long *)gs->activeOrderingTable + ((MenuGridPrefix *)menuGridState)->segment->orderingTableIndex;
    for (i = 0; i < 32; i++) {
        mask = menuGridMasks[i];
        active = MENU_GRID->active[i];
        for (j = 0; j < 32; j++) {
            bit = 1u << j;
            if ((mask & bit) && (active & bit)) {
                setXYWH(cell, i * 5 + 150, j * 10 + (short)((i + 1) % 2 * 5 + 190), 8, 12);
                if (timer > 30) {
                    brightness = 128 - ((timer - 30) * 128) / 90;
                    cell->r0 = brightness;
                    cell->g0 = brightness;
                    cell->b0 = brightness;
                }
                addPrim(ot, cell);
                cell++;
            }
        }
    }
}

#undef MENU_GRID

/* PROTO: keep the result register live for switch scheduling. The caller ignores it. */
int drawMenuChoiceFrame(void)
{
    int tick, i, h;

    tick = getMenuRampValue(2);

    switch (getMenuRampState(2)) {
    case 0:
        break;
    case 1:
    case 3:
        for (i = 0; i < 17 && i <= tick; i++) {
            h = (tick - i) * 7;
            if (h > 0x8C) {
                h = 0x8C;
            }
            drawMenuTile(0xA8, (s16)(0x102 + i * 9), (s16)h, 2, 0);
        }
        h = tick * 75 / 17;
        if (h > 0x4B) {
            h = 0x4B;
        }
        drawMenuTile(0xE8, 0xA0, (s16)h, 2, 0);
        for (i = 0; i < 16 && i <= tick; i++) {
            h = (tick - i) * 242 / 20;
            if (h > 0xF2) {
                h = 0xF2;
            }
            drawMenuLine((s16)(0xE8 + i * 5), 0xA0, (s16)(0xE8 + i * 5), (s16)(h + 0xA0));
        }
        h = tick * 144 / 17;
        if (h > 0x90) {
            h = 0x90;
        }
        drawMenuLine(0xA8, 0x102, 0xA8, (s16)(h + 0x102));
        break;
    case 2:
        for (i = 0; i < 17; i++) {
            drawMenuTile(0xA8, (s16)(0x102 + i * 9), 0x8C, 2, 0);
        }
        drawMenuTile(0xE8, 0xA0, 0x4B, 2, 0);
        for (i = 0; i < 16; i++) {
            drawMenuLine((s16)(0xE8 + i * 5), 0xA0, (s16)(0xE8 + i * 5), 0x192);
        }
        drawMenuLine(0xA8, 0x102, 0xA8, 0x192);
        break;
    }
}

void drawMenuChoicePointers(void)
{
    POLY_F4 *q;
    u_long *ot;
    int i;
    int a;
    int b;
    int bx;
    int by;
    int cx;
    int cy;

    ot = OVL2_DC4->activeOrderingTable;
    for (i = 0; i < 4; i++) {
        if (i == OVL2_DC4->menuChoice) {
            if ((unsigned short)OVL2_DC4->pointerAngularSpeeds[i] < 0x80) {
                OVL2_DC4->pointerAngularSpeeds[i]++;
            }
        } else {
            if (OVL2_DC4->pointerAngularSpeeds[i] > 0) {
                OVL2_DC4->pointerAngularSpeeds[i]--;
            }
            if (OVL2_DC4->pointerAngularSpeeds[i] == 5) {
                OVL2_DC4->pointerAngles[i] -= 0x20;
            }
            if (OVL2_DC4->pointerAngularSpeeds[i] < 5) {
                OVL2_DC4->pointerAngularSpeeds[i] = 0;
            }
        }
        OVL2_DC4->pointerAngles[i] += OVL2_DC4->pointerAngularSpeeds[i];
        q = (POLY_F4 *)menuGridState[1];
        menuGridState[1] = (int)(q + 1);
        setlen(q, 5);
        setcode(q, 0x28);
        q->r0 = 0;
        q->g0 = 0;
        q->b0 = 0;
        a = OVL2_DC4->pointerAngles[i];
        bx = OVL2_DC4->f184[i].x;
        by = OVL2_DC4->f184[i].y;
        b = a - 0x80;
        cx = OVL2_DC4->bank0MotionRecords[8];
        cy = OVL2_DC4->bank0MotionRecords[9];
        q->x0 = rcos(b) * 0x16 / 4096 + bx + cx;
        q->y0 = rsin(b) * 0x28 / 4096 + by + cy;
        a += 0x80;
        q->x1 = rcos(a) * 0x16 / 4096 + bx + cx;
        q->y1 = rsin(a) * 0x28 / 4096 + by + cy;
        q->x2 = rcos(b) * 0x12 / 4096 + bx + cx;
        q->y2 = rsin(b) * 0x1D / 4096 + by + cy;
        q->x3 = rcos(a) * 0x12 / 4096 + bx + cx;
        q->y3 = rsin(a) * 0x1D / 4096 + by + cy;
        addPrim(&ot[((short *)menuGridState[0xF])[7]], q);
    }
}

void func_800E1F04(void) {
}

void func_800E1F0C(void) {
}

void func_800E1F14(void) {
}

void func_800E1F1C(void) {
}

void func_800E1F24(void) {
}

void func_800E1F2C(void) {
}

void func_800E1F34(void) {
}

void func_800E1F3C(void) {
}

void func_800E1F44(void) {
}

void func_800E1F4C(void) {
}

void drawBank0Slot12NoOp(void) {
}

void func_800E1F5C(void) {
}

void func_800E1F64(void) {
}

void drawBank0Slot15NoOp(void) {
}

void func_800E1F74(void) {
}

void func_800E1F7C(void) {
}

void drawBank1Slot0NoOp(void) {
}

void drawBank1Slot4NoOp(void) {
}

const char accountSlotLevelLabel[] = "level";
const char accountSlotTimeLabel[] = "time";
const char accountSlotUnitLabel[] = "unit";
const char accountSlotControlLabel[] = "control";
const char accountSlotNoDataLabel[] = "no data";
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText59);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText58);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText57);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText56);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText55);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText54);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText53);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText52);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText51);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText50);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText48);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText47);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText46);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText45);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText44);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText43);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText42);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText41);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText40);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText39);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText38);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText37);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText36);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText35);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText34);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText33);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText32);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText31);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText30);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText29);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText28);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText27);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText26);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText25);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText24);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText23);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText22);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText21);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText20);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText19);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText18);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText17);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText16);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText15);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText14);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText13);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText12);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText11);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText10);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText09);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText08);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText07);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText06);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveMissionText00);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveFactionText00);

extern char *saveMissionLabel(int);
extern char *saveDifficultyLabel(int);
extern char *formatMenuSaveTime(int);
extern char *saveFactionLabel(int);
extern char *shortDifficultyLabel(int);

void drawAccountSaveSlotDetails(int a, int b)
{
    unsigned char s1;

    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    setOverlayTextColor(0x80, 0x80, 0x80);
    selectOverlayFont(3);
    s1 = b;
    if (isAccountSaveSlotOccupied(a & 0xFF, s1)) {
        setOverlayTextPosition(0x60, 0x11C);
        printOverlayQuadText(saveMissionLabel(s1));
        setOverlayTextPosition(0x60, 0x135);
        printOverlayQuadText(accountSlotLevelLabel);
        setOverlayTextPosition(0x8E, 0x135);
        printOverlayQuadText(saveDifficultyLabel(s1));
        setOverlayTextPosition(0x60, 0x145);
        printOverlayQuadText(accountSlotTimeLabel);
        setOverlayTextPosition(0x8E, 0x145);
        printOverlayQuadText(formatMenuSaveTime(s1));
        setOverlayTextPosition(0x60, 0x155);
        printOverlayQuadText(accountSlotUnitLabel);
        setOverlayTextPosition(0x8E, 0x155);
        printOverlayQuadText(saveFactionLabel(s1));
        setOverlayTextPosition(0x60, 0x165);
        printOverlayQuadText(accountSlotControlLabel);
        setOverlayTextPosition(0x8E, 0x165);
        printOverlayQuadText(shortDifficultyLabel(s1));
    } else {
        setOverlayTextPosition(0x8C, 0x141);
        printOverlayQuadText(accountSlotNoDataLabel);
    }
}

void drawMenuGridScanEffect(void)
{
    int i;
    int x;
    int r;
    MenuDrawMotion *rec;

    emitMenuGridBlendMode(0);
    drawMenuTile((short)((u16)OVL2_GS->records[0][1].offsetX + 0xE),
                  (short)(menuGridState[0x18] % 156 + (OVL2_GS->records[0][1].offsetY + 0xFC)),
                  0x80, 4, 1);
    emitMenuGridBlendMode(3);
    menuGridState[0x18] += 1;
    for (i = 0; i < 0x14; i++) {
        r = func_800ADD48();
        rec = OVL2_GS->records[0];
        x = (short)((u16)rec[1].offsetX + (unsigned)(r % 128 + 14));
        drawMenuTile(x, (short)(OVL2_GS->records[0][1].offsetY + func_800ADD48() % 156 + 0xFC), 1, 2, 1);
    }
    emitMenuGridBlendMode(2);
    expandMenuGrid();
    drawMenuGrid();
    updateMenuGridTimer();
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GameDisplayState, input.flags) == 0x120, "pad effect flags");
_Static_assert(__builtin_offsetof(GameDisplayState, f39C) == 0x39C, "input panel setting");
_Static_assert(__builtin_offsetof(GameDisplayState, f95A) == 0x95A, "radar map setting");
_Static_assert(__builtin_offsetof(MenuDrawSelection, view.options.highlight) == 0x32, "option highlight");
_Static_assert(__builtin_offsetof(MenuDrawSelection, view.options.row) == 0x37, "option row");
_Static_assert(sizeof(MenuDrawSelection) == 0x40, "draw selection bytes");
_Static_assert(__builtin_offsetof(Ovl2Gs, f1A4) == 0x1A4, "shared motion counter");
_Static_assert(__builtin_offsetof(Ovl2Gs, scripts) == 0x160, "script banks");
_Static_assert(__builtin_offsetof(Ovl2Gs, records) == 0x16C, "slot records");
_Static_assert(__builtin_offsetof(Ovl2Gs, activeSlots) == 0x178, "active masks");
_Static_assert(sizeof(MenuDrawMotion) == 12, "slot stride");
_Static_assert(__builtin_offsetof(MenuDrawMotion, offsetX) == 4, "slot x");
_Static_assert(__builtin_offsetof(MenuDrawMotion, offsetY) == 6, "slot y");
_Static_assert(__builtin_offsetof(MenuGridPrefix, segment) == 0x3C, "current segment");
_Static_assert(sizeof(MenuDrawSegment) == 16, "segment operand");
_Static_assert(sizeof(Ovl2PrimSrcG) == 20, "tile and line operand");
_Static_assert(sizeof(Ovl2SprSrcG) == 28, "sprite operand");
#endif

/* Command handlers advance past their own variable-length operands. */
typedef void *(*Ovl2CommandHandler)(void *, u_long *, MenuDrawMotion *);
Ovl2CommandHandler ovl2Commands[7] = {
    emitDrawScriptTile, emitDrawScriptSprite, emitDrawModeCommand, emitDrawScriptScaledQuad,
    skipDrawScriptOperand16, selectDrawScriptSegment, emitDrawScriptLine
};

extern void (**ovl2Completions[])(void);

void runDrawScript(int slot, int bank)
{
    int *pc = OVL2_GS->scripts[bank][slot];
    u_long *ot = (u_long *)OVL2_GS->activeOrderingTable;

    if (bank == 0)
        stepBank0DrawSlotMotion(slot);
    while (*pc != -1) {
        pc = ovl2Commands[*pc](pc + 1, ot, &OVL2_GS->records[bank][slot]);
    }
    ovl2Completions[bank][slot]();
}

void runActiveDrawScripts(void)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x20; j++) {
            u32 v = OVL2_GS->activeSlots[i];
            u32 m = 1u << j;
            if ((v & m) != 0) {
                runDrawScript(j, i);
            }
        }
    }
}

int emitMenuDrawScripts(int cursor)
{
    int *q;
    int *p = (int *)cursor;

    drawScriptCursor = (Ovl2Cur *)0x1F800000;
    VSync(1);
    *(int *)((char *)menuGridState + 4) = (int)p + 0xC;
    SetDrawMode((DR_MODE *)p, 0, 0, 0, 0);
    addPrim((int *)menuGraphics[2], p);
    runActiveDrawScripts();
    q = *(int **)((char *)menuGridState + 4);
    *(int *)((char *)menuGridState + 4) = (int)q + 0xC;
    SetDrawMode((DR_MODE *)q, 0, 0, 0, 0);
    addPrim((int *)menuGraphics[2], q);
    stepMenuRamps();
    return *(int *)((char *)menuGridState + 4);
}

int resetMenuCardPorts(void)
{
    OVL2_DF0->pollingEnabled = 1;
    OVL2_DF0->pollStep[0] = 1;
    OVL2_DF0->statusReady[0] = 0;
    OVL2_DF0->fileOpenSucceeded[0] = 0;
    OVL2_DF0->loadResult[0] = 0;
    OVL2_DF0->pollRetryCount[0] = 0;
    OVL2_DF0->pollStep[1] = 1;
    OVL2_DF0->statusReady[1] = 0;
    OVL2_DF0->fileOpenSucceeded[1] = 0;
    OVL2_DF0->loadResult[1] = 0;
    OVL2_DF0->pollRetryCount[1] = 0;
    OVL2_DF0->pollingPort = 0;
    return 1;
}

int stopMenuCardPollingAndCheckIdle(void)
{
    MenuCardState *p = OVL2_DF0;

    p->pollingEnabled = 0;
    if (p->pollStep[0])
        return 0;
    return p->pollStep[1] == 0;
}

int getMenuCardPortStatus(s32 i)
{
    if (menuCardState->statusReady[i] == 0) {
        if (menuCardState->infoOrClearResult[i] != 2) {
            return 0;
        }
        return 6;
    }
    switch (menuCardState->infoOrClearResult[i]) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
        switch (menuCardState->loadResult[i]) {
        case 0:
            if (menuCardState->fileOpenSucceeded[i] == 1) {
                return 5;
            }
            if (menuCardState->fileOpenSucceeded[i] == 0) {
                return 4;
            }
            /* fallthrough */
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        break;
    }
    return -1;
}

int pollMenuCardEvent(int index, int value)
{
    if (TestEvent(OVL2_DF0->events[0]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(OVL2_DF0->events[1]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(OVL2_DF0->events[2]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 2;
    }
    if (TestEvent(OVL2_DF0->events[3]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 3;
    }
    return -1;
}

void drainMenuCardEvents(void)
{
    TestEvent(OVL2_DF0->events[0]);
    TestEvent(OVL2_DF0->events[1]);
    TestEvent(OVL2_DF0->events[2]);
    TestEvent(OVL2_DF0->events[3]);
}

void drainMenuCardClearEvents(void)
{
    TestEvent(OVL2_DF0->events[4]);
    TestEvent(OVL2_DF0->events[5]);
    TestEvent(OVL2_DF0->events[6]);
    TestEvent(OVL2_DF0->events[7]);
}

int pollMenuCardClearEvent(int index, int value)
{
    if (TestEvent(OVL2_DF0->events[4]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(OVL2_DF0->events[5]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(OVL2_DF0->events[6]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 2;
    }
    if (TestEvent(OVL2_DF0->events[7]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 3;
    }
    return -1;
}

int getMenuVSyncTick(void) {
    return OVL2_CX->vsyncTick;
}

void copyMenuWorkingAccountNameToPlayer(void)
{
    strcpy(((GameDisplayState *)gameDisplayState)->playerName, (char *)OVL2_DF0->workingAccount + 8);
}

void copyPlayerNameToMenuWorkingAccount(void)
{
    strcpy((char *)OVL2_DF0->workingAccount + 8, ((GameDisplayState *)gameDisplayState)->playerName);
}

void packAccountRecord(void)
{
    Ovl2McFull *m;
    MenuRecordBlock *r;
    Ovl2RecSlot *d;
    int i;
    int j;
    int o;
    u8 *p;

    m = (Ovl2McFull *)OVL2_DF0->workingAccount;
    r = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    m->saveId = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId;
    for (j = 0; j < 6; j++) {
        d = &m->packedPadProfiles[j];
        for (i = 0xB; i < 0x1F; i++) {
            d->buttons[i - 0xB] = *(short *)(gameDisplayState + (j * 0x5C + i * 2) + 0x15C);
        }
        o = j * 0x5C;
        d->options = *(Ovl2SlotTail *)(gameDisplayState + o + 0x19C);
        d->flags = ((GameDisplayState *)gameDisplayState)->profiles[j].flags;
        if (((int *)gameDisplayState)[0x48] & 4) {
            m->f464 = 0;
        } else {
            m->f464 = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        m->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++) {
            m->stageEntryBits[i] |= (r->stageEntryFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 2; i++) {
        m->stageOptionBits[i] = 0;
        for (j = 0; j < 8; j++) {
            m->stageOptionBits[i] |= (r->stageOptionFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 0x3C; i++) {
        m->bestFrames0[i] = r->bestFrames[0][i];
        m->bestFrames1[i] = r->bestFrames[1][i];
        m->bestFrames2[i] = r->bestFrames[2][i];
        m->bestFrames3[i] = r->bestFrames[3][i];
    }
    for (i = 0; i < 0x1E; i++) {
        m->packedBestRank0[i] = (r->bestRank[0][i * 2] & 0xF) | ((r->bestRank[0][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank1[i] = (r->bestRank[1][i * 2] & 0xF) | ((r->bestRank[1][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank2[i] = (r->bestRank[2][i * 2] & 0xF) | ((r->bestRank[2][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank3[i] = (r->bestRank[3][i * 2] & 0xF) | ((r->bestRank[3][i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 0x14; i++) {
        m->f27A[i] = 0;
        for (j = 0; j < 4; j++) {
            m->f27A[i] |= (r->detailStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    for (i = 0; i < 0x2D; i++) {
        m->packedPictureStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            m->packedPictureStatus[i] |= (r->pictureStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    m->screenX = displayControl->screenX;
    m->screenY = displayControl->screenY;
    m->voiceVolume = gameDisplayState[0x398];
    m->cdVolume = gameDisplayState[0x399];
    m->audioFlags = gameDisplayState[0x39A];
    m->totalDebriefEvents = r->totalDebriefEvents;
    m->f2C2 = r->totalCrashes;
    m->selectedSaveSlot = r->selectedSaveSlot;
    m->optionBits = 0;
    if (gameDisplayState[0x39C] & 1) {
        m->optionBits = 1;
    }
    if (((int *)gameDisplayState)[0x48] & 1) {
        m->optionBits |= 2;
    }
    if (((int *)gameDisplayState)[0x48] & 2) {
        m->optionBits |= 4;
    }
    if (gameDisplayState[0x95A] == 1) {
        m->optionBits |= 8;
    }
    j = 0x10;
    p = (u8 *)m + j;
    for (; j >= 0; j--) {
        p[0x46C] = 0;
        p--;
    }
}

const char saveRecordDataFormat[] = "pNetMcrd->my_data : %8x\n";


void packSaveRecord(void)
{
    MenuRecordBlock *src;
    McSaveRecord *dst;
    int i, j;
    u_long tail;

    dst = OVL2_DF0->workingSave;
    src = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    printf(saveRecordDataFormat, (u32)dst);
    dst->frames = src->totalMissionFrames;
    dst->missionSlot = (u8)gameDisplayState[0x38C];
    dst->difficulty = (u8)gameDisplayState[0x394];
    for (i = 0; i < 0x3C; i++) {
        dst->lastFrames[i] = src->lastFrames[i];
        dst->lastDebriefEventCount[i] = *(u8 *)&src->lastDebriefEventCount[i];
        dst->fD6[i] = *(u8 *)&src->missionCrashes[i];
        dst->stageEntryId = (u8)gameDisplayState[0x38E];
        dst->gunId = (u8)gameDisplayState[0x3A9];
        dst->primaryWeaponId = (u8)gameDisplayState[0x3AA];
        dst->alternateWeaponId = (u8)gameDisplayState[0x3AB];
    }
    for (i = 0, j = 1; i < 0x1E; j += 2, i++) {
        u8 hi = src->lastRank[j];
        u8 lo = src->lastRank[i * 2];
        dst->packedLastRank[i] = (lo & 0xF) | ((hi & 0xF) << 4);
    }
    i = 99;
    /* Clear the last 100 bytes of the record in reverse order. */
    tail = (u_long)dst + i;
    do {
        *(u8 *)(tail + 0x11C) = 0;
        tail--;
    } while (--i >= 0);
}

typedef struct { int a, b, c, d; } Ovl2Q16;

void copyAccountToWorkingAccount(int a)
{
    Ovl2Q16 *src = (Ovl2Q16 *)OVL2_DF0->accounts[a];
    Ovl2Q16 *dst = (Ovl2Q16 *)OVL2_DF0->workingAccount;
    Ovl2Q16 *end = src + 0x48;

    do {
        *dst++ = *src++;
    } while (src != end);
}

void unpackAccountRecord(u8 *out)
{
    Ovl2McFull *m;
    MenuRecordBlock *r;
    Ovl2RecSlot *d;
    int i;
    int j;
    int o;

    m = (Ovl2McFull *)OVL2_DF0->workingAccount;
    r = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    *out = m->selectedSaveSlot;
    strcpy(((GameDisplayState *)gameDisplayState)->playerName, (char *)OVL2_DF0->workingAccount + 8);
    ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId = ((Ovl2McFull *)OVL2_DF0->workingAccount)->saveId;
    for (i = 0; i < 0x3C; i++) {
        r->bestFrames[0][i] = m->bestFrames0[i];
        r->bestFrames[1][i] = m->bestFrames1[i];
        r->bestFrames[2][i] = m->bestFrames2[i];
        r->bestFrames[3][i] = m->bestFrames3[i];
    }
    for (i = 0; i < 0x1E; i++) {
        for (j = 0; j < 2; j++) {
            r->bestRank[0][i * 2 + j] = (m->packedBestRank0[i] >> (j * 4)) & 0xF;
            r->bestRank[1][i * 2 + j] = (m->packedBestRank1[i] >> (j * 4)) & 0xF;
            r->bestRank[2][i * 2 + j] = (m->packedBestRank2[i] >> (j * 4)) & 0xF;
            r->bestRank[3][i * 2 + j] = (m->packedBestRank3[i] >> (j * 4)) & 0xF;
        }
    }
    r->totalDebriefEvents = m->totalDebriefEvents;
    r->totalCrashes = m->f2C2;
    r->selectedSaveSlot = m->selectedSaveSlot;
    for (j = 0; j < 6; j++) {
        d = &m->packedPadProfiles[j];
        for (i = 0xB; i < 0x1F; i++) {
            ((Ovl2CxSlotAt *)(gameDisplayState + (j * 0x5C + i * 2)))->buttons[0] = d->buttons[i - 0xB];
        }
        o = j * 0x5C;
        ((Ovl2CxSlotAt *)(gameDisplayState + o))->options = d->options;
        ((Ovl2CxSlotAt *)(gameDisplayState + o))->flags = d->flags;
    }
    if (m->f464 == 0) {
        ((int *)gameDisplayState)[0x48] |= 4;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~4;
    }
    displayControl->screenX = ((Ovl2McFull *)OVL2_DF0->workingAccount)->screenX;
    displayControl->screenY = ((Ovl2McFull *)OVL2_DF0->workingAccount)->screenY;
    gameDisplayState[0x398] = m->voiceVolume;
    gameDisplayState[0x399] = m->cdVolume;
    gameDisplayState[0x39A] = m->audioFlags;
    if (gameDisplayState[0x39A] & 1) {
        setStreamMono(1);
    } else {
        setStreamMono(0);
    }
    applyStreamMix();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            r->stageEntryFlags[i * 8 + j] = (m->stageEntryBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            r->stageOptionFlags[i * 8 + j] = (m->stageOptionBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 0x14; i++) {
        for (j = 0; j < 4; j++) {
            r->detailStatus[i * 4 + j] = (m->f27A[i] >> (j * 2)) & 3;
        }
    }
    for (i = 0; i < 0x2D; i++) {
        for (j = 0; j < 4; j++) {
            r->pictureStatus[i * 4 + j] = (m->packedPictureStatus[i] >> (j * 2)) & 3;
        }
    }
    if (m->optionBits & 1) {
        gameDisplayState[0x39C] |= 1;
    } else {
        gameDisplayState[0x39C] &= 0xFE;
    }
    if (m->optionBits & 2) {
        ((int *)gameDisplayState)[0x48] |= 1;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~1;
    }
    if (m->optionBits & 4) {
        ((int *)gameDisplayState)[0x48] |= 2;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~2;
    }
    if (m->optionBits & 8) {
        gameDisplayState[0x95A] = 1;
    } else {
        gameDisplayState[0x95A] = 0;
    }
    displayControl->requestFlags |= 2;
}

void clearMenuOccupiedAccountMask(void)
{
    OVL2_DF0->accountIndex->fields.occupied = 0;
}

void setAccountNameAndClearSaveMask(int a)
{
    if (a == -1) {
        OVL2_DF0->workingAccount->saveMask = 0;
        strcpy((char *)OVL2_DF0->workingAccount + 8, ((GameDisplayState *)gameDisplayState)->playerName);
    } else if (a < 3) {
        OVL2_DF0->accounts[a]->saveMask = 0;
        strcpy((char *)OVL2_DF0->accounts[a] + 8, ((GameDisplayState *)gameDisplayState)->playerName);
    }
}

void unpackSaveRecord(unsigned char a0)
{
    int i;
    int j;
    McSaveRecord *src;
    MenuRecordBlock *q;

    src = OVL2_DF0->saveRecords[a0];
    q = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    q->selectedSaveSlot = a0;
    q->totalMissionFrames = src->frames;
    ((GameDisplayState *)gameDisplayState)->missionSlot = src->missionSlot;
    ((GameDisplayState *)gameDisplayState)->difficulty = src->difficulty;
    for (i = 0; i < 0x3C; i++) {
        q->lastFrames[i] = src->lastFrames[i];
        /* This first pass spans f7C and part of f9A. The next loop unpacks f7C. */
        q->lastRank[i] = ((u8 *)src + i)[0x7C];
        q->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        q->missionCrashes[i] = src->fD6[i];
        ((GameDisplayState *)gameDisplayState)->stageEntryId = src->stageEntryId;
        ((GameDisplayState *)gameDisplayState)->gunId = src->gunId;
        ((GameDisplayState *)gameDisplayState)->primaryWeaponId = src->primaryWeaponId;
        ((GameDisplayState *)gameDisplayState)->alternateWeaponId = src->alternateWeaponId;
    }
    for (i = 0, j = 1; i < 0x1E; i++) {
        q->lastRank[i * 2] = src->packedLastRank[i] & 0xF;
        q->lastRank[j] = src->packedLastRank[i] >> 4;
        j += 2;
    }
}

void allocateMenuCardBuffers(void)
{
    int i;
    int t;

    OVL2_DF0 = (MenuCardState *)allocResidentBytes(0x360);
    OVL2_DF0->accountIndex = (McAccountIndex *)allocResidentBytes(sizeof(McAccountIndex));
    for (i = 0; i < 4; i++) {
        if (i < 3)
            OVL2_DF0->accounts[i] = (Ovl2McRec *)allocResidentBytes(0x480);
        else
            OVL2_DF0->workingAccount = (Ovl2McRec *)allocResidentBytes(0x480);
    }
    for (i = 0; i < 7; i++) {
        t = (int)allocResidentBytes(0x180);
        if (i < 6)
            OVL2_DF0->saveRecords[i] = (McSaveRecord *)t;
        else
            OVL2_DF0->workingSave = (McSaveRecord *)t;
    }
}

void buildCardHeader(s32 **icons, s32 *extra)
{
    s32 *tab[4];
    s32 n;
    s32 i;
    s32 j;

    cardHeader = (CardHeader *)allocResidentBytes(sizeof(CardHeader));
    strcpy((char *)cardHeader, "SC");
    cardHeader->iconMode = 0x13;
    cardHeader->blocks = 2;
    strcpy(cardHeader->title, "\203G\201[\203X\203R\203\223\203o\203b\203g\202R\201@\203G\203\214\203N\203g\203\215\203X\203t\203B\203A");
    for (j = 2; j >= 0; j--) {
        cardHeader->f44[j] = 0;
    }
    cardHeader->f50 = 1;
    strcpy(cardHeader->marker, "CRD0");
    cardHeader->marker[4] = 0;
    cardHeader->f57 = 0;
    cardHeader->f58 = 0;
    cardHeader->f5C = 0;
    n = copyOffsetListPointers(icons, tab);
    cardHeader->iconMode = n + 0x10;
    /* Copy the shared palette, then one 128-byte image per icon frame. */
    for (j = 0; j < 8; j++) {
        *(s32 *)((u8 *)cardHeader + (j * 4 + 0x60)) = tab[0][j + 5];
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 0x20; j++) {
            *(s32 *)((u8 *)cardHeader + i * 0x80 + (j * 4 + 0x80)) = tab[i][j + 0x10];
        }
    }
    for (i = 0; i < 0x20; i++) {
        cardHeader->extra[i] = extra[i];
    }
}

int initializeMenuAccountIndex(void)
{
    int i;

    OVL2_DF0->accountIndex->fields.tag = 0x990426;
    OVL2_DF0->accountIndex->fields.occupied = 0;
    OVL2_DF0->accountIndex->fields.unk09 = 0;
    for (i = 0; i < 0x70; i++) {
        OVL2_DF0->accountIndex->fields.unk10[i] = 0;
    }
    OVL2_DF0->accountIndex->fields.writeCount = 0;
}

int resetMenuAccountIndex(void)
{
    return initializeMenuAccountIndex();
}

/* The context's six 0x5C-byte blocks at 0x15C, as a slot array. */
typedef struct { short buttons[0x20]; Ovl2SlotTail options; int flags; } Ovl2CxSlot;
typedef struct { char pad0[0x15C]; Ovl2CxSlot profiles[6]; } Ovl2CxSlots;
#define CXS ((Ovl2CxSlots *)gameDisplayState)

/* Blank the four save records (accounts[0..2] and workingAccount): the name "Nemo", cleared
 * tables, the six slot blocks copied from the context, and the option bits. */
void initializeMenuAccountRecords(void)
{
    Ovl2McFull *m;
    Ovl2RecSlot *d;
    int n;
    int i;
    int j;
    u8 *p; /* walks back from the record's byte 0x10; f46C is at 0x46C of it */

    for (n = 0; n < 4; n++) {
        if (n < 3) {
            m = (Ovl2McFull *)OVL2_DF0->accounts[n];
        } else {
            m = (Ovl2McFull *)OVL2_DF0->workingAccount;
        }
        strcpy((char *)m + 8, "Nemo");
        m->selectedSaveSlot = 0;
        m->f16 = 0;
        for (i = 0; i < 0x3C; i++) {
            m->bestFrames3[i] = 0;
            m->bestFrames2[i] = 0;
            m->bestFrames1[i] = 0;
            m->bestFrames0[i] = 0;
            m->packedBestRank0[i] = 0;
            m->packedBestRank1[i] = 0;
            m->packedBestRank2[i] = 0;
            m->packedBestRank3[i] = 0;
        }
        m->totalDebriefEvents = 0;
        m->f2C2 = 0;
        for (i = 0; i < 6; i++) {
            d = &m->packedPadProfiles[i];
            for (j = 0; j < 0x14; j++) {
                d->buttons[j] = CXS->profiles[i].buttons[j + 0xB];
            }
            d->options = CXS->profiles[i].options;
            d->flags = CXS->profiles[i].flags;
        }
        m->audioFlags = 0;
        m->voiceVolume = 0xCC;
        m->cdVolume = 0xCC;
        m->screenY = 0;
        m->screenX = 0;
        m->f16 = 0;
        if (((int *)gameDisplayState)[0x48] & 4) {
            m->f464 = 0;
        } else {
            m->f464 = 1;
        }
        m->optionBits = 0;
        if (*(u8 *)(gameDisplayState + 0x39C) & 1) {
            m->optionBits = 1;
        }
        if (((int *)gameDisplayState)[0x48] & 1) {
            m->optionBits |= 2;
        }
        if (((int *)gameDisplayState)[0x48] & 2) {
            m->optionBits |= 4;
        }
        if (*(u8 *)(gameDisplayState + 0x95A) == 1) {
            m->optionBits |= 8;
        }
        for (i = 0x10, p = (u8 *)m + i; i >= 0; i--, p--) {
            p[0x46C] = 0;
        }
    }
}

void resetMenuAccountRecords(void) {
    initializeMenuAccountRecords();
}

void menuCardResetNoOp(void) {
}


void resetMenuCardState(void)
{
    MenuCardState *p;
    s16 i;

    OVL2_DF0->retryCount = 0;
    OVL2_DF0->retryCountInitialized = 0;
    OVL2_DF0->f35C = 0;
    initializeMenuAccountIndex();
    initializeMenuAccountRecords();
    menuCardResetNoOp();
    resetMenuCardPorts();
    OVL2_DF0->f320 = 0;
    OVL2_DF0->f4C = 0;
    OVL2_DF0->f4E = 0;
    OVL2_DF0->readSlot = 0;
    OVL2_DF0->f52 = 0;
    OVL2_DF0->transferPending = 0;
    OVL2_DF0->f334 = 0;
    strcpy(OVL2_DF0->f338, "empty account");
    strcpy(OVL2_DF0->saveFilePaths[0], "bu00:BISLPSP02020AC3ES");
    strcpy(OVL2_DF0->saveFilePaths[1], "bu10:BISLPSP02020AC3ES");
    p = OVL2_DF0;
    for (i = 0; i < 2; i++) {
        p->infoOrClearResult[i] = 2;
        p->loadResult[i] = 2;
    }
}

void openMenuCardEvents(void)
{
    EnterCriticalSection();
    OVL2_DF0->events[0] = OpenEvent(0xF4000001, 4, 0x2000, 0);
    OVL2_DF0->events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    OVL2_DF0->events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    OVL2_DF0->events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    OVL2_DF0->events[4] = OpenEvent(0xF0000011, 4, 0x2000, 0);
    OVL2_DF0->events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    OVL2_DF0->events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    EnableEvent(OVL2_DF0->events[0]);
    EnableEvent(OVL2_DF0->events[1]);
    EnableEvent(OVL2_DF0->events[2]);
    EnableEvent(OVL2_DF0->events[3]);
    EnableEvent(OVL2_DF0->events[4]);
    EnableEvent(OVL2_DF0->events[5]);
    EnableEvent(OVL2_DF0->events[6]);
    ExitCriticalSection();
}

void requestMenuCardPollingStop(void)
{
    OVL2_DF0->pollingEnabled = 0;
}

void initializeMenuCardState(void)
{
    allocateMenuCardBuffers();
    openMenuCardEvents();
    resetMenuCardState();
}

void closeMenuCardEventHandles(void)
{
    EnterCriticalSection();
    CloseEvent(OVL2_DF0->events[0]);
    CloseEvent(OVL2_DF0->events[1]);
    CloseEvent(OVL2_DF0->events[2]);
    CloseEvent(OVL2_DF0->events[3]);
    CloseEvent(OVL2_DF0->events[4]);
    CloseEvent(OVL2_DF0->events[5]);
    CloseEvent(OVL2_DF0->events[6]);
    ExitCriticalSection();
}

void func_800E4254(void) {
}

const char *saveSlotName(int a)
{
    if (a == 0) {
        return OVL2_DF0->workingAccount->name;
    }
    if (a >= 4) {
        return "";
    }
    return OVL2_DF0->accounts[a - 1]->name;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveDifficultyText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveDifficultyText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveDifficultyText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", saveDifficultyText00);

int isAccountSaveSlotOccupied(int idx, int sh)
{
    if (idx == -1) {
        return ((s16)OVL2_DF0->workingAccount->saveMask >> sh) & 1;
    }
    return ((s16)OVL2_DF0->accounts[idx]->saveMask >> sh) & 1;
}

short func_800E430C(void) {
    return *(short *)((int)OVL2_DF0 + 0x4E);
}

int isMenuAccountOccupied(int a0)
{
    if ((unsigned)a0 >= 3) {
        return -1;
    } else {
        char *q = (char *)OVL2_DF0->accountIndex;
        return (q[8] >> a0) & 1;
    }
}

extern char *saveDifficultyNames[];

char *saveDifficultyLabel(int a)
{
    return saveDifficultyNames[OVL2_DF0->saveRecords[a & 0xFF]->difficulty];
}

int workingSaveDifficulty(void)
{
    return OVL2_DF0->workingSave->difficulty;
}

static const char saveTimeFormat[] = "%3d:%2d:%2d";

extern char menuSaveTimeText[];

char *formatMenuSaveTime(int idx)
{
    int frames;
    int i;
    int hours;
    int minutes;
    char *buffer;
    const char *fmt;

    frames = OVL2_DF0->saveRecords[idx & 0xFF]->frames;
    /* PERFRAME(timer): At 30 frames per second the display stops at 999:59:59. */
    if (frames > 107999999)
        frames = 107999999;
    if (frames < 0)
        frames = 0;
    buffer = menuSaveTimeText;
    fmt = saveTimeFormat;
    hours = frames / 108000;
    minutes = frames / 1800;
    sprintf(buffer, fmt, hours, minutes - hours * 60,
                  frames / 30 - minutes * 60);
    for (i = 0; i < 12; i++) {
        if (menuSaveTimeText[i] == ' ')
            menuSaveTimeText[i] = '0';
    }
    return menuSaveTimeText;
}

extern char *saveMissionNames[];

char *saveMissionLabel(int a)
{
    return saveMissionNames[OVL2_DF0->saveRecords[a & 0xFF]->missionSlot];
}

extern char *saveFactionNames[];
extern unsigned char saveMissionFactions[];

char *saveFactionLabel(int a)
{
    McSaveRecord *r = OVL2_DF0->saveRecords[a & 0xFF];
    return saveFactionNames[saveMissionFactions[r->missionSlot]];
}

const char *emptyMenuText(void)
{
    return "";
}

int menuOccupiedAccountMask(void)
{
    return OVL2_DF0->accountIndex->fields.occupied;
}

int workingAccountSaveMask(void) {
    return (s16)OVL2_DF0->workingAccount->saveMask;
}

extern char *saveShortDifficultyNames[];

char *shortDifficultyLabel(int a)
{
    return saveShortDifficultyNames[((unsigned char *)OVL2_DF0->accounts[a])[0x464]];
}

int workingAccountAudioFlagsAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x45C;
}

int workingAccountVoiceVolumeAddress(void)
{
    return (int)OVL2_DF0->workingAccount + 0x45D;
}

int workingAccountCdVolumeAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x45E;
}

int workingAccountScreenXAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x460;
}

void setWorkingSaveDifficulty(char a0)
{
    OVL2_DF0->workingSave->difficulty = a0;
}

void setWorkingAccountAudioFlags(char value)
{
    char *p = (char *)OVL2_DF0->workingAccount;
    p[0x45C] = value;
}

void setWorkingAccountVoiceVolume(char val) {
    ((Ovl2McFull *)OVL2_DF0->workingAccount)->voiceVolume = val;
}

void setWorkingAccountCdVolume(char val)
{
    ((Ovl2McFull *)OVL2_DF0->workingAccount)->cdVolume = val;
}

int findCurrentPlayerAccount(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if ((OVL2_DF0->accountIndex->fields.occupied >> i) & 1) {
            if (strcmp(OVL2_DF0->accounts[i]->name, ((GameDisplayState *)gameDisplayState)->playerName) == 0) {
                if (OVL2_DF0->accounts[i]->saveId == ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId) {
                    return i;
                }
            }
        }
    }
    return -1;
}

int stepCardFormat(int a)
{
    int s;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    s = func_800AD808(a << 4);
    resetMenuCardPorts();
    if (s == 1) {
        return 1;
    }
    return -1;
}

int stepSaveFileCreation(int a)
{
    int fd;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    fd = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x20200);
    OVL2_DF0->fileDescriptor = fd;
    if (fd == -1) {
        close(-1);
        resetMenuCardPorts();
        return -1;
    }
    close(fd);
    resetMenuCardPorts();
    return 1;
}

void updateMenuCardPortPolling(void)
{
    int port;

    port = OVL2_DF0->pollingPort;
    switch (OVL2_DF0->pollStep[port]) {
    case 0:
        OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
        break;
    case 1:
        drainMenuCardEvents();
        _card_info(port << 4);
        OVL2_DF0->pollStep[port] = 2;
        OVL2_DF0->infoPollCountdown = 300;
        break;
    case 2:
        OVL2_DF0->pollEventResult[port] = pollMenuCardEvent(port, 3);
        if (OVL2_DF0->infoPollCountdown < 0)
            OVL2_DF0->pollStep[port] = 1;
        else
            OVL2_DF0->infoPollCountdown--;
        break;
    case 3:
        switch (OVL2_DF0->infoOrClearResult[port] = OVL2_DF0->pollEventResult[port]) {
        case 0:
            if (OVL2_DF0->statusReady[port] == 1) {
                if (OVL2_DF0->pollingEnabled != 0)
                    OVL2_DF0->pollStep[port] = 1;
                else
                    OVL2_DF0->pollStep[port] = 0;
                OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            } else {
                drainMenuCardClearEvents();
                _card_clear(port << 4);
                OVL2_DF0->pollStep[port] = 4;
            }
            break;
        case 2:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            if (OVL2_DF0->pollingEnabled != 0)
                OVL2_DF0->pollStep[port] = 1;
            else
                OVL2_DF0->pollStep[port] = 0;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            OVL2_DF0->fileOpenSucceeded[port] = 0;
            break;
        case 3:
            OVL2_DF0->infoOrClearResult[port] = 0;
            drainMenuCardClearEvents();
            _card_clear(port << 4);
            OVL2_DF0->pollStep[port] = 4;
            OVL2_DF0->statusReady[port] = 0;
            OVL2_DF0->pollRetryCount[port] = 0;
            break;
        case 1:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            if (OVL2_DF0->pollingEnabled == 1)
                OVL2_DF0->pollStep[port] = 1;
            else
                OVL2_DF0->pollStep[port] = 0;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        default:
            OVL2_DF0->statusReady[port] = 1;
            OVL2_DF0->pollStep[port] = 1;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        }
        break;
    case 4:
        do {
            OVL2_DF0->pollEventResult[port] = pollMenuCardClearEvent(port, 5);
        } while (OVL2_DF0->pollEventResult[port] == 0xFF);
        break;
    case 5:
        OVL2_DF0->infoOrClearResult[port] = OVL2_DF0->pollEventResult[port];
        drainMenuCardEvents();
        _card_load(port << 4);
        OVL2_DF0->pollStep[port] = 6;
        break;
    case 6:
        OVL2_DF0->pollEventResult[port] = pollMenuCardEvent(port, 7);
        break;
    case 7:
        OVL2_DF0->loadResult[port] = OVL2_DF0->pollEventResult[port];
        OVL2_DF0->statusReady[port] = 1;
        switch (OVL2_DF0->loadResult[port]) {
        case 0:
            OVL2_DF0->pollStep[port] = 8;
            break;
        case 1:
        case 2:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            OVL2_DF0->pollStep[port] = 1;
            break;
        case 3:
            OVL2_DF0->statusReady[port] = 1;
            OVL2_DF0->pollStep[port] = 1;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        }
        break;
    case 8:
        if ((OVL2_DF0->fileDescriptor = open(OVL2_DF0->saveFilePaths[port], 0x8001)) != -1)
            OVL2_DF0->fileOpenSucceeded[port] = 1;
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->pollStep[port] = 1;
        OVL2_DF0->statusReady[port] = 1;
        OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
        break;
    }
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", menuCardDirectoryPattern);

int scanMenuCardDirectory(int idx)
{
    char name[16];
    struct DIRENTRY ent;
    int n;

    if (stopMenuCardPollingAndCheckIdle() == 0)
        return -1;
    n = 0;
    sprintf(name, menuCardDirectoryPattern, (OVL2_DF0->freeBlocks[idx] = 0xF, idx));
    if (firstfile(name, &ent)) {
        do {
            strcpy(OVL2_DF0->directoryNames[idx][n], ent.name);
            OVL2_DF0->freeBlocks[idx] -= (ent.size + 0x1FFF) / 0x2000;
            n++;
        } while (nextfile(&ent));
    }
    OVL2_DF0->directoryEntryCount[idx] = n;
    resetMenuCardPorts();
    return (short)OVL2_DF0->freeBlocks[idx];
}

int stepAccountIndexRead(int a, int b)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, 0x280, 0);
        read(OVL2_DF0->fileDescriptor, OVL2_DF0->accountIndex, sizeof(McAccountIndex));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    seed = 0x41434533;
    q = OVL2_DF0->accountIndex->words;
    q++;
    n = 0x1E;
    do {
        seed ^= *q++;
    } while (--n >= 0);
    if (OVL2_DF0->accountIndex->fields.checksum != seed || OVL2_DF0->accountIndex->fields.tag != 0x990426) {
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return 2;
    }
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    OVL2_DF0->retryCountInitialized = 0;
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountReads(int a, int b)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if ((OVL2_DF0->accountIndex->fields.occupied >> OVL2_DF0->readSlot) & 1) {
        if (stopMenuCardPollingAndCheckIdle() == 0) {
            return 0;
        }
        if (OVL2_DF0->retryCountInitialized == 0) {
            OVL2_DF0->retryCountInitialized = 1;
            OVL2_DF0->retryCount = 0;
        }
        if (OVL2_DF0->transferPending == 0) {
            r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
            OVL2_DF0->fileDescriptor = r;
            if (r == -1) {
                if (OVL2_DF0->retryCount < 3) {
                    OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                    return 0;
                }
                resetMenuCardPorts();
                OVL2_DF0->retryCountInitialized = 0;
                OVL2_DF0->readSlot = 0;
                return -1;
            }
            func_800AF3E8(r, OVL2_DF0->readSlot * 0x480 + 0x300, 0);
            read(OVL2_DF0->fileDescriptor, OVL2_DF0->accounts[OVL2_DF0->readSlot], 0x480);
            OVL2_DF0->transferPending = 1;
        }
        s = pollMenuCardEvent(a, 0);
        if (s == -1) {
            return 0;
        }
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->transferPending = 0;
        if (s != 0) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return -1;
        }
        seed = 0x41434533;
        q = (int *)OVL2_DF0->accounts[OVL2_DF0->readSlot];
        q++;
        n = 0x11E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        if (OVL2_DF0->accounts[OVL2_DF0->readSlot]->checksum != seed) {
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return 2;
        }
    }
    if (OVL2_DF0->readSlot < 2) {
        OVL2_DF0->readSlot = OVL2_DF0->readSlot + 1;
        return 0;
    }
    OVL2_DF0->readSlot = 0;
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepSaveRecordReads(int a, int b, int c)
{
    int r, s, seed, n, u, t;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (((short)OVL2_DF0->accounts[b]->saveMask >> OVL2_DF0->readSlot) & 1) {
        if (stopMenuCardPollingAndCheckIdle() == 0) {
            return 0;
        }
        if (OVL2_DF0->retryCountInitialized == 0) {
            OVL2_DF0->retryCountInitialized = 1;
            OVL2_DF0->retryCount = 0;
        }
        if (OVL2_DF0->transferPending == 0) {
            r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8001);
            OVL2_DF0->fileDescriptor = r;
            if (r == -1) {
                if (OVL2_DF0->retryCount < 3) {
                    OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                    return 0;
                }
                OVL2_DF0->retryCountInitialized = 0;
                resetMenuCardPorts();
                OVL2_DF0->readSlot = 0;
                return -1;
            }
            u = OVL2_DF0->readSlot * 0x180;
            t = b * 0x900 + 0x1080;
            func_800AF3E8(r, u + t, 0);
            read(OVL2_DF0->fileDescriptor, OVL2_DF0->saveRecords[OVL2_DF0->readSlot], 0x180);
            OVL2_DF0->transferPending = 1;
        }
        s = pollMenuCardEvent(a, 0);
        if (s == -1) {
            return 0;
        }
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->transferPending = 0;
        if (s != 0) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            OVL2_DF0->retryCountInitialized = 0;
            resetMenuCardPorts();
            OVL2_DF0->readSlot = 0;
            return -1;
        }
        seed = 0x41434533;
        q = (int *)OVL2_DF0->saveRecords[OVL2_DF0->readSlot];
        q++;
        n = 0x5E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        if (OVL2_DF0->saveRecords[OVL2_DF0->readSlot]->checksum != seed) {
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            OVL2_DF0->readSlot = 0;
            return 2;
        }
    }
    if (OVL2_DF0->readSlot < 6) {
        OVL2_DF0->readSlot = OVL2_DF0->readSlot + 1;
        return 0;
    }
    if (c == 1) {
        resetMenuCardPorts();
    }
    OVL2_DF0->retryCountInitialized = 0;
    OVL2_DF0->readSlot = 0;
    return 1;
}

int stepSaveHeaderWrite(int a, int b)
{
    int r, s;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x8002);
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        write(r, cardHeader, sizeof(CardHeader));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    if (b == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountIndexWrite(int a, int b, int c)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        if (b >= 0) {
            OVL2_DF0->accountIndex->fields.occupied |= 1 << b;
            OVL2_DF0->accountIndex->fields.writeCount = OVL2_DF0->accountIndex->fields.writeCount + 1;
        } else {
            OVL2_DF0->accountIndex->fields.occupied = 0;
            OVL2_DF0->accountIndex->fields.writeCount = 0;
        }
        seed = 0x41434533;
        q = OVL2_DF0->accountIndex->words;
        q++;
        n = 0x1E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((OVL2_DF0->accountIndex->fields.checksum = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, 0x280, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->accountIndex, sizeof(McAccountIndex));
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return -1;
    }
    if (c == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepAccountWrite(int a, int b, int c, int d)
{
    int r, s, seed, n;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if ((unsigned int)c < 6) {
        OVL2_DF0->workingAccount->selectedSaveSlot = c;
        OVL2_DF0->workingAccount->saveMask = OVL2_DF0->accounts[b]->saveMask;
        OVL2_DF0->workingAccount->saveMask |= 1 << c;
    } else if (c == 6) {
        OVL2_DF0->workingAccount->selectedSaveSlot = 0;
        OVL2_DF0->workingAccount->saveMask = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        seed = 0x41434533;
        q = (int *)OVL2_DF0->workingAccount;
        q++;
        n = 0x11E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((*(int *)OVL2_DF0->workingAccount = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        func_800AF3E8(r, b * 0x480 + 0x300, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->workingAccount, 0x480);
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        OVL2_DF0->retryCountInitialized = 0;
        resetMenuCardPorts();
        return -1;
    }
    if (d == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

int stepSaveRecordWrite(int a, int b, int c, int d)
{
    int r, s, seed, n, t, u;
    int *q;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    if (OVL2_DF0->retryCountInitialized == 0) {
        OVL2_DF0->retryCountInitialized = 1;
        OVL2_DF0->retryCount = 0;
    }
    if (OVL2_DF0->transferPending == 0) {
        seed = 0x41434533;
        q = (int *)OVL2_DF0->workingSave;
        q++;
        n = 0x5E;
        do {
            seed ^= *q++;
        } while (--n >= 0);
        r = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), ((OVL2_DF0->workingSave->checksum = seed), 0x8002));
        OVL2_DF0->fileDescriptor = r;
        if (r == -1) {
            if (OVL2_DF0->retryCount < 3) {
                OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
                return 0;
            }
            resetMenuCardPorts();
            OVL2_DF0->retryCountInitialized = 0;
            return -1;
        }
        u = c * 0x180;
        t = b * 0x900 + 0x1080;
        func_800AF3E8(r, u + t, 0);
        write(OVL2_DF0->fileDescriptor, OVL2_DF0->workingSave, 0x180);
        OVL2_DF0->transferPending = 1;
    }
    s = pollMenuCardEvent(a, 0);
    if (s == -1) {
        return 0;
    }
    close(OVL2_DF0->fileDescriptor);
    OVL2_DF0->transferPending = 0;
    if (s != 0) {
        if (OVL2_DF0->retryCount < 3) {
            OVL2_DF0->retryCount = OVL2_DF0->retryCount + 1;
            return 0;
        }
        resetMenuCardPorts();
        OVL2_DF0->retryCountInitialized = 0;
        return -1;
    }
    if (d == 1) {
        resetMenuCardPorts();
    }
    return 1;
}

void setActiveAccountName(const char *arg)
{
    char *p;

    p = (char *)OVL2_DF0->workingAccount;
    strcpy(p + 8, arg);
}

const RECT viewerCaptureRect = {0, 0, 320, 480};

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800D2568", viewerCapturePath);

extern char viewerCapturePath[];

typedef struct {
    u32 magic, mode, blockSize, origin, dimensions;
} CaptureHeader;

void writeViewerTimCapture(void)
{
    CaptureHeader *header = (CaptureHeader *)0x80200000;
    RECT s;
    int id;

    s = viewerCaptureRect;
    header->magic = 0x10;
    header->mode = 2;
    header->blockSize = 0x2580C;
    header->origin = 0;
    header->dimensions = 0x1E00140;
    s.y = 0;
    StoreImage2(&s, (u_long *)0x80200014);
    id = open(viewerCapturePath, 0x202);
    write(id, header, 0x4B014);
    close(id);
}

typedef struct {
    u32 tag;
    u8 pad4[4];
    short x, y;
    u8 padC[4];
} Ovl2TrailRec;

typedef struct {
    u8 pad0[0x250];
    Ovl2TrailRec t[20];
} Ovl2TrailBlk;

void drawTwinOrbitTrails(short px, short py)
{
    Ovl2TrailBlk *b = (Ovl2TrailBlk *)OVL2_GS->f40;
    unsigned *ot = (unsigned *)OVL2_CX->f8;
    short i, j;
    Ovl2TrailRec *head;

    for (i = 0; i < 2; i++) {
        for (j = 9; j > 0; j--) {
            /* FAKE(expr): integer addition keeps the record offset before the base address. */
            Ovl2TrailRec *r = (Ovl2TrailRec *)(
                (i * 10 + j) * sizeof(*r) + (u32)b + sizeof(b->pad0));
            r->x = b->t[j - 1 + i * 10].x;
            r->y = b->t[j - 1 + i * 10].y;
            addPrim(ot, &b->t[i * 10 + j]);
        }
        if (i == 0) {
            head = &b->t[0];
            head->x = px + rsin(OVL2_GS->f50 << 6) / 600;
            head->y = py + rsin(OVL2_GS->f50 << 6) / 300 + rcos(OVL2_GS->f50 << 6) / 600;
        }
        if (i == 1) {
            head = &b->t[10];
            head->x = px + rsin((OVL2_GS->f50 << 6) + 0x400) / 600;
            head->y = py + (-rsin((OVL2_GS->f50 << 6) + 0x400) / 300)
                + rcos((OVL2_GS->f50 << 6) + 0x400) / 600;
        }
        addPrim(ot, &b->t[i * 10]);
    }
}

void beginStageHandoff(void)
{
    OVL2_CX->menuEntryMode = 1;
    setActiveDrawSlotMask(0, 0x1004001);
    OVL2_GS->menuStep = 1;
    setMenuTrailState(3);
    retractMenuPathSprites();
    playGameSample(0x68);
    if (OVL2_CX->menuModeFlags & 0x10) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x2E] = 0;
    } else {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x2E] = 1;
    }
}

void waitForStageHandoffTrail(void)
{
    int *p = (int *)gameDisplayState;

    if ((p[0x4B] & 0x10) && !(p[0x4A] & 0x2F)) {
        setMenuTrailState(0);
    }

    if (((MenuEffectState *)menuEffects)->ringState == 0) {
        setMenuRamp(1, 3, 0x1E, 0);
        setMenuRamp(0xF, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        OVL2_GS->menuStep++;
    }
}

void updateStageHandoffFade(void)
{
    int s0;
    int v;

    s0 = getMenuRampValue(1);
    if (getMenuRampState(1) == 0) {
        v = OVL2_CX->missionSlot;
        if (v == 0x10) {
            OVL2_CX->menuStreamIndex = 8;
            OVL2_CX->f3A0 = 2;
            OVL2_GS->f94 = 0x60000005;
        } else if (v == 0x25) {
            OVL2_CX->menuStreamIndex = 0x1A;
            OVL2_CX->missionSlot = 0x39;
            OVL2_CX->f3A0 = 2;
            OVL2_GS->f94 = 0x60000005;
        } else if (v == 0x2A) {
            OVL2_CX->missionSlot = 0x38;
            OVL2_GS->f94 = 0x60000002;
        } else {
            OVL2_GS->f94 = 0x60000002;
        }
    } else {
        displayControl->clearR = s0 * 143 / 30;
        displayControl->clearG = s0 * 135 / 30;
        displayControl->clearB = s0 * 83 / 30;
        displayControl->requestFlags |= 8;
    }
}

void requestSceneTwoOnConfirm(void)
{
    char *p = gameDisplayState;
    int *q;

    if (((Ovl2Ctx *)p)->pressed & 0x10)
    {
        if (!(((Ovl2Ctx *)p)->held & 0x2F))
        {
            q = menuGraphics;
            *(int *)(p + 0x3B0) = 2;
            q[0x25] = 0x60000002;
        }
    }
}

void armPictureListConfirm(void)
{
    OVL2_GS->menuStep = 1;
}

void enterPictureListOnConfirm(void)
{
    char *p = gameDisplayState;

    if (((Ovl2Ctx *)p)->pressed & 0x10)
    {
        if (!(((Ovl2Ctx *)p)->held & 0x2F))
        {
            OVL2_GS->viewerBank = 5;
            OVL2_GS->menuStep = 0;
        }
    }
}

void selectInitialViewerBank(void)
{
    OVL2_GS->menuChoice = 0;
    OVL2_GS->menuPhase = 1;
    switch (OVL2_CX->menuEntryMode) {
    case 0:
        OVL2_GS->viewerBank = 1;
        break;
    case 1:
        OVL2_GS->viewerBank = 5;
        break;
    case 2:
        if (OVL2_CX->menuModeFlags & 0x80) {
            OVL2_GS->viewerBank = 7;
        } else if (OVL2_CX->menuModeFlags & 0x40) {
            OVL2_GS->viewerBank = 5;
        } else {
            OVL2_GS->viewerBank = 7;
        }
        break;
    case 3:
        OVL2_GS->viewerBank = 8;
        break;
    default:
        OVL2_GS->viewerBank = 7;
        break;
    }
    if (OVL2_CX->menuModeFlags & 0x20) {
        OVL2_GS->viewerBank = 5;
        OVL2_GS->menuStep = 0;
    } else if (OVL2_CX->menuModeFlags & 8) {
        OVL2_GS->viewerBank = 6;
    } else if (OVL2_CX->missionSlot == 0x3B) {
        OVL2_GS->viewerBank = 8;
    }
    OVL2_GS->menuStep = 0;
}

void drawOverlayScene(void)
{
    Ovl2Cam *c;
    DRAWENV *env;
    u_long *p;
    u_long *q;
    int x, y, w, h, centerX;
    int drawX, drawY, restoreX, restoreY;
    Ovl2Cam *after;
    GameFrame *frame;

    updateCameraPose(stageScene->activeCamera);
    TransposeMatrix(&stageScene->cameraMatrix, &stageScene->viewMatrix);
    frame = &gameFrames[OVL2_CX->displayBufferIndex];
    env = frame->draw;
    x = env->ofs[0];
    y = env->ofs[1];
    w = env->clip.w;
    h = env->clip.h;

    c = stageScene;
    p = (u_long *)c->packetCursor;
    c->packetCursor += 12;
    c->drawX = x;
    c->drawY = y;
    centerX = x + (w >> 1);
    c->centerX = centerX;
    c->centerY = y + (h >> 1);
    drawX = c->drawX;
    drawY = c->drawY;
    p[2] = 0;
    p[1] = ((u32)drawY << 11) | drawX | 0xE5000000;
    addPrim((u_long *)c->activeOrderingTable + 1, p);

    /* Retail leaves the full center X in a3. The resident renderer
       treats it as a work pointer. See docs/runtime.md. */
    q = drawSceneObjects((s32)c->drawTablesPrefix, (u_long *)c->activeOrderingTable + 1, (u_long *)c->packetCursor, (s32 *)centerX);

    after = stageScene;
    restoreX = after->centerX;
    restoreY = after->centerY;
    after->packetCursor = (int)(q + 3);
    q[2] = 0;
    q[1] = ((u32)restoreY << 11) | restoreX | 0xE5000000;
    addPrim((u_long *)after->activeOrderingTable + 0xFFF, q);
}


void dispatchMenuViewerStep(void)
{
    Ovl2Gs *g = OVL2_GS;

    ((MenuAction const *)menuViewerBanks[g->viewerBank])[g->menuStep]();
}

int selectSaveMenuReturnPage(int a)
{
    switch (a) {
    case 0:
        return 0x12;
    case 1:
        return 0x11;
    case 2:
        OVL2_CX->reopenFlags &= ~1;
        OVL2_GS->f94 = 0x60000004;
        saveMenuState[2] = 1;
        return 0;
    case 3:
        OVL2_CX->menuEntryMode = a;
        OVL2_CX->menuModeFlags |= 0x10;
        saveMenuState[2] = 1;
        return 0x12;
    }
    return 0;
}

const char emptyCardLabel[] = "empty";

void drawAccountSlotNames(int a, int b)
{
    int mask;
    int one;

    mask = menuOccupiedAccountMask();
    one = 1;
    if (a == one) {
        mask &= ~(one << saveMenuState[5]);
    }
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    if (b == 0) {
        setOverlayTextPosition(0x51, 0xD6);
    } else if (b == one) {
        setOverlayTextPosition(0x38, 0xD6);
    }
    if (mask & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(1));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
    if (b == 0) {
        setOverlayTextPosition(0x51, 0x10B);
    } else if (b == 1) {
        setOverlayTextPosition(0x38, 0x10B);
    }
    if ((mask >> 1) & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(2));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
    if (b == 0) {
        setOverlayTextPosition(0x51, 0x140);
    } else if (b == 1) {
        setOverlayTextPosition(0x38, 0x140);
    }
    if ((mask >> 2) & 1) {
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText(saveSlotName(3));
    } else {
        setOverlayTextColor(0x40, 0x40, 0x40);
        printOverlayQuadText(emptyCardLabel);
    }
}

const char cardSlotNoDataLabel[] = "no data";
const char cardSlotLevelLabel[] = "level";
const char cardSlotTimeLabel[] = "time";
const char cardSlotUnitLabel[] = "unit";
const char cardSlotControlLabel[] = "control";


void drawSaveSlotDetails(u8 a, u8 b, int c)
{
    int mask;
    int one;

    mask = workingAccountSaveMask();
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    setOverlayTextColor(0x80, 0x80, 0x80);
    selectOverlayFont(3);
    one = 1;
    if (c != one && (mask & (one << a))) {
        setOverlayTextPosition(0x5E, 0x126);
        printOverlayQuadText(saveMissionLabel(a));
        setOverlayTextPosition(0x5E, 0x13D);
        printOverlayQuadText(cardSlotLevelLabel);
        setOverlayTextPosition(0x8C, 0x13D);
        printOverlayQuadText(saveDifficultyLabel(a));
        setOverlayTextPosition(0x5E, 0x14E);
        printOverlayQuadText(cardSlotTimeLabel);
        setOverlayTextPosition(0x8C, 0x14E);
        printOverlayQuadText(formatMenuSaveTime(a));
        setOverlayTextPosition(0x5E, 0x160);
        printOverlayQuadText(cardSlotUnitLabel);
        setOverlayTextPosition(0x8C, 0x161);
        printOverlayQuadText(saveFactionLabel(a));
        setOverlayTextPosition(0x5E, 0x171);
        printOverlayQuadText(cardSlotControlLabel);
        setOverlayTextPosition(0x8C, 0x171);
        printOverlayQuadText(shortDifficultyLabel(b));
    } else {
        setOverlayTextPosition(0x8C, 0x14B);
        printOverlayQuadText(cardSlotNoDataLabel);
    }
}

POLY_FT4 *queueCounterRotatingMenuQuads(short x, short y, u_long *ot, int a, POLY_FT4 *prim)
{
    POLY_FT4 *q;

    q = prim;
    prim++;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = 0x1F;
    q->clut = 0x298;
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    setUV4(q, 0x10, 0xF0, 0x17, 0xF0, 0x10, 0xFF, 0x17, 0xFF);
    q->x0 = x + (rcos(a) * -8 / 4096 + rsin(a) * -8 / 4096) / 2;
    q->y0 = y + (-rsin(a) * -8 / 4096 + rcos(a) * -8 / 4096);
    q->x1 = x + (rcos(a) * 8 / 4096 + rsin(a) * -8 / 4096) / 2;
    q->y1 = y + (-rsin(a) * 8 / 4096 + rcos(a) * -8 / 4096);
    q->x2 = x + (rcos(a) * -8 / 4096 + rsin(a) * 8 / 4096) / 2;
    q->y2 = y + (-rsin(a) * -8 / 4096 + rcos(a) * 8 / 4096);
    q->x3 = x + (rcos(a) * 8 / 4096 + rsin(a) * 8 / 4096) / 2;
    q->y3 = y + (-rsin(a) * 8 / 4096 + rcos(a) * 8 / 4096);
    addPrim(ot, q);
    q = prim;
    prim++;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = 0x1F;
    q->clut = 0x298;
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    setUV4(q, 0, 0xE4, 0xD, 0xE4, 0, 0xFF, 0xD, 0xFF);
    q->x0 = x + (rcos(-a) * -0xF / 4096 + rsin(-a) * -0xF / 4096) / 2;
    q->y0 = y + (-rsin(-a) * -0xF / 4096 + rcos(-a) * -0xF / 4096);
    q->x1 = x + (rcos(-a) * 0xF / 4096 + rsin(-a) * -0xF / 4096) / 2;
    q->y1 = y + (-rsin(-a) * 0xF / 4096 + rcos(-a) * -0xF / 4096);
    q->x2 = x + (rcos(-a) * -0xF / 4096 + rsin(-a) * 0xF / 4096) / 2;
    q->y2 = y + (-rsin(-a) * -0xF / 4096 + rcos(-a) * 0xF / 4096);
    q->x3 = x + (rcos(-a) * 0xF / 4096 + rsin(-a) * 0xF / 4096) / 2;
    q->y3 = y + (-rsin(-a) * 0xF / 4096 + rcos(-a) * 0xF / 4096);
    addPrim(ot, q);
    return prim;
}

void beginSaveMenuPrompt(void)
{
    setActiveDrawSlotMask(1, 0xC01);
    resetDrawSlotOffset(1, 0xB);
    resetDrawSlotOffset(1, 0);
    resetDrawSlotOffset(1, 0xA);
    setMenuRamp(1, 1, 0, 0x14);
    saveMenuState[3] = 0;
    saveMenuState[8] = 1;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[8] = 0;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x1E] = 0;
    saveMenuState[1] = saveMenuState[1] + 1;
}

void updateSaveMenuPrompt(void)
{
    int s0, s2;

    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x2B;
    s0 = getMenuRampState(1);
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            s2 = saveMenuState[3];
            if (s2 == 1) {
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x2F;
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = s2;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            if (saveMenuState[3] == 2) {
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0;
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->fE0);
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSaveCardScanWait(void)
{
    saveMenuState[8] = 1;
    setActiveDrawSlotMask(1, 0xC01);
    if (getMenuCardPortStatus(0) == 0 || getMenuCardPortStatus(1) == 0) {
        setMenuRamp(5, 1, 0, 0x14);
        saveMenuState[1] = saveMenuState[1] + 1;
    } else {
        saveMenuState[0] = 2;
    }
}

void waitForSaveCardStatuses(void)
{
    int s = getMenuRampState(5);

    if (getMenuCardPortStatus(0) != 0 && getMenuCardPortStatus(1) != 0) {
        if (s != 0) {
            if (s != 3) {
                setMenuRamp(5, 3, -1, -1);
            }
        } else {
            setMenuRamp(5, 0, 0, 0);
            saveMenuState[0] = 2;
            saveMenuState[1] = 0;
        }
    } else {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x2F;
    }
}

void beginSaveNoCardPrompt(void)
{
    int a;
    int b;
    unsigned char *p;
    char *q;

    a = getMenuCardPortStatus(0);
    b = getMenuCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(4, 1, 0, 0x14);
        q = *(char **)((char *)menuGridState + 0x5C);
        q[1] = 0x2C;
    } else {
        *(unsigned char *)saveMenuState = 3;
    }
}

void updateSaveNoCardPrompt(void)
{
    int s, r0, r1;

    s = getMenuRampState(4);
    r0 = getMenuCardPortStatus(0);
    r1 = getMenuCardPortStatus(1);
    if (!((r0 == 2 || r0 == 6) && (r1 == 2 || r1 == 6))) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 3;
        } else {
            if (saveMenuState[3] == 3) {
                saveMenuState[0] = 1;
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->fE0);
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSavePortSelection(void)
{
    int a;
    int b;
    unsigned char *p;

    saveMenuState[8] = 0;
    saveMenuState[9] = 0;
    a = getMenuCardPortStatus(0);
    b = getMenuCardPortStatus(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        saveMenuState[8] = 1;
    } else {
        setActiveDrawSlotMask(1, 0xC04);
        resetDrawSlotOffset(1, 2);
        setMenuRamp(1, 1, 0, 0x14);
        p = saveMenuState;
        p[1] = p[1] + 1;
        ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x2E;
    }
    if (a != 5) {
        if (b == 5) {
            saveMenuState[4] = 1;
        }
    }
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[0x1E] = 0;
}

/* PROTO: the page dispatcher ignores the result register, live across the final input check. */
int updateMenuPage3(void)
{
    int state = getMenuRampState(1);
    int old = SAVE_MENU->port;
    int first = getMenuCardPortStatus(0);
    int second = getMenuCardPortStatus(1);

    if (OVL2_CX->pressedOrRepeat & 3)
        SAVE_MENU->port ^= 1;
    if (first == 2 || first == 6)
        SAVE_MENU->port = 1;
    if (second == 2 || second == 6)
        SAVE_MENU->port = 0;
    if ((first == 2 || first == 6) && (second == 2 || second == 6)) {
        setMenuRamp(1, 0, 0, 0);
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        SAVE_MENU->page = 1;
        SAVE_MENU->step = 0;
        goto done; /* FAKE(goto): all page changes share the exit without setting a return value. */
    }
    if (first != 2 && first != 6) {
        if (SAVE_MENU->port == 0)
            MENU_SELECTION_BYTES[2] = 0;
        else
            MENU_SELECTION_BYTES[2] = 1;
    } else {
        MENU_SELECTION_BYTES[2] = 2;
    }
    if (second != 2 && second != 6) {
        if (SAVE_MENU->port == 1)
            MENU_SELECTION_BYTES[3] = 0;
        else
            MENU_SELECTION_BYTES[3] = 1;
    } else {
        MENU_SELECTION_BYTES[3] = 2;
    }
    if (((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) || state == 0) {
        if (state != 0 && state != 3) {
            setMenuRamp(1, 3, -1, -1);
            SAVE_MENU->pendingChoice = 1;
            playGameSample(0x3C);
        } else if (SAVE_MENU->pendingChoice == 1) {
            setMenuRamp(1, 0, 0, 0);
            SAVE_MENU->page = 5;
            SAVE_MENU->step = 0;
            goto done;
        }
    }
    if (((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) || state == 0) {
        if (state != 0 && state != 3) {
            setMenuRamp(1, 3, -1, -1);
            SAVE_MENU->pendingChoice = 2;
            playGameSample(0x3B);
        } else if (SAVE_MENU->pendingChoice == 2) {
            setMenuRamp(1, 0, 0, 0);
            SAVE_MENU->page = 0;
            SAVE_MENU->step = 0;
            goto done;
        }
    }
    if ((OVL2_CX->pressedOrRepeat & 3) && old != SAVE_MENU->port)
        playGameSample(0x3D);
done:
    ;
}

void checkSelectedCardAvailability(void)
{
    int r;
    unsigned char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);

    if (r == 2 || r == 6)
    {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setMenuRamp(4, 1, 0, 0x14);
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        p = (unsigned char *)menuGridState[0x5C / 4];
        p[1] = 0x2C;
    }
    else
    {
        saveMenuState[0] = 6;
    }

    resetMenuAccountIndex();
    resetMenuAccountRecords();
}

void updateSelectedCardUnavailablePrompt(void)
{
    int s, r0, r1;

    s = getMenuRampState(4);
    r0 = getMenuCardPortStatus(0);
    r1 = getMenuCardPortStatus(1);
    if (r0 == 0 || r1 == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 3;
        } else {
            if (saveMenuState[3] == 3) {
                saveMenuState[0] = 5;
                saveMenuState[1] = 0;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->fE0);
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

void beginSelectedCardWait(void)
{
    unsigned char *p;

    p = saveMenuState;
    p[1] = p[1] + 1;
    setMenuRamp(2, 1, 0, 20);
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x2F;
}

void waitForSelectedCardStatus(void)
{
    unsigned char **p = (unsigned char **)&saveMenuState;

    if (getMenuCardPortStatus((*p)[4])) {
        (*p)[0] = 6;
        (*p)[1] = 0;
    }
}

void checkSelectedCardError(void)
{
    if (getMenuCardPortStatus(saveMenuState[4]) == 1) {
        setActiveDrawSlotMask(1, 0xC01);
        resetDrawSlotOffset(1, 0);
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x31;
        saveMenuState[1] = saveMenuState[1] + 1;
    } else {
        saveMenuState[0] = 7;
    }
}

int handleSelectedCardErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x10) {
            if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
                saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
                saveMenuState[1] = 0;
            }
        }
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x20) {
            if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

void checkCardFormatRequired(void)
{
    unsigned char *p;
    int v;

    v = 8;
    if (getMenuCardPortStatus(saveMenuState[4]) == 3) {
        p = saveMenuState;
        p[1] = p[1] + 1;
        setActiveDrawSlotMask(1, 0xC02);
        resetDrawSlotOffset(1, 1);
        p = MENU_SELECTION_BYTES;
        p[1] = 0x33;
    } else {
        saveMenuState[0] = v;
    }
}

void transitionToCardFormatPrompt(void)
{
    int v;

    v = getMenuRampState(1);
    if (v != 0) {
        if (v != 3) {
            setMenuRamp(1, 3, -1, -1);
        }
    } else {
        setMenuRamp(2, 1, 0, 0x14);
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int updateCardFormatPrompt(void)
{
    int s0, r;

    s0 = getMenuRampState(2);
    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        return;
    }
    if (r == 0) {
        return;
    }
    if ((OVL2_CX->pressed & 0x40) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
            return;
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(3, 1, 0, 0x14);
                saveMenuState[1]++;
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x35;
                return;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(2, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
}

int formatSelectedCard(void)
{
    int r;

    if (getMenuRampState(3) == 2) {
        r = stepCardFormat(saveMenuState[4]);
        if (r != 0) {
            if (r == 1) {
                setMenuRamp(3, 3, -1, -1);
                saveMenuState[1] = saveMenuState[1] + 1;
                saveMenuState[9] = r;
            } else if (r == -1) {
                setMenuRamp(3, 3, -1, -1);
                saveMenuState[1] = saveMenuState[1] + 2;
                setActiveDrawSlotMask(1, 0xC01);
                ((unsigned char *)menuGridState[0x17])[1] = 0x50;
            }
        }
    }
}

int handleCardFormatSetupErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x50;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x10) {
            if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
                saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
                saveMenuState[1] = 0;
            }
        }
        p = gameDisplayState;
        if (((Ovl2Ctx *)p)->pressed & 0x20) {
            if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
}

void checkSaveFileBeforeAccountRead(void)
{
    if (getMenuCardPortStatus(saveMenuState[4]) == 4) {
        saveMenuState[0] = 9;
        saveMenuState[1] = 0;
    } else {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void readMenuAccountIndex(void)
{
    int r = stepAccountIndexRead(saveMenuState[4], 0);

    if (r == -1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
        saveMenuState[1] = 6;
    }
    if (r == 2) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
        saveMenuState[1] = 6;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void readOccupiedMenuAccounts(void)
{
    int r = stepAccountReads(saveMenuState[4], 1);

    if (r == -1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
        saveMenuState[1] = 6;
    }
    if (r == 2) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
        saveMenuState[1] = 6;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void selectMatchingMenuAccount(void)
{
    int a = findCurrentPlayerAccount();

    if (a == -1) {
        saveMenuState[0] = 9;
        saveMenuState[1] = 0;
    } else {
        saveMenuState[5] = a;
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

void prepareMatchingMenuAccount(void)
{
    unsigned char *p;

    copyAccountToWorkingAccount(saveMenuState[5]);
    saveMenuState[0xA] = 0;
    if ((unsigned)(menuGraphics[0x38] - 2) < 3) {
        packAccountRecord();
        saveMenuState[0] = 0xC;
        saveMenuState[1] = 6;
        p = (unsigned char *)menuGridState[0x17];
        p[1] = 0x3B;
    } else {
        p = saveMenuState;
        p[1] = p[1] + 1;
    }
}

void readMenuAccountSaveSlots(void)
{
    int r = stepSaveRecordReads(saveMenuState[4], saveMenuState[5], 1);

    if (r == -1) {
        saveMenuState[1] = 6;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x50;
    }
    if (r == 2) {
        saveMenuState[1] = 6;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x51;
    }
    if (r == 1) {
        saveMenuState[0] = 0xD;
        saveMenuState[1] = 0;
        setMenuRamp(2, 0, 0, 0);
    }
}

int handleSaveReadErrorInput(void)
{
    setActiveDrawSlotMask(1, 0xC01);
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        saveMenuState[0] = selectSaveMenuReturnPage(OVL2_GS->fE0);
        saveMenuState[1] = 0;
        playGameSample(0x3C);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0;
        playGameSample(0x3B);
    }
}

void showNewAccountPrompt(void)
{
    setActiveDrawSlotMask(1, 0xC02);
    resetDrawSlotOffset(1, 1);
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 1, 0, 0x14);
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x37;
    saveMenuState[9] = 1;
    saveMenuState[3] = 0;
    saveMenuState[1] = saveMenuState[1] + 1;
}

int updateNewAccountPrompt(void)
{
    int r, s;

    r = getMenuCardPortStatus(saveMenuState[4]);
    s = getMenuRampState(3);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
        return 0;
    }
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x40) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(3, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(3, 0, 0, 0);
                saveMenuState[0] = 0xA;
                saveMenuState[1] = 0;
                ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x2F;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s == 0) {
        if (s != 0 && s != 3) {
            setMenuRamp(3, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(3, 0, 0, 0);
                saveMenuState[0] = 3;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

void checkSaveFileBeforeAccountSelection(void)
{
    int r = getMenuCardPortStatus(saveMenuState[4]);

    if (r == 5) {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
    } else if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    } else if (r != 0) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int checkSaveFileSpace(void)
{
    int r = scanMenuCardDirectory(saveMenuState[4]);

    if (r != -1) {
        if (r < 2) {
            saveMenuState[1] = saveMenuState[1] + 1;
            ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x38;
            setActiveDrawSlotMask(1, 0xC01);
            resetMenuCardPorts();
        } else {
            saveMenuState[1] = saveMenuState[1] + 2;
        }
    }
}

int handleInsufficientSpaceInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 0;
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x10) {
        if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
            saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
            saveMenuState[1] = 0;
        }
    }
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x20) {
        if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
            saveMenuState[0] = 1;
            saveMenuState[1] = 0;
        }
    }
    return 0;
}

void createSaveFileBeforeAccountSelection(void)
{
    int r;

    r = stepSaveFileCreation(saveMenuState[4]);
    if (r == 1)
    {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (r == -1)
    {
        saveMenuState[1] = saveMenuState[1] + 3;
    }
}

int writeSaveHeaderBeforeAccountSelection(void)
{
    int r;

    r = stepSaveHeaderWrite(saveMenuState[4], 0);
    if (r == -1)
        saveMenuState[1] += 2;
    if (r == 1)
    {
        saveMenuState[1]++;
        return resetMenuAccountIndex();
    }
    return 1;
}

void writeEmptyAccountIndex(void)
{
    int a0;

    a0 = stepAccountIndexWrite(saveMenuState[4], -1, 1);
    if (a0 == -1)
    {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (a0 == 1)
    {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
    }
}

int handleSaveFileSetupErrorInput(void)
{
    int r;
    char *p;

    r = getMenuCardPortStatus(saveMenuState[4]);
    saveMenuState[9] = 0;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x50;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x10) {
        if ((((Ovl2Ctx *)p)->held & 0x2F) == 0) {
            saveMenuState[0] = selectSaveMenuReturnPage(menuGraphics[0xE0 / 4]);
            saveMenuState[1] = 0;
            playGameSample(0x3C);
        }
    }
    p = gameDisplayState;
    if (((Ovl2Ctx *)p)->pressed & 0x20) {
        if ((((Ovl2Ctx *)p)->held & 0x5F) == 0) {
            saveMenuState[0] = 0;
            playGameSample(0x3B);
        }
    }
    return 1;
}

void showAccountSlotMenu(void)
{
    char *p;

    setActiveDrawSlotMask(1, 0xC10);
    resetDrawSlotOffset(1, 4);
    setMenuRamp(1, 1, 0, 0x3C);

    p = *(char **)(*(int *)&menuGridState + 0x5C);
    p[1] = 0x39;

    *(char *)(*(int *)&saveMenuState + 9) = 1;

    SAVE_MENU->step =
        SAVE_MENU->step + 1;
}

int updateAccountSlotMenu(void)
{
    int i, r, a;

    r = getMenuCardPortStatus(saveMenuState[4]);
    if (r == 0) {
        ((char *)menuGridState[0x17])[1] = 0x2F;
    } else {
        ((char *)menuGridState[0x17])[1] = 0x39;
    }
    saveMenuState[0xA] = 0;
    for (i = 0; i < 3; i++) {
        if (saveMenuState[5] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    drawAccountSlotNames(saveMenuState[0xA], 0);
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) {
        saveMenuState[0] = 0xC;
        saveMenuState[1] = 0;
        a = 0x3C;
    } else if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        a = 0x3B;
    } else if (OVL2_CX->pressedOrRepeat & 2) {
        if (saveMenuState[5] >= 2) {
            saveMenuState[5] = 0;
        } else {
            saveMenuState[5] += 1;
        }
        a = 0x3D;
    } else if (OVL2_CX->pressedOrRepeat & 1) {
        if (saveMenuState[5] == 0) {
            saveMenuState[5] = 2;
        } else {
            saveMenuState[5] -= 1;
        }
        a = 0x3D;
    } else {
        return 0;
    }
    playGameSample(a);
    return 0;
}

void checkAccountSlotForOverwrite(void)
{
    int i;

    if (isMenuAccountOccupied(saveMenuState[5]) != 0) {
        saveMenuState[1] += 1;
        SAVE_MENU->accountNameLayout = 1;
        for (i = 0; i < 3; i++) {
            if (saveMenuState[5] == i) {
                if (OVL2_CX->deviceKind & 0x10) {
                    *(char *)(i + menuGridState[0x17] + 2) = 3;
                } else {
                    *(char *)(i + menuGridState[0x17] + 2) = 0;
                }
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 1;
            }
        }
        setActiveDrawSlotMask(1, 0xC20);
        resetDrawSlotOffset(1, 5);
        setMenuRamp(1, 1, 0, 0x3C);
        ((char *)menuGridState[0x17])[1] = 0x3A;
    } else {
        saveMenuState[1] += 2;
        SAVE_MENU->accountNameLayout = 0;
        setAccountNameAndClearSaveMask(saveMenuState[5]);
    }
    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
}

int handleAccountOverwriteInput(void)
{
    int r, i;

    r = getMenuCardPortStatus(saveMenuState[4]);
    drawAccountSlotNames(saveMenuState[0xA], 1);
    for (i = 0; i < 3; i++) {
        if (saveMenuState[5] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
        SAVE_MENU->accountNameLayout = 0;
    }
    if (r == 0) {
        return 0;
    }
    if (OVL2_CX->pressed & 0x40) {
        saveMenuState[1] += 1;
        playGameSample(0x3C);
        setAccountNameAndClearSaveMask(saveMenuState[5]);
    }
    if ((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) {
        saveMenuState[0] = 0xB;
        saveMenuState[1] = 0;
        SAVE_MENU->accountNameLayout = 0;
        playGameSample(0x3B);
    }
    return 0;
}

void checkSaveFileBeforeAccountWrite(void)
{
    int r = getMenuCardPortStatus(saveMenuState[4]);

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    if (r == 4) {
        saveMenuState[1] = saveMenuState[1] + 1;
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x3B;
    } else {
        saveMenuState[1] = saveMenuState[1] + 3;
    }
}

int createSaveFileForAccountWrite(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    r = stepSaveFileCreation(saveMenuState[4]);
    if (r == 0) {
        return 1;
    }
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 4;
    }
    if (r == 1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int writeSaveHeaderForAccountWrite(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
    r = stepSaveHeaderWrite(saveMenuState[4], 0);
    if (r != 0) {
        if (r == -1) {
            saveMenuState[1] = saveMenuState[1] + 3;
        }
        if (r == 1) {
            saveMenuState[1] = saveMenuState[1] + 1;
            resetMenuAccountIndex();
        }
    }
}

void writeSelectedAccountIndex(void)
{
    int r;

    drawAccountSlotNames(saveMenuState[0xA], *(short *)&saveMenuState[0x1A]);
    r = stepAccountIndexWrite(saveMenuState[4], saveMenuState[5], 0);
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 2;
    }
    if (r == 1) {
        packAccountRecord();
        copyPlayerNameToMenuWorkingAccount();
        setAccountNameAndClearSaveMask(saveMenuState[5]);
        setAccountNameAndClearSaveMask(-1);
        saveMenuState[1] = saveMenuState[1] + 1;
    }
}

int writeMenuAccountRecord(void)
{
    unsigned char *p;
    int r;

    if ((unsigned)menuGraphics[56] < 2u) {
        drawAccountSlotNames(saveMenuState[0xA], SAVE_MENU->accountNameLayout);
        p = saveMenuState;
    } else {
        p = saveMenuState;
    }

    r = stepAccountWrite(p[4], p[5], -1, 1);
    if (r == -1) {
        saveMenuState[1] = saveMenuState[1] + 1;
    }
    if (r == 1) {
        if ((unsigned)(menuGraphics[56] - 2) < 3u) {
            saveMenuState[0] = 0x10;
        } else {
            saveMenuState[0] = 0xD;
        }
        saveMenuState[1] = 0;
    }
}

int handleAccountWriteErrorInput(void)
{
    int r;
    int one;

    r = getMenuCardPortStatus(saveMenuState[4]);
    one = 1;
    saveMenuState[9] = one;
    setMenuRamp(1, 2, 0x14, 0x14);
    setActiveDrawSlotMask(1, 0xC80);
    resetDrawSlotOffset(1, 7);
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x3D;
    if (r == 2 || r == 6) {
        saveMenuState[0] = one;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    if (OVL2_CX->pressed != 0) {
        setMenuRamp(1, 0, 0, saveMenuState[9] = 0);
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        playGameSample(0x3B);
    }
    return 1;
}

void showSaveSlotMenu(void)
{
    int i;

    setActiveDrawSlotMask(1, 0xD00);
    resetDrawSlotOffset(1, 8);
    resetDrawSlotOffset(1, 0xB);
    setMenuRamp(1, 1, 0, 0x14);
    setMenuRamp(0xF, 1, 0, 0x14);
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x3E;
    saveMenuState[9] = 1;
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 0;
        } else {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 1;
        }
    }
    saveMenuState[1]++;
}

int updateSaveSlotMenu(void)
{
    int i, r, m;

    m = getMenuRampState(1);
    r = getMenuCardPortStatus(saveMenuState[4]);
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            *(char *)(i + menuGridState[0x17] + 2) = 0;
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    ((char *)menuGridState[0x17])[0x1E] = 0;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
    }
    if (r == 0) {
        return 0;
    }
    if (m == 2) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (saveMenuState[6] < 5) {
                saveMenuState[6] += 1;
            } else {
                saveMenuState[6] = 0;
            }
            playGameSample(0x3D);
        }
        if (OVL2_CX->pressedOrRepeat & 4) {
            if (saveMenuState[6] == 0) {
                saveMenuState[6] = 5;
            } else {
                saveMenuState[6] -= 1;
            }
            playGameSample(0x3D);
        }
    }
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = 0xE;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(1, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(1, 0, 0, 0);
                saveMenuState[0] = 0;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

void checkSaveSlotForOverwrite(void)
{
    int i;
    int r;
    int x;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    saveMenuState[3] = 0;
    r = 0;
    x = saveMenuState[0xA];
    if (x == 0) {
        r = isAccountSaveSlotOccupied(saveMenuState[5], saveMenuState[6]);
    } else if (x == 1) {
        r = isAccountSaveSlotOccupied(-1, saveMenuState[6]);
    }
    if (r == 1) {
        saveMenuState[1] += 2;
        setMenuRamp(2, 1, 0, 0x14);
    } else if (r == 0) {
        saveMenuState[1] += 1;
        setMenuRamp(2, 1, 0, 0x14);
    }
    setMenuRamp(4, 1, 0, 0x14);
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 0;
        } else {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 1;
        }
    }
}

int handleEmptySaveSlotInput(void)
{
    int i, r, m;

    r = getMenuCardPortStatus(saveMenuState[4]);
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    m = getMenuRampState(2);
    ((char *)menuGridState[0x17])[1] = 0x3F;
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                *(char *)(i + menuGridState[0x17] + 2) = 3;
            } else {
                *(char *)(i + menuGridState[0x17] + 2) = 0;
            }
        } else {
            *(char *)(i + menuGridState[0x17] + 2) = 1;
        }
    }
    ((char *)menuGridState[0x17])[9] = saveMenuState[6] + 1;
    ((char *)menuGridState[0x17])[0x1E] = saveMenuState[6] + 1;
    if (r == 2 || r == 6) {
        saveMenuState[0] = 3;
        saveMenuState[1] = 0;
    }
    if (r == 0) {
        return 0;
    }
    if ((OVL2_CX->pressed & 0x40) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else {
            if (saveMenuState[3] == 1) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0xF;
                saveMenuState[1] = 0;
            }
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
        if (m != 0 && m != 3) {
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(4, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
            return 0;
        } else {
            if (saveMenuState[3] == 2) {
                setMenuRamp(2, 0, 0, 0);
                setMenuRamp(4, 0, 0, 0);
                saveMenuState[0] = 0xD;
                saveMenuState[1] = 0;
            }
        }
    }
    return 0;
}

/* PROTO: the page dispatcher ignores the result. The live result register keeps the branch delay slot empty. */
int updateMenuPage14(void)
{
    int i, r, m;

    m = getMenuRampState(2);
    r = getMenuCardPortStatus(SAVE_MENU->port);
    drawSaveSlotDetails(SAVE_MENU->slot, SAVE_MENU->accountIndex, SAVE_MENU->suppressStoredDetails);
    MENU_SELECTION_BYTES[1] = 0x40;
    for (i = 0; i < 6; i++) {
        if (SAVE_MENU->slot == i) {
            if (OVL2_CX->deviceKind & 0x10) {
                MENU_SELECTION_BYTES[i + 2] = 3;
            } else {
                MENU_SELECTION_BYTES[i + 2] = 0;
            }
        } else {
            MENU_SELECTION_BYTES[i + 2] = 1;
        }
    }
    MENU_SELECTION_BYTES[9] = SAVE_MENU->slot + 1;
    MENU_SELECTION_BYTES[0x1E] = SAVE_MENU->slot + 1;
    if (r == 2 || r == 6) {
        SAVE_MENU->page = 3;
        SAVE_MENU->step = 0;
    } else if (r != 0) {
        if ((OVL2_CX->pressed & 0x40) || m == 0) {
            if (m != 0 && m != 3) {
                setMenuRamp(2, 3, -1, -1);
                setMenuRamp(4, 3, -1, -1);
                SAVE_MENU->pendingChoice = 1;
                playGameSample(0x3C);
            } else {
                if (SAVE_MENU->pendingChoice == 1) {
                    setMenuRamp(2, 0, 0, 0);
                    setMenuRamp(4, 0, 0, 0);
                    SAVE_MENU->page = 0xF;
                    SAVE_MENU->step = 0;
                }
            }
        }
        if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || m == 0) {
            if (m != 0 && m != 3) {
                setMenuRamp(2, 3, -1, -1);
                setMenuRamp(4, 3, -1, -1);
                SAVE_MENU->pendingChoice = 2;
                playGameSample(0x3B);
            } else {
                if (SAVE_MENU->pendingChoice == 2) {
                    setMenuRamp(2, 0, 0, 0);
                    setMenuRamp(4, 0, 0, 0);
                    SAVE_MENU->page = 0xD;
                    SAVE_MENU->step = 0;
                }
            }
        }
    }
}

void prepareSaveSlotWrite(void)
{
    int i;
    int m;

    m = workingAccountSaveMask();
    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    saveMenuState[1]++;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x41;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[0x1E] = 0;
    packAccountRecord();
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 0;
        } else {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 1;
        }
    }
    if ((m >> saveMenuState[6]) & 1) {
        saveMenuState[0xA] = 0;
    } else {
        saveMenuState[0xA] = 1;
    }
}

void writeSaveSlotAccount(void)
{
    int i;
    int r;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    r = stepAccountWrite(saveMenuState[4], saveMenuState[5], saveMenuState[6], 1);
    if (r == -1) {
        saveMenuState[1] += 2;
    }
    if (r == 1) {
        saveMenuState[1]++;
        packSaveRecord();
    }
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 0;
        } else {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 1;
        }
    }
}

void writeSaveSlotRecord(void)
{
    int i;
    int r;

    drawSaveSlotDetails(saveMenuState[6], saveMenuState[5], saveMenuState[0xA]);
    r = stepSaveRecordWrite(saveMenuState[4], saveMenuState[5], saveMenuState[6], 1);
    if (r == -1) {
        saveMenuState[1]++;
    }

    if (r == 1) {
        saveMenuState[0] = 0x10;
        saveMenuState[1] = 0;
    }
    for (i = 0; i < 6; i++) {
        if (saveMenuState[6] == i) {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 0;
        } else {
            ((struct MenuSelectionView *)menuGridState)->selectionBytes[2 + i] = 1;
        }
    }
}

int handleSaveSlotWriteErrorInput(void)
{
    int r;

    r = getMenuCardPortStatus(saveMenuState[4]);
    setMenuRamp(1, 2, 0x14, 0x14);
    setActiveDrawSlotMask(1, 0xC80);
    resetDrawSlotOffset(1, 7);
    if (r == 2 || r == 6) {
        saveMenuState[0] = 1;
        saveMenuState[1] = 0;
    }
    if (r == 0)
        return 1;
    ((struct MenuSelectionView *)menuGridState)->selectionBytes[1] = 0x43;
    if (OVL2_CX->pressed != 0) {
        setMenuRamp(1, 0, 0, 0);
        saveMenuState[0] = 0;
        saveMenuState[1] = 0;
        playGameSample(0x3B);
    }
    return 1;
}

void showSaveCompletion(void)
{
    setActiveDrawSlotMask(1, 0xE00);
    resetDrawSlotOffset(1, 9);
    saveMenuState[1] = saveMenuState[1] + 1;
    saveMenuState[7] = 0;
    saveMenuState[9] = 0;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x44;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[0x1E] = 0;
    OVL2_CX->selectedSaveSlot = saveMenuState[6];
}

void updateSaveCompletion(void)
{
    setOverlayTextPosition(0x4A, 0xD6);
    printOverlayQuadText(saveSlotName(0));

    if (((unsigned char *)saveMenuState)[7] >= 0x79 ||
        OVL2_CX->pressed != 0) {
        ((unsigned char *)saveMenuState)[0] = selectSaveMenuReturnPage(*(int *)((char *)menuGraphics + 0xE0));
        ((unsigned char *)saveMenuState)[1] = 0;
        ((unsigned char *)saveMenuState)[7] = 0;
    }

    ((unsigned char *)saveMenuState)[7] = ((unsigned char *)saveMenuState)[7] + 1;
}

void showSaveMenuDiscCheckPrompt(void)
{
    saveMenuState[8] = 1;
    setActiveDrawSlotMask(1, 0xC01);
    resetDrawSlotOffset(1, 0);
    setMenuRamp(2, 1, 0, 0x14);
    saveMenuState[1] = saveMenuState[1] + 1;
    ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x45;
}

void updateSaveMenuDiscCheckPrompt(void)
{
    int s0;

    s0 = getMenuRampState(2);
    if (((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 1;
            playGameSample(0x3C);
        } else if (saveMenuState[3] == 1) {
            setMenuRamp(2, 0, 0, 0);
            saveMenuState[0] = 0x12;
            saveMenuState[1] = 0;
        }
    }
    if (((OVL2_CX->pressed & 0x20) && (OVL2_CX->held & 0x5F) == 0) || s0 == 0) {
        if (s0 != 0 && s0 != 3) {
            setMenuRamp(2, 3, -1, -1);
            saveMenuState[3] = 2;
            playGameSample(0x3B);
        } else {
            s0 = saveMenuState[3];
            if (s0 == 2) {
                setMenuRamp(2, 0, 0, 0);
                saveMenuState[2] = s0;
                OVL2_CX->menuModeFlags |= 2;
            }
        }
    }
}

/* PROTO: the result register stays live for delay slots. Callers ignore it. */
int checkStageDisc(void)
{
    int disc;
    int mask;

    OVL2_CX->pictureListIndex = 0;
    if (stopMenuCardPollingAndCheckIdle()) {
        disc = getDiscStatus();
        if (disc == 0) {
            ((u8 *)menuGridState[0x17])[1] = 0x49;
        } else {
            mask = stageDiscMask[OVL2_CX->missionSlot];
            if (mask == 3 || disc == 3) {
                saveMenuState[2] = 1;
            } else if (disc == 4 || disc == -1) {
                if (mask == 1)
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x46;
                mask = stageDiscMask[OVL2_CX->missionSlot];
                if (mask == 2)
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x47;
                beginCdStop();
                SAVE_MENU->discPromptOffset = 0x1F;
                saveMenuState[1]++;
            } else if (disc == 1 && mask == disc) {
                saveMenuState[2] = disc;
            } else {
                if (disc == 1) {
                    ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x47;
                    beginCdStop();
                    SAVE_MENU->discPromptOffset = 0x1F;
                    saveMenuState[1]++;
                }
                if (disc == 2) {
                    if (stageDiscMask[OVL2_CX->missionSlot] == disc) {
                        saveMenuState[2] = 1;
                    } else {
                        ((u8 *)menuGridState[0x17])[1] = saveMenuState[0x18] + 0x46;
                        beginCdStop();
                        SAVE_MENU->discPromptOffset = 0x1F;
                        saveMenuState[1]++;
                    }
                }
            }
        }
    }
}

int waitForSaveMenuDiscLidOpen(void)
{
    if (getCdRecoveryPhase() == 3)
    {
        unsigned char **p = (unsigned char **)&saveMenuState;
        (*p)[1] = (*p)[1] + 1;
    }
}

int retrySaveMenuDiscCheck(void)
{
    if (getCdRecoveryPhase() == 1) {
        ((unsigned char *)*(int *)&((char *)menuGridState)[0x5C])[1] = 0x49;
        saveMenuState[1] -= 2;
    }
}

void initSaveMenu(void)
{
    int i, cursor;

    OVL2_GS->menuStep += 1;
    saveMenuState = (unsigned char *)allocResidentBytes(sizeof(SaveMenuState));
    for (i = 0; i < 2; i++) {
        SAVE_MENU->packetBuffers[i] = (int)allocResidentBytes(0x2000);
    }
    cursor = SAVE_MENU->packetBuffers[OVL2_CX->displayBufferIndex];
    SAVE_MENU->packetCursor = cursor;
    SAVE_MENU->page = 0;
    SAVE_MENU->step = 0;
    SAVE_MENU->exitRequest = 0;
    SAVE_MENU->pendingChoice = 0;
    SAVE_MENU->port = 0;
    SAVE_MENU->accountIndex = 0;
    SAVE_MENU->slot = 0;
    SAVE_MENU->fadeCountdown = 0;
    SAVE_MENU->hidePortSelection = 1;
    SAVE_MENU->hideRotatingQuads = 0;
    SAVE_MENU->suppressStoredDetails = 0;
    SAVE_MENU->discPromptOffset = 0;
    SAVE_MENU->accountNameLayout = 0;
    startSaveMenuTrails();
    setDrawScriptBank((s32 **)menuGraphics[0x158 / 4], 0xC, 1);
    setActiveDrawSlotMask(0, 0);
    setActiveDrawSlotMask(1, 0);
    setActiveDrawSlotMask(2, 0);
    uploadMenuTimBundle(menuGraphics[0xAC / 4]);
    uploadMenuTimBundle(*(int *)(menuGraphics[0x18 / 4] + 0x18));
    resetMenuCardState();
    openMenuCardEvents();
    resetMenuCardPorts();
    setMenuRamp(0xF, 1, 0, 0x14);
    setMenuTrailState(((MenuEffectState *)menuEffects)->ringState != 0 ? 3 : 0);
}

int waitForSaveMenuFadeStart(void)
{
    if (((MenuEffectState *)menuEffects)->ringState == 0) {
        OVL2_GS->menuStep = OVL2_GS->menuStep + 1;
        if (displayControl->clearR == 0x8F) {
            saveMenuState[7] = 0x20;
        } else {
            saveMenuState[7] = 1;
        }
    }
}

void fadeSaveMenuToBlack(void)
{
    if (--saveMenuState[7] == 0) {
        (*(unsigned short *)((char *)menuGraphics + 0x86))++;
    }
    displayControl->clearR = (saveMenuState[7] * 143) / 32;
    displayControl->clearG = (saveMenuState[7] * 135) / 32;
    displayControl->clearB = (saveMenuState[7] * 83) / 32;
    displayControl->requestFlags |= 8;
}
