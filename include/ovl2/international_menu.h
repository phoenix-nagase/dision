#ifndef OVL2_INTERNATIONAL_MENU_H
#define OVL2_INTERNATIONAL_MENU_H

#include "types.h"
#include "../structs.h"

typedef struct {
    short page, step, previous, selection, f8;
    u8 padA[2];
    int savedMissionSlot;
    u_long tables[2][16];
    u_long *ot;
    u8 buffers[2][0x10000];
    int packet;
    /* Menu resource pointers start at 0x20098. */
    s32 *briefingHeights, *briefingCommands;
    s32 **f200A0, **f200A4;
    int f200A8;
    s32 **f200AC, **f200B0;
    s32 *f200B4, *resultText;
    s32 **briefingUnitNames;
    s32 *f200C0, *f200C4;
    u_long *images[3], *palettes[3];
    void *arenaMark;
    int f200E4;
} MenuFrame;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuFrame) == 0x200E8, "International menu allocation");
_Static_assert(__builtin_offsetof(MenuFrame, packet) == 0x20094, "menu packet cursor");
_Static_assert(__builtin_offsetof(GameDisplayState, menuReopenFlags) == 0x964, "page requests");
#endif

typedef struct {
    u8 slot, stage, index, group;
    int file;
    char *name;
} MenuMission;

typedef union {
    struct {
        MenuMission rows[41];
        char *extraNames[4];
    } data;
    MenuMission lookup[42];
} MenuMissionTable;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuMission) == 12, "mission row stride");
_Static_assert(sizeof(MenuMissionTable) == 508, "mission rows and trailing names");
#endif

extern MenuMissionTable menuMissions;
typedef struct {
    short row, bit;
} MenuStageBit;

typedef struct {
    int flags, selection, previous, step, frames, revealFrame;
    u32 spread[32], mask[32];
    MenuStageBit stage;
    int scrollX;
} MenuPage0;

extern MenuPage0 *menuPage0;

int drawMenuLine(int, u_long *, int, int, int, int, int, u8 *);

typedef struct {
    int flags;
    short speed[4], angle[4], x[4], y[4];
} MenuPanel;
extern MenuPanel *menuPanel;

typedef struct {
    int flags;
    short difficulty, index;
    int last;
    short stages, options;
    int frames;
} MenuPage7;

extern MenuPage7 *menuPage7;

typedef struct {
    u8 x, y, color, active;
} MenuResultMarker;

typedef struct {
    char name[40];
    u8 id, count, pad[2];
} MenuResultTally;

typedef struct {
    int flags, ticks, count, line;
    short phase, step;
    int seconds, fade, event;
    short aircraftCount, objectCount;
    MenuResultMarker markers[64];
    MenuResultTally aircraft[8], objects[8];
} MenuResultPage;

extern MenuResultPage *menuResultPage;
extern ReplayData *menuResultReplay;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuPanel) == 0x24, "rotating panel state");
_Static_assert(sizeof(MenuPage0) == 0x120, "opening menu state");
_Static_assert(__builtin_offsetof(MenuResultPage, markers) == 0x24, "result markers");
_Static_assert(__builtin_offsetof(MenuResultPage, aircraft) == 0x124, "aircraft tallies");
_Static_assert(__builtin_offsetof(MenuResultPage, objects) == 0x284, "object tallies");
_Static_assert(sizeof(MenuResultPage) == 0x3E4, "debrief page before replay");
#endif

extern MenuFrame *menuFrame;

void bindMenuDrawList(void *);
void selectMenuDrawList(int);
void setMenuEntryValue(int, int);
void initMenuTimBatch(s32 *, int, int);
int stepMenuTimBatch(void);

#endif
