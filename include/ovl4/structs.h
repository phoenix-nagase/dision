#ifndef OVL4_STRUCTS_H
#define OVL4_STRUCTS_H

/* Structures of overlay 4 (ACE.BPB entry 4) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct {
    int phase;
    union {
        u8 cells[25 * 44];
        int words[25 * 11];
    } text;
    u8 column, row, cursorMode, cursorFrame;
} Ovl4Text;

#ifdef REGION_INTERNATIONAL
typedef struct {
    Ovl4Text base;
    u_long *prims[2];
    u_long *prim;
    s16 wait;
    s16 pc;
} Ovl4State;

typedef struct {
    s16 x, y;
} ConsolePosition;
#endif

/* State of the sample music player. */
typedef struct {
    int flags;
    int playing;
    int selected;
    int volume;
    int attenuation;
    int mono;
} Ovl4Player;

/* The game context as overlay 4 reads it; the player name is the bytes at 0x948. */
typedef struct {
    int flags;
    int frame;
    u_long *sceneOrderingTableSlot;
    u_long *ot;
    char pad10[0x10];
    int vsyncTick;
    char pad24[0x104];
    int held;
    int pressed;
    int pressedOrRepeat;
    char pad134[0x258];
    int languageId; /* The console wraps a negative selection back to the last language. */
#ifdef REGION_INTERNATIONAL
    char pad390[0x14];
#else
    char pad390[0x10];
#endif
    int returnSceneIndex;
} Ovl4Context;

#endif /* OVL4_STRUCTS_H */
