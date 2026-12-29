#ifndef ACE3_HUD_TABLES_H
#define ACE3_HUD_TABLES_H

#include "ace3/structs.h"

typedef struct { u8 state, slot; s16 size, x, y; } Reticle;

/* One of the 0x10-byte message layouts at 0x800B1254. */
typedef struct {
    u8 style;
    u8 palette;
    s16 duration;
    u16 x;
    u16 y;
    u8 first;
    u8 firstX;
    u8 second;
    u8 secondX;
    s16 cue;
    s16 cueTick;
} HudMessageLayout;

/* The last six halfwords are copied too. The radar draw reads +0x12. */
typedef struct {
    s32 x, y, z;
    u16 tail[6];
} RadarPoint;

/* One packet page per radar draw buffer. */
typedef struct {
    DR_AREA smallDrawAreas[2];
    SPRT blipSprites[0x40];
    TILE mapMarkerTiles[0x40];
    LINE_F2 smallLines[8];
    LINE_F3 smallPolylines[8];
    DR_MODE smallMaskModes[5];
    DR_TPAGE smallTexturePages[2];
    POLY_FT4 smallMapQuad;
    POLY_FT4 smallQuadrants[8];
    SPRT smallOverlaySprites[2];
    TILE smallBlackTiles[2];
    LINE_F2 specialPointWingLines[2];
    POLY_F3 specialPointTriangles[3];
    DR_MODE mapMaskModes[3];
    POLY_FT4 mapQuads[7];
    POLY_FT4 mapCornerQuads[4];
    TILE mapCornerTiles[4];
    LINE_F3 mapBracketLines[4];
    LINE_F2 mapTickLines[10];
    POLY_F4 mapHeadingQuads[2];
    SPRT mapPlayerSprite;
    SPRT mapLabelSprites[4];
    DR_TPAGE mapTexturePages[4];
} RadarDrawPage;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(RadarDrawPage) == 0x1080, "radar packet page");
_Static_assert(__builtin_offsetof(RadarDrawPage, smallLines) == 0x918, "small radar lines");
_Static_assert(__builtin_offsetof(RadarDrawPage, smallOverlaySprites) == 0xC0C, "range sprites");
_Static_assert(__builtin_offsetof(RadarDrawPage, specialPointWingLines) == 0xC54, "radar point wings");
_Static_assert(__builtin_offsetof(RadarDrawPage, specialPointTriangles) == 0xC74, "radar point triangles");
#endif

extern const RadarPoint specialRadarPoint;
extern u8 targetSlotByIndex[];
extern HudDigitStrip digitStrip0[];
extern HudDigitStrip digitStrip1[];
extern HudDigitStrip digitStrip2[];
extern s32 hudQuadOrigins[][2];
extern u8 hudQuadU[][4];
extern u8 hudQuadV[][4];
extern HudTextureRect hudIconRects[];
extern HudTextureRect hudLabelRects[];
extern HudTextureRect hudSmallLabelRects[];
extern HudMessageLayout hudMessageLayouts[];
extern u8 hudMessageRects[][4];
extern PanelMessageChoice panelChoices[];
extern s16 hudLeftX[];
extern s16 hudRightX[];
extern s16 hudCornerY[];
extern s16 hudCornerZ[];
extern s16 hudEndX[];
extern s16 hudEndY[];
extern s8 hudMarkerOffsets[][8];

#endif
