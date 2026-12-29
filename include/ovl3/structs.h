#ifndef OVL3_STRUCTS_H
#define OVL3_STRUCTS_H

/* Structures of overlay 3 (ACE.BPB entry 3) only;
   shared ones are in include/structs.h. */

#include "../structs.h"
#include "../movie_stream.h"

#ifdef REGION_INTERNATIONAL
#define CREDITS_PACKET_BYTES 0x4000
#define CREDITS_STREAM 2
#else
#define CREDITS_PACKET_BYTES 0x2000
#define CREDITS_STREAM 30
#endif

/* The International images start 256 lines apart even on the US disc,
 * where each rectangle still uploads just 240 lines. */
#ifdef REGION_INTERNATIONAL
#define CREDITS_PAGE_STRIDE 256
#define CREDITS_CLUT_X 768
#define CREDITS_CLUT_Y 1
#define CREDITS_BANK0 112
#define CREDITS_BANK1 176
#define CREDITS_LAST_FRAME 19
#else
#define CREDITS_PAGE_STRIDE 240
#define CREDITS_CLUT_X 0
#define CREDITS_CLUT_Y 0x1FE
#define CREDITS_BANK0 0x7F80
#define CREDITS_BANK1 0x7FC0
#define CREDITS_LAST_FRAME 0x17
#endif
#ifdef REGION_EUR
#define CREDITS_PAGE_HEIGHT 256
#else
#define CREDITS_PAGE_HEIGHT 240
#endif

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

#ifdef REGION_INTERNATIONAL
#ifdef REGION_USA
#define CREDIT_ROWS 194
#define CREDIT_FONT 22
#else
#define CREDIT_ROWS 197
#define CREDIT_FONT 21
#endif
#define CREDIT_CENTER (CREDIT_ROWS - 2)

/* International stores text and image selectors in 72-byte rows. */
typedef struct {
    int font;
    char text[64];
    short x, y;
} CreditsRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(CreditsRow, text) == 4, "credit label offset");
_Static_assert(sizeof(CreditsRow) == 72, "credit row stride on disc");
#endif

/* Both discs store two further rows after the last one copied. */
extern CreditsRow creditsRows[CREDIT_ROWS + 2];
#endif

typedef struct {
#ifdef REGION_INTERNATIONAL
    int font[CREDIT_ROWS];
    char text[CREDIT_ROWS][64];
    int x[CREDIT_ROWS];
    int y[CREDIT_ROWS];
#else
    s32 x[0x153];
    s32 y[0x153];
    u16 w[0x153];
    u16 h[0x153];
    u8 u[0x153];
    u8 v[0x153];
    s16 tpage[0x153];
    u16 clut;
#endif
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
#ifdef REGION_INTERNATIONAL
_Static_assert(__builtin_offsetof(Ovl3Records, x) == 68 * CREDIT_ROWS, "credit text buffers");
_Static_assert(__builtin_offsetof(Ovl3Records, firstPicture) == 76 * CREDIT_ROWS, "credit scroll range");
#ifdef REGION_USA
_Static_assert(sizeof(Ovl3State) == 0x3CF8, "US overlay allocation");
#else
_Static_assert(sizeof(Ovl3State) == 0x3DDC, "European overlay allocation");
#endif
#else
_Static_assert(__builtin_offsetof(Ovl3State, records.elapsed) == 0x188C, "elapsed frames");
_Static_assert(sizeof(Ovl3State) == 0x1894, "overlay allocation");
#endif
#endif

#endif /* OVL3_STRUCTS_H */
