#ifndef INTERNATIONAL_MENU_STORAGE_H
#define INTERNATIONAL_MENU_STORAGE_H

#include "types.h"
#include "psyq/libspu.h"

typedef struct {
    s32 **mission, **common;
    int list, frame;
    int total, completed, origin, missionSize;
} MenuLoad;

typedef struct {
    short phase, step;
    int frames;
} MenuLoadPage;

typedef struct { int frame; } MenuPage3;

typedef struct {
    s32 **images;
    int count;
    s32 *buffer;
    int fC;
#ifdef REGION_USA
    int f10;
#endif
    int perFrame, next;
#ifdef REGION_USA
    int parity;
#endif
} MenuTimBatch;

typedef struct {
    short track, f2, f4, f6;
    int f8;
} MenuTrack;

typedef struct {
    int flags;
    SpuDecodedData samples;
    MenuTrack request;
} InternationalMenuAudio;

typedef struct {
    short font;
    u8 offset, flags;
    struct { short x, y; } positions[5];
} MenuLabel;

typedef struct {
    MenuLabel *rows;
    s32 *text;
    MenuLabel *current;
    int value;
    u8 enabled[256];
} MenuLabels;

#endif
