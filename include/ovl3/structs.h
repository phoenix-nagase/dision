#ifndef OVL3_STRUCTS_H
#define OVL3_STRUCTS_H

/* Structures of overlay 3 (ACE.BPB entry 3) only;
   shared ones are in include/structs.h. */

#include "../structs.h"
#include "../movie_stream.h"

typedef struct {
    short x;
    short y;
    short width;
    short height;
    char pad08[4];
    CVECTOR tileColor;
    int leg;
    short trailX[100];
    short trailY[100];
    short halfWidth[100];
    unsigned char brightness[100];
    int lastPoint;
    int litPoints;
    unsigned char fading;
    int fadeStart;
    int f2E0;
    int elapsed;
} St_8011B328;

/* What initCreditsPictures fills in. */
typedef struct {
    s32 x[0x153];
    s32 y[0x153];
    u16 w[0x153];
    u16 h[0x153];
    u8 u[0x153];
    u8 v[0x153];
    s16 tpage[0x153];
    u16 clut;
    s16 firstPicture;
    s16 lastPicture;
    s32 elapsed;
} Ovl3Records;

typedef struct {
    int state;
    u_long *packets[2];
    u_long ot[2][6];
    u_long *cursor;
    u_long *curOt;
    short s[8];
    short width, height;
    int streamId, f5C;
    u_long *leftVramBackup, *rightVramBackup;
    int f68;
    St_8011B328 marker;
    Ovl3Records records;
    int start;
} Ovl3State;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(St_8011B328, tileColor) == 0x0C, "marker TILE color and code");
_Static_assert(__builtin_offsetof(St_8011B328, trailX) == 0x14, "trail x");
_Static_assert(__builtin_offsetof(St_8011B328, trailY) == 0xDC, "trail y");
_Static_assert(__builtin_offsetof(St_8011B328, halfWidth) == 0x1A4, "trail half width");
_Static_assert(__builtin_offsetof(St_8011B328, brightness) == 0x26C, "trail brightness");
_Static_assert(__builtin_offsetof(St_8011B328, elapsed) == 0x2E4, "marker time");
_Static_assert(sizeof(St_8011B328) == 0x2E8, "marker extent");
_Static_assert(__builtin_offsetof(Ovl3State, cursor) == 0x3C, "packet cursor");
_Static_assert(__builtin_offsetof(Ovl3State, marker) == 0x6C, "marker");
_Static_assert(__builtin_offsetof(Ovl3State, records) == 0x354, "picture records");
_Static_assert(__builtin_offsetof(Ovl3State, records.elapsed) == 0x188C, "elapsed frames");
_Static_assert(sizeof(Ovl3State) == 0x1894, "overlay allocation");
#endif

#endif /* OVL3_STRUCTS_H */
