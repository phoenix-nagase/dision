#include "common.h"
#include "ace3/scenes.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"

#ifdef REGION_INTERNATIONAL
#ifdef REGION_EUR
MenuStreamRecord menuStreamRecords[] = {
    {0x800, 0, 0, {0, 0}}, {0x801, 0, 0, {0, 0}},
    {0x802, 0, 0, {0, 0}},
};
#else
MenuStreamRecord menuStreamRecords[] = {
    {0x800, 0, 0, {0, 0}}, {0x801, 0, 0, {0, 0}},
    {0x809, 0, 0, {0, 0}}, {0x857, 0, 0, {0, 0}},
    {0x802, 0, 0, {0, 0}}, {0x803, 0, 0, {0, 0}},
    {0x804, 0, 0, {0, 0}}, {0x805, 0, 0, {0, 0}},
    {0x806, 0, 0, {0, 0}}, {0x807, 0, 0, {0, 0}},
    {0x808, 0, 0, {0, 0}},
};
#endif
#else
/* Indexed first by mission, then by cue. A single -1 is a real entry. */
Track missionCues00[1] = {{-1, 0, 0, 0, 0}};
Track missionCues01[1] = {{0x18AD, 0, 0, 0, 0}};
Track missionCues02[1] = {{0x18AE, 0, 0, 0, 0}};
Track missionCues03[3] = {{0x18AF, 0, 0, 0, 0}, {0x18B0, 0, 0, 0, 0}, {0x18B1, 0, 0, 0, 0}};
Track missionCues04[8] = {
    {0x18B2, 0, 0, 0, 0},
    {0x18B3, 0, 0, 0, 0},
    {0x18B4, 0, 0, 0, 0},
    {0x18B5, 0, 0, 0, 0},
    {0x18B6, 0, 0, 0, 0},
    {0x189A, 0, 0, 0, 0},
    {0x18B7, 0, 0, 0, 0},
    {0x189B, 0, 0, 0, 0},
};
Track missionCues05[1] = {{0x18B8, 0, 0, 0, 0}};
Track missionCues06[5] = {
    {0x18B9, 0, 0, 0, 0},
    {0x18BA, 0, 0, 0, 0},
    {0x18BB, 0, 0, 0, 0},
    {0x18BC, 0, 0, 0, 0},
    {0x18BD, 0, 0, 0, 0},
};
Track missionCues07[7] = {
    {0x189C, 0, 0, 0, 0},
    {0x18BE, 0, 0, 0, 0},
    {0x18BF, 0, 0, 0, 0},
    {0x18C0, 0, 0, 0, 0},
    {0x18C1, 0, 0, 0, 0},
    {0x18C2, 0, 0, 0, 0},
    {0x189D, 0, 0, 0, 0},
};
Track missionCues08[1] = {{0x18C3, 0, 0, 0, 0}};
Track missionCues09[6] = {
    {0x18C4, 0, 0, 0, 0},
    {0x18C5, 0, 0, 0, 0},
    {0x18C6, 0, 0, 0, 0},
    {0x18C7, 0, 0, 0, 0},
    {0x189E, 0, 0, 0, 0},
    {0x189F, 0, 0, 0, 0},
};
Track missionCues10[1] = {{-1, 0, 0, 0, 0}};
Track missionCues11[1] = {{-1, 0, 0, 0, 0}};
Track missionCues12[1] = {{-1, 0, 0, 0, 0}};
Track missionCues13[2] = {{0x18C8, 0, 0, 0, 0}, {0x18C9, 0, 0, 0, 0}};
Track missionCues14[3] = {{0x18CA, 0, 0, 0, 0}, {0x18CB, 0, 0, 0, 0}, {0x18A0, 0, 0, 0, 0}};
Track missionCues15[1] = {{0x18CC, 0, 0, 0, 0}};
Track missionCues16[1] = {{0x18CD, 0, 0, 0, 0}};
Track missionCues17[1] = {{-1, 0, 0, 0, 0}};
Track missionCues18[1] = {{0x18CE, 0, 0, 0, 0}};
Track missionCues19[1] = {{-1, 0, 0, 0, 0}};
Track missionCues20[2] = {{0x18CF, 0, 0, 0, 0}, {0x18D0, 0, 0, 0, 0}};
Track missionCues21[2] = {{0x18D1, 0, 0, 0, 0}, {0x18D2, 0, 0, 0, 0}};
Track missionCues22[3] = {{0x18D3, 0, 0, 0, 0}, {0x18D4, 0, 0, 0, 0}, {0x18D5, 0, 0, 0, 0}};
Track missionCues23[2] = {{0x18D6, 0, 0, 0, 0}, {0x18D7, 0, 0, 0, 0}};
Track missionCues24[2] = {{0x18D8, 0, 0, 0, 0}, {0x18A1, 0, 0, 0, 0}};
Track missionCues25[2] = {{0x18D9, 0, 0, 0, 0}, {0x18A2, 0, 0, 0, 0}};
Track missionCues26[2] = {{0x18DA, 0, 0, 0, 0}, {0x18DB, 0, 0, 0, 0}};
Track missionCues27[3] = {{0x18DC, 0, 0, 0, 0}, {0x18DD, 0, 0, 0, 0}, {0x18DE, 0, 0, 0, 0}};
Track missionCues28[2] = {{0x18DF, 0, 0, 0, 0}, {0x18E0, 0, 0, 0, 0}};
Track missionCues29[4] = {
    {0x18E1, 0, 0, 0, 0},
    {0x18E2, 0, 0, 0, 0},
    {0x18A3, 0, 0, 0, 0},
    {0x18A4, 0, 0, 0, 0},
};
Track missionCues30[5] = {
    {0x18E3, 0, 0, 0, 0},
    {0x18E4, 0, 0, 0, 0},
    {0x18E5, 0, 0, 0, 0},
    {0x18E6, 0, 0, 0, 0},
    {0x18E8, 0, 0, 0, 0},
};
Track missionCues31[2] = {{0x18A5, 0, 0, 0, 0}, {0x18E9, 0, 0, 0, 0}};
Track missionCues32[1] = {{-1, 0, 0, 0, 0}};
Track missionCues33[4] = {
    {0x18EA, 0, 0, 0, 0},
    {0x18EB, 0, 0, 0, 0},
    {0x18EC, 0, 0, 0, 0},
    {0x18ED, 0, 0, 0, 0},
};
Track missionCues34[1] = {{0x18A6, 0, 0, 0, 0}};
Track missionCues35[1] = {{0x18EE, 0, 0, 0, 0}};
Track missionCues36[2] = {{0x18EF, 0, 0, 0, 0}, {0x18F0, 0, 0, 0, 0}};
Track missionCues37[2] = {{0x18F1, 0, 0, 0, 0}, {0x18F2, 0, 0, 0, 0}};
Track missionCues38[2] = {{0x18F3, 0, 0, 0, 0}, {0x18F4, 0, 0, 0, 0}};
Track missionCues39[1] = {{0x18F5, 0, 0, 0, 0}};
Track missionCues40[1] = {{-1, 0, 0, 0, 0}};
Track missionCues41[4] = {
    {0x18A7, 0, 0, 0, 0},
    {0x18F6, 0, 0, 0, 0},
    {0x18F7, 0, 0, 0, 0},
    {0x18A8, 0, 0, 0, 0},
};
Track missionCues42[2] = {{0x18F8, 0, 0, 0, 0}, {0x18A9, 0, 0, 0, 0}};
Track missionCues43[2] = {{0x18F9, 0, 0, 0, 0}, {0x18FA, 0, 0, 0, 0}};
Track missionCues44[4] = {
    {0x18FB, 0, 0, 0, 0},
    {0x18AA, 0, 0, 0, 0},
    {0x18FC, 0, 0, 0, 0},
    {0x18AB, 0, 0, 0, 0},
};
Track missionCues45[2] = {{0x18FD, 0, 0, 0, 0}, {0x18FE, 0, 0, 0, 0}};
Track missionCues46[1] = {{0x18FF, 0, 0, 0, 0}};
Track missionCues47[1] = {{0x1900, 0, 0, 0, 0}};
Track missionCues48[2] = {{0x1901, 0, 0, 0, 0}, {0x1902, 0, 0, 0, 0}};
Track missionCues49[1] = {{-1, 0, 0, 0, 0}};
Track missionCues50[2] = {{0x18AC, 0, 0, 0, 0}, {0x1903, 0, 0, 0, 0}};
Track missionCues51[2] = {{0x1904, 0, 0, 0, 0}, {0x1905, 0, 0, 0, 0}};
Track missionCues52[1] = {{0x1906, 0, 0, 0, 0}};
Track missionCues53[1] = {{0x1907, 0, 0, 0, 0}};
Track missionCues54[1] = {{-1, 0, 0, 0, 0}};
Track missionCues55[1] = {{0x1908, 0, 0, 0, 0}};
Track missionCues56[1] = {{-1, 0, 0, 0, 0}};
Track missionCues57[1] = {{-1, 0, 0, 0, 0}};
Track missionCues58[1] = {{-1, 0, 0, 0, 0}};
Track missionCues59[1] = {{-1, 0, 0, 0, 0}};
Track missionCues60[1] = {{-1, 0, 0, 0, 0}};

Track *missionCueLists[61] = {
    missionCues00, missionCues01, missionCues02, missionCues03, missionCues04,
    missionCues05, missionCues06, missionCues07, missionCues08, missionCues09,
    missionCues10, missionCues11, missionCues12, missionCues13, missionCues14,
    missionCues15, missionCues16, missionCues17, missionCues18, missionCues19,
    missionCues20, missionCues21, missionCues22, missionCues23, missionCues24,
    missionCues25, missionCues26, missionCues27, missionCues28, missionCues29,
    missionCues30, missionCues31, missionCues32, missionCues33, missionCues34,
    missionCues35, missionCues36, missionCues37, missionCues38, missionCues39,
    missionCues40, missionCues41, missionCues42, missionCues43, missionCues44,
    missionCues45, missionCues46, missionCues47, missionCues48, missionCues49,
    missionCues50, missionCues51, missionCues52, missionCues53, missionCues54,
    missionCues55, missionCues56, missionCues57, missionCues58, missionCues59,
    missionCues60,
};

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuStreamRecord) == 8, "menu stream stride");
#endif

/* Selected through the small-data pointer at 800BCD94. */
MenuStreamRecord menuStreamRecords[31] = {
    {0x9E6, 0, 0, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x800, 2, 103, {0, 0}},
    {0x805, 0, 0, {0, 0}},
    {0x801, 0, 0, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x802, 1, 0, {0, 0}},
    {0x1820, 1, 104, {0, 0}},
    {0x803, 2, 105, {0, 0}},
    {0x804, 0, 0, {0, 0}},
    {0x805, 0, 0, {0, 0}},
    {0x806, 0, 0, {0, 0}},
    {0x1821, 1, 0, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x806, 0, 0, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x1822, 1, 0, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x807, 2, 106, {0, 0}},
    {0x808, 2, 107, {0, 0}},
    {0x806, 0, 0, {0, 0}},
    {0x809, 2, 108, {0, 0}},
    {0x806, 0, 0, {0, 0}},
    {0x80A, 2, 109, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x80B, 2, 110, {0, 0}},
    {0x806, 0, 0, {0, 0}},
    {0x80C, 1, 0, {0, 0}},
    {0x80D, 2, 111, {0, 0}},
    {0x9E6, 0, 0, {0, 0}},
    {0x823, 0, 0, {0, 0}},
};
#endif

s32 beginMovieInputRead(void);
s32 pollMovieInputUpload(void);
s32 prepareRgb24Movie(void);
int tickRgb24Movie(void);
int beginMenuStream(void);
int tickMenuStream(void);

int (*streamSceneHandlers[4])(void) = {
    beginMovieInputRead, pollMovieInputUpload, prepareRgb24Movie, tickRgb24Movie
};

int (*menuStreamHandlers[2])(void) = {beginMenuStream, tickMenuStream};

#ifdef REGION_INTERNATIONAL
extern u8 autopilotPrompts[];

u8 *autopilotStartText[5] = {
    autopilotPrompts + 0x3C, autopilotPrompts + 0x30, autopilotPrompts + 0x18,
    autopilotPrompts + 0xC, autopilotPrompts,
};
u8 *autopilotModeText[5] = {
    autopilotPrompts + 0xA8, autopilotPrompts + 0x90, autopilotPrompts + 0x7C,
    autopilotPrompts + 0x68, autopilotPrompts + 0x50,
};

#ifdef REGION_EUR
u8 autopilotStartX[5] = {84, 84, 84, 84, 84};
u8 autopilotModeX[5] = {112, 84, 108, 108, 84};
#else
u8 autopilotStartX[5] = {100, 84, 84, 84, 84};
u8 autopilotModeX[5] = {128, 84, 108, 108, 84};
#endif

/* UV, advance and signed vertical adjustment. The space entry
 * also gives the line height used for every caption sprite. */
u8 captionGlyphs[224][4] = {
    {0, 0, 3, 14}, {8, 0, 3, 0}, {16, 0, 4, 0}, {24, 0, 6, 0},
    {32, 0, 6, 0}, {40, 0, 8, 0}, {48, 0, 7, 0}, {56, 0, 3, 0},
    {64, 0, 4, 0}, {72, 0, 4, 0}, {80, 0, 4, 0}, {88, 0, 6, 0},
    {96, 0, 4, 0}, {104, 0, 4, 0}, {112, 0, 3, 0}, {120, 0, 4, 0},
    {128, 0, 6, 0}, {136, 0, 4, 0}, {144, 0, 6, 0}, {152, 0, 6, 0},
    {160, 0, 6, 0}, {168, 0, 6, 0}, {176, 0, 6, 0}, {184, 0, 6, 0},
    {192, 0, 6, 0}, {200, 0, 7, 0}, {208, 0, 3, 0}, {216, 0, 3, 0},
    {224, 0, 6, 0}, {232, 0, 6, 0}, {240, 0, 6, 0}, {248, 0, 6, 0},
    {0, 16, 8, 0}, {8, 16, 7, 0}, {16, 16, 7, 0}, {24, 16, 7, 0},
    {32, 16, 7, 0}, {40, 16, 6, 0}, {48, 16, 6, 0}, {56, 16, 8, 0},
    {64, 16, 7, 0}, {72, 16, 3, 0}, {80, 16, 6, 0}, {88, 16, 6, 0},
    {96, 16, 6, 0}, {104, 16, 8, 0}, {112, 16, 7, 0}, {120, 16, 8, 0},
    {128, 16, 6, 0}, {136, 16, 7, 0}, {144, 16, 7, 0}, {152, 16, 6, 0},
    {160, 16, 6, 0}, {168, 16, 7, 0}, {176, 16, 7, 0}, {184, 16, 8, 0},
    {192, 16, 7, 0}, {200, 16, 7, 0}, {208, 16, 7, 0}, {216, 16, 3, 0},
    {224, 16, 4, 0}, {232, 16, 3, 0}, {240, 16, 6, 0}, {248, 16, 5, 0},
    {120, 80, 3, 0}, {0, 32, 5, 0}, {8, 32, 5, 0}, {16, 32, 6, 0},
    {24, 32, 6, 0}, {32, 32, 5, 0}, {40, 32, 4, 0}, {48, 32, 6, 2},
    {56, 32, 6, 0}, {64, 32, 3, 0}, {72, 32, 4, 0}, {80, 32, 5, 0},
    {88, 32, 4, 0}, {96, 32, 8, 0}, {104, 32, 6, 0}, {112, 32, 6, 0},
    {120, 32, 6, 1}, {128, 32, 6, 1}, {136, 32, 4, 0}, {144, 32, 6, 0},
    {152, 32, 4, 0}, {160, 32, 5, 0}, {168, 32, 6, 0}, {176, 32, 8, 0},
    {184, 32, 5, 0}, {192, 32, 6, 1}, {200, 32, 5, 0}, {208, 32, 5, 0},
    {216, 32, 3, 0}, {224, 32, 5, 0}, {232, 32, 5, 0}, {240, 0, 0, 0},
    {0, 48, 0, 0}, {8, 48, 0, 0}, {16, 48, 0, 0}, {248, 64, 5, 0},
    {32, 48, 0, 0}, {112, 80, 8, 0}, {48, 48, 0, 0}, {56, 48, 0, 0},
    {64, 48, 0, 0}, {72, 48, 0, 0}, {0, 80, 7, 0}, {88, 48, 0, 0},
    {16, 80, 8, 0}, {104, 48, 0, 0}, {112, 48, 0, 0}, {120, 48, 0, 0},
    {128, 56, 0, 0}, {56, 80, 4, 0}, {64, 80, 4, 0}, {72, 80, 5, 0},
    {80, 80, 5, 0}, {104, 80, 4, 0}, {176, 56, 0, 0}, {184, 56, 0, 0},
    {192, 56, 0, 0}, {200, 56, 0, 0}, {8, 80, 6, 0}, {216, 56, 0, 0},
    {24, 80, 8, 0}, {232, 56, 0, 0}, {240, 56, 0, 0}, {32, 80, 7, 0},
    {0, 64, 0, 0}, {40, 80, 3, 0}, {16, 64, 0, 0}, {24, 64, 0, 0},
    {32, 64, 0, 0}, {40, 64, 0, 0}, {48, 64, 0, 0}, {56, 64, 0, 0},
    {64, 64, 0, 0}, {72, 64, 0, 0}, {80, 64, 0, 0}, {88, 80, 5, 0},
    {96, 64, 0, 0}, {104, 64, 0, 0}, {112, 64, 0, 0}, {120, 64, 0, 0},
    {128, 72, 0, 0}, {136, 72, 0, 0}, {144, 72, 0, 0}, {152, 72, 0, 0},
    {160, 72, 0, 0}, {168, 72, 0, 0}, {176, 72, 0, 0}, {184, 72, 0, 0},
    {192, 72, 0, 0}, {200, 72, 1, 0}, {208, 72, 0, 0}, {96, 80, 5, 0},
    {224, 72, 0, 0}, {232, 72, 0, 0}, {240, 72, 0, 0}, {48, 80, 6, 0},
    {248, 32, 8, 0}, {0, 48, 8, 0}, {8, 48, 8, 0}, {16, 48, 8, 0},
    {24, 48, 8, 0}, {32, 48, 8, 0}, {40, 48, 8, 0}, {48, 48, 8, 0},
    {56, 48, 6, 0}, {64, 48, 6, 0}, {72, 48, 6, 0}, {80, 48, 6, 0},
    {88, 48, 4, 0}, {96, 48, 4, 0}, {104, 48, 5, 0}, {112, 48, 5, 0},
    {120, 48, 7, 0}, {128, 48, 6, 0}, {136, 48, 7, 0}, {144, 48, 8, 0},
    {152, 48, 8, 0}, {160, 48, 8, 0}, {168, 48, 8, 0}, {176, 48, 6, 0},
#ifdef REGION_EUR
    {184, 48, 8, 0}, {192, 48, 7, 255}, {200, 48, 7, 255}, {208, 48, 7, 255},
#else
    {184, 48, 8, 0}, {192, 48, 7, 0}, {200, 48, 7, 0}, {208, 48, 7, 0},
#endif
#ifdef REGION_EUR
    {216, 48, 7, 255}, {224, 48, 6, 0}, {232, 48, 6, 0}, {240, 48, 6, 0},
#else
    {216, 48, 7, 0}, {224, 48, 6, 0}, {232, 48, 6, 0}, {240, 48, 6, 0},
#endif
    {0, 64, 6, 0}, {8, 64, 6, 0}, {16, 64, 6, 0}, {16, 64, 6, 0},
    {24, 64, 6, 0}, {32, 64, 5, 0}, {40, 64, 8, 0}, {48, 64, 6, 0},
    {56, 64, 6, 0}, {64, 64, 6, 0}, {72, 64, 6, 0}, {80, 64, 6, 0},
    {88, 64, 4, 0}, {96, 64, 4, 0}, {104, 64, 5, 0}, {112, 64, 5, 0},
    {120, 64, 6, 0}, {128, 64, 6, 0}, {136, 64, 6, 0}, {144, 64, 6, 0},
    {152, 64, 6, 0}, {160, 64, 7, 0}, {168, 64, 6, 0}, {176, 64, 6, 0},
    {184, 64, 8, 0}, {192, 64, 6, 0}, {200, 64, 6, 0}, {208, 64, 6, 0},
    {216, 64, 6, 0}, {224, 64, 5, 0}, {232, 64, 5, 0}, {240, 64, 5, 0},
};
#endif

MATRIX initialProjection = {
    {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}},
    {0, 0, 0}
};
