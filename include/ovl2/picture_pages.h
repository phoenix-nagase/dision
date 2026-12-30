#ifndef OVL2_PICTURE_PAGES_H
#define OVL2_PICTURE_PAGES_H

#include "common.h"
#include "ovl2/picture_catalog.h"
#include "psyq/libapi.h"
#include "psyq/string.h"
#include "ovl2/structs.h"
#include "ovl2/menu_banks.h"
#include "ovl2/debrief.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* One frame of a panel's texture animation. */
typedef struct {
    s8 u, p1, v, p3, w, p5, h, p7;
    s16 tpage;
    s16 clut;
    u8 r, g, b, pF;
} Ovl2PanelFrame;

typedef struct {
    short x, y, w, h;
} Ovl2Box;

typedef struct {
    unsigned char r, g, b, f28CF;
    int textLength;
    int orderingTables[2];
    u_long *ot;
    int f28E0;
    short x, y;
    short f28E8, f28EA;
    short tpage;
    short clut;
    short cols, sy;
    short tx, ty;
    short u, v;
    unsigned short cx, cy;
    unsigned char w, h, first, prop;
    unsigned char *widths;
    unsigned char abe, abr, spaceWidth;
    char tween;
    short t0, t1;
    short t;
} OverlayFont;

/* Several routines address the same fields relative to the 32 KiB boundary. */
typedef struct {
    char pad0[0xCA4];
    SPRT *cur;
    char padCA8[0x28CC - 0xCA8];
    OverlayFont font;
} OverlayFontView;
#define FONT_VIEW ((OverlayFontView *)(menuText + 0x8000))
#define FONT (FONT_VIEW->font)

/* The text state menuText points to (0xA914 bytes): two buffers of 300 glyph sprites and their cursor, then the print position, colour, font cell and advance, texture origin, CLUT position and per-font flags that selectOverlayFont sets. */
typedef struct {
    char pad0[0x5DC4];
    SPRT sprt[2][300];
    SPRT *cur;
    char pad8CA8[0xA8C8 - 0x8CA8];
    void *f28C8;
    OverlayFont font;
} Ovl2Text;
#define TXT ((Ovl2Text *)menuText)

#define OVL2_PIC ((Ovl2PictView *)pictureViewer)
struct S12 {
    char pad[0x14];
    short *p;
    char pad2[0xF34 - 0x18];
    int v;
};
typedef struct {
    char pad[0x16B0];
    u8 set, arrow;
    short page;
    SPRT rows[2][11];
    DR_MODE modes[2][2];
    short *current;
} BriefingPageView;
typedef struct {
    s16 kind;
    s16 t0, t1, t2;
    s16 fx, fy, fw, fh;
    s16 tx, ty, tw, th;
    s16 nframes;
    s16 delay;
    s16 frame;
    s16 tick;
    Ovl2PanelFrame frames[8];
} Ovl2Panel;
typedef struct {
    char pad0[0x10];
    int t;
    char pad14[0x18];
    POLY_FT4 polys[2][16];
    Ovl2Panel panels[16];
    char padF2C[0xC];
    int textState;
    int textStepCount;
    int textStep;
} Ovl2PanelView;
typedef struct {
    u16 id;
    u16 fadeEnabled, fadeTicks, sectorSkip;
    int nextTrack;
} PictureRequest;
/* pictureViewer as the picture setup uses it: text flag, picture count, screen and texture boxes. */
typedef struct {
    char pad0[0xF38];
    int textState;
    char padF3C[0x714];
    int count;
    Ovl2Box rects[4];
    Ovl2Box uvs[4];
    char pad1694[4];
    int streamEnabled;
    PictureRequest request;
} Ovl2PictView;

extern PictureViewer *pictureViewer;
extern char *menuText;
extern char *menuReplay;
extern u8 stagePictureModes[60];
extern unsigned char font4Advances[], font3Advances[];
extern unsigned char font8Advances[], font9Advances[], font56Advances[];
extern s32 **relocateOffsetList(void *list, ...);

int stepViewerText(int a0, int *a1);
void restorePictureArenaCursor(void);
void endPictureScript(void);
void enablePictureText(void);
void definePictureQuad(void);
void startPictureQuadExpansion(void);
void startPictureQuadContraction(void);
void releasePictureText(void);
void definePicturePanelTexture(void);
void startPicturePanelExpansion(void);
void startPicturePanelMove(void);
void startPicturePanelContraction(void);
void definePicturePanelFrame(void);
void startPicturePanelAnimation(void);
void initBriefingPage(void);
void stepBriefingToPenultimatePage(void);
void stepBriefingToLastPage(void);
int pictureDrawSlotForCategory(short arg);
int usesRectangularPictureFrame(int category);
int resetAndSelectPictureRamp(int category);

#endif
