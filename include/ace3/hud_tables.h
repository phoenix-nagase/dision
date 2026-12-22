#ifndef ACE3_HUD_TABLES_H
#define ACE3_HUD_TABLES_H

#include "ace3/structs.h"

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

extern u8 targetSlotByIndex[];
extern Unk800B1074 digitStrip0[];
extern Unk800B1074 digitStrip1[];
extern Unk800B1074 digitStrip2[];
extern s32 hudQuadOrigins[][2];
extern u8 hudQuadU[][4];
extern u8 hudQuadV[][4];
extern Unk800B10CC hudIconRects[];
extern Unk800B10CC hudLabelRects[];
extern Unk800B10CC hudSmallLabelRects[];
extern HudMessageLayout hudMessageLayouts[];
extern u8 hudMessageRects[][4];
extern Unk800B149C panelChoices[];
extern s16 hudLeftX[];
extern s16 hudRightX[];
extern s16 hudCornerY[];
extern s16 hudCornerZ[];
extern s16 hudEndX[];
extern s16 hudEndY[];
extern s8 hudMarkerOffsets[][8];

#endif
