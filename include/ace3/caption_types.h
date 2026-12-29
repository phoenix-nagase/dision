#ifndef ACE3_CAPTION_TYPES_H
#define ACE3_CAPTION_TYPES_H

#include "types.h"

typedef struct {
    s32 activeCue;
    s16 elapsed[4];
    s16 delay[4];
    u8 queuedCue[4];
} RadioCueQueue;

/* Each range indexes timed steps within a language block. */
typedef struct { s16 first, count; } CaptionRange;
typedef struct { s16 offset, ticks; } CaptionStep;

typedef struct {
    s16 x, y;
    u16 f4, f6;
    u8 r, g, b;
    s32 fC;
} CaptionStyle;

#endif
