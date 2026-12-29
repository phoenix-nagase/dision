#ifndef OVL1_STRUCTS_H
#define OVL1_STRUCTS_H

/* Structures of overlay 1 (ACE.BPB entry 1) only;
   shared ones are in include/structs.h. */

#include "../structs.h"
#include "psyq/libgpu.h"

typedef void (*Ovl1Handler)(void);

typedef struct { s32 result; s32 retry; s32 stage; } MenuDiscCheck;

typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, semi;
} Quad;

/* What an MenuDrawContext's drawState points to. */
typedef struct {
    s16 originX;
    s16 originY;
    u16 horizontalStartTick;
    s16 horizontalEndTick;
    u16 verticalEndTick;
    s16 filterIndex; /* index into menuDrawFilters */
    s16 transitionIndex;
    s16 orderingTableIndex;
} Unk800DD9DC_2C;

/* An entry of an MenuDrawContext's pageSlots: 12 bytes. */
typedef struct { s16 f0, f2, offsetX, offsetY, f8, mode; } TitlePageSlot;
typedef TitlePageSlot Unk800DD9DC_20; /* Earlier header name. */

/* 0x58 bytes. */
typedef struct {
    s32 scriptHeader; /* first word of the loaded menu script */
    DR_MODE *packetCursor; /* the next free packet, of any kind */
    void *packetBuffers[2]; /* 0x8000 bytes each */
    u_long *activeOrderingTable;
    void *orderingTables[2]; /* 0x40 bytes each */
    s32 pageMask; /* bit mask of script pages to draw */
    TitlePageSlot *pageSlots; /* 0x20 entries */
    s32 **pageScripts; /* relocated menu page scripts */
    char pad28[4];
    Unk800DD9DC_2C *drawState; /* initialDrawState */
    Unk800DD9DC_2C initialDrawState;
    s16 *transitionTicks; /* 0x10 entries, as transitionLimits and transitionPhases */
    s16 *transitionLimits;
    s16 *transitionPhases;
    u8 *scriptConditions; /* 0x40 script condition bytes */
    s16 accountNameX;
    s16 accountNameY;
    s32 accountDrawFlags;
} MenuDrawContext;

/* A draw-mode record: 12 bytes. */
typedef struct { s16 x, y; char pad4[3]; u8 abr; char pad8[4]; } UnkDB254;

typedef struct { s16 resourceId; s16 fadeEnabled; s16 fadeTicks; s16 sectorSkip; s32 nextTrack; } Unk800DD9D0_7C;

typedef struct {
    s16 x, y, w, h;
    u8 r, g, b, semi;
} MenuBox;

typedef struct {
    s16 x, y;
    char label[4];
} MenuKey;

/* 0xE4 bytes. */
typedef struct {
    void *packetBuffers[2]; /* 0x2000 bytes each */
    void *packetCursor;
    s16 group; /* first index into menuGroups */
    s16 groupStep; /* handler within the group */
    s16 f10;
    s16 f12;
    char pad14[4];
    s32 cardEventsActive;
    char pad1C[0x24];
    s32 f40;
    s32 menuTicks;
    s32 stepTimer;
    s16 page; /* page in group 3 or 4 */
    s16 pageStep; /* handler within the page */
    char pad50[8];
    u8 exitRequest;
    u8 introChoice;
    u8 cardPort; /* 0 or 1 */
    u8 keyIndex;
    u8 keyboardPage;
    u8 accountSlot; /* 0 to 2 on the selected card */
    u8 introTriangleTick;
    u8 fileCursor;
    u8 pendingFileChoice;
    char pad61[3];
    MenuKey *pages[2];
    char pad6C[0xC];
    s32 rankIdleTicks;
    Unk800DD9D0_7C streamTrack;
    s32 accountWriteDelay;
    char pad8C[8];
    u8 ranks[52];
    char padC8[8];
    u8 cardNoticeActive;
    u8 overridePortCondition;
    char maskSelectedAccount[1];
    u8 useFileQuadPosition;
    s32 discPromptOffset;
    char padD8[8];
    s32 introDiscStep; /* index into menuDiscCheckSteps */
} TitleMenuState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuBox) == 12, "menu box stride");
_Static_assert(__builtin_offsetof(MenuBox, semi) == 11, "menu box blend flag");
_Static_assert(__builtin_offsetof(TitleMenuState, group) == 0xC, "menu group");
_Static_assert(__builtin_offsetof(TitleMenuState, groupStep) == 0xE, "group step");
_Static_assert(__builtin_offsetof(TitleMenuState, page) == 0x4C, "menu page");
_Static_assert(__builtin_offsetof(TitleMenuState, pageStep) == 0x4E, "page step");
_Static_assert(__builtin_offsetof(TitleMenuState, cardPort) == 0x5A, "card port");
_Static_assert(__builtin_offsetof(TitleMenuState, accountSlot) == 0x5D, "account slot");
_Static_assert(__builtin_offsetof(MenuDrawContext, pageMask) == 0x1C, "script page mask");
_Static_assert(__builtin_offsetof(MenuDrawContext, scriptConditions) == 0x4C, "script conditions");
#endif

typedef struct {
    char pad0[4];
    s32 events[8]; /* Seven descriptors are opened, but both groups of four are polled. */
    char pad24[4];
    s32 pollingEnabled;
    s16 f2C[2];
    s16 f30[2];
    char pad34[8];
    s32 fileDescriptor; /* a file descriptor */
    char pad40[0xC];
    s16 f4C;
    s16 f4E;
    s16 readSlot; /* the slot being read, 0 to 2 */
    s16 f52;
    s16 f54[2]; /* free blocks, of 15 */
    s16 f58[2]; /* files found */
    char f5C[2][15][20]; /* their names */
    char saveFilePaths[2][26]; /* file names */
    McAccountIndex *accountIndex;
    char *accounts[3];
    char *workingAccount;
    McSaveRecord *f2FC[6];
    McSaveRecord *workingSave;
    char pad318[8];
    s32 f320;
    char pad324[0x10];
    u8 f334;
    char pad335;
    u8 transferPending;
    char pad337;
    char f338[14];
    char pad346[2];
    u8 f348[2];
    u8 f34A[2];
    u8 port0PollStep;
    u8 port1PollStep;
    char pad34E[2];
    u8 f350;
    u8 f351;
    char pad352[2];
    s32 pollingPort;
    s16 retryCount; /* a count of failed tries */
    s16 retryCountInitialized;
    s16 f35C;
} TitleCardState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TitleCardState, events[7]) == 0x20, "last card event polled");
_Static_assert(__builtin_offsetof(TitleCardState, pollingEnabled) == 0x28, "card polling enabled");
_Static_assert(__builtin_offsetof(TitleCardState, port0PollStep) == 0x34C, "card port 0 step");
_Static_assert(__builtin_offsetof(TitleCardState, port1PollStep) == 0x34D, "card port 1 step");
_Static_assert(__builtin_offsetof(TitleCardState, pollingPort) == 0x354, "card polling port");
_Static_assert(sizeof(TitleCardState) == 0x360, "card allocation");
#endif

/* A Quad with a colour per corner; a triangle uses the first three. */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r0, g0, b0, semi;
    u8 r1, g1, b1, pad17;
    u8 r2, g2, b2, pad1B;
    u8 r3, g3, b3, pad1F;
} GQuad;

/* All three gradient callers reserve 0x30 bytes. Only the first 0x20
 * pass to the packet writers. The remaining stack space has no known use. */
typedef struct {
    GQuad quad;
    u8 unknown[16]; /* FAKE(pad): shared frame extent at CD9A8, CDB64 and DBB30 */
} MenuGradient;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuGradient) == 0x30, "gradient workspace");
#endif

/* The text drawing state, 0x4C bytes. */
typedef struct {
    POLY_FT4 *packetBuffers[2]; /* 1000 packets each */
    POLY_FT4 *packetCursor; /* next free packet */
    u8 red, green, blue;
    u8 fF;
    s32 formattedByteCount;
    u_long *orderingTables[2];
    u_long *activeOrderingTable;
    u16 cursorX;
    u16 cursorY;
    u16 originX;
    u16 originY;
    u16 baseTexturePage; /* texture page */
    u16 clut; /* palette */
    s16 glyphsPerRow;
    s16 verticalScale;
    s16 textureX;
    s16 textureY;
    s16 clutX;
    s16 clutY;
    u8 cellWidth;
    u8 cellHeight;
    u8 firstChar;
    u8 proportional;
    u8 *glyphAdvances;
    u8 semiTransparent;
    u8 blendMode;
    u8 spaceAdvance;
    u8 revealMode;
    s16 revealStartTick;
    s16 revealEndTick;
    s16 revealTick;
    char pad4A[2];
} MenuTextState;



typedef struct {
    SPRT *spriteBuffers[2];
    SPRT *sprite;
    DR_MODE *drawModeBuffers[2];
    DR_MODE *drawMode;
    s32 f18;
    s32 f1C;
    s32 animationFrame;
} MenuFontState;

typedef struct { void *glyphQuadBuffers[2]; POLY_FT4 *glyphQuadCursor; } MenuTileBuffers;

typedef struct {
    RECT rect;
    u8 r, g, b, semi;
    s16 conditionIndex;
    s16 conditionValue;
    char pad10[4];
} MenuRectCommand;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuRectCommand) == 20, "tile and line payload stride");
#endif

/* A RECT as two words. */
typedef struct { s32 xy; s32 wh; } RectWords;

typedef struct { char pad0[0x4E]; u16 pageStep; } UnkLocal;

typedef struct {
    char pad0[0x4C];
    s16 page;
    u16 pageStep;
    char pad50[0xA];
    u8 cardPort;
} UnkLocalDD9D0;

typedef struct {
    char pad0[0x12C];
    s32 pressed;
} UnkLocalBCE60;

typedef struct {
    char pad0[0x4E];
    u16 f4E;
    char pad1[0xA];
    u8 f5A;
} Unk800DD9D0_full;

typedef struct { char pad0[0x4C]; s16 f4C; u16 f4E; char pad2[0xA]; u8 f5A; } Unk800D0BFC;

typedef struct {
    char pad0[0xC];
    s16 group;
    s16 groupStep;
    char pad10[0x3E];
    u16 pageStep;
    char pad50[0x84];
    s32 discPromptOffset;
} UnkLocal800DD9D0;

typedef struct {
    char pad00[0x4C];
    short f4C;
    unsigned short f4E;
    char pad50[0x5A - 0x50];
    unsigned char f5A;
    char pad5B[0xD0 - 0x5B];
    unsigned char fD0;
} S_800DD9D0;

/* A line to draw: the two ends, then the colour. */
typedef struct { s16 x0, y0, x1, y1; u8 r, g, b, semi; } LineQ;

/* An entry of a sprite list, 0x1C bytes; fC and fE as in MenuRectCommand. */
typedef struct {
    s16 x, y;
    u8 r, g, b, semi;
    u16 cx; /* the palette's place in VRAM: x, then y */
    s16 cy;
    s16 u, v; /* the pixel in the page, as an unwrapped coordinate */
    s16 w, h;
    s16 conditionIndex;
    s16 conditionValue;
    char pad18[4];
} UnkDB024;

/* A textured quad to draw, 0x2C bytes. */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, semi;
    char pad14[3];
    u8 abr;
    char pad18[8];
    s16 u, v; /* the texture's corner as an unwrapped VRAM coordinate */
    u8 w;
    char pad25;
    u8 h;
    char pad27;
    u16 cx, cy; /* the palette */
} UnkD9748;

/* A 24-byte name, copied as a unit. */
typedef struct { char s[24]; } Str24;

/* A 0x5C-byte record of the game context (gameDisplayState + 0x15C). */
typedef struct {
    char pad0[0x16];
    u16 f16[20];
    char pad3E[2];
    Str24 f40;
    s32 f58;
} Unk800BCE60_15C;

/* One memory-card slot's record behind TitleCardState's accounts and workingAccount. */
typedef struct {
    u16 savedButtons[20];
    Str24 options;
    s32 flags;
} TitleSlotControls;

typedef struct {
    char pad0[4];
    s32 saveId;
    char playerName[5];
    char padD[7];
    s16 fileCursor;
    s16 saveMask;
    char pad18[0xA];
    u16 f22[0x3C];
    u16 f9A[0x3C];
    u16 f112[0x3C];
    u16 f18A[0x3C];
    u8 f202[0x1E]; /* all four are indexed to 0x3C: one run of 0x78 bytes */
    u8 f220[0x1E];
    u8 f23E[0x1E];
    u8 f25C[0x1E];
    char pad27A[0x46];
    s16 f2C0;
    s16 f2C2;
    TitleSlotControls f2C4[6];
    u8 f45C;
    u8 f45D;
    u8 f45E;
    char pad45F;
    u16 f460;
    u16 f462;
    u8 f464;
    char pad465[3];
    s32 f468;
    u8 f46C[0x11];
} TitleSaveSlot;

typedef struct {
    u32 f0;
    char pad4[0xC];
    u8 f10;
    u8 f11;
    u8 f12;
} Local800BCE48;

typedef struct { char pad0[0x12C]; s32 pressed; char pad1[0x824]; s16 menuEntryMode; char pad2[0x12]; s32 saveId; } UnkBCE60F;

#endif /* OVL1_STRUCTS_H */
