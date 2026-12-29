#include "common.h"
#include "ace3/mission_tables.h"

#ifndef REGION_INTERNATIONAL
u8 panelCueSlots[8] = {
    255, 2, 1, 0, 1, 3, 0, 255,
};

u8 missionCueSelectors[672] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 5, 4, 5, 3, 3, 4, 0, 5, 4, 4,
    3, 5, 3, 4, 4, 3, 0, 0, 5, 3, 3,
    0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 0,
    2, 5, 3, 1, 0, 3, 2, 1, 5, 5, 5,
    3, 5, 3, 5, 5, 3, 0, 0, 5, 3, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    4, 0, 4, 0, 4, 0, 4, 0, 0, 4, 4,
    5, 3, 5, 3, 5, 3, 0, 0, 5, 5, 5,
    0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    4, 4, 4, 0, 4, 0, 4, 0, 0, 4, 4,
    4, 3, 3, 4, 3, 3, 4, 0, 0, 4, 4,
    4, 3, 3, 3, 4, 3, 4, 0, 0, 3, 3,
    4, 4, 4, 3, 3, 3, 4, 0, 0, 4, 4,
    4, 4, 4, 4, 4, 0, 4, 0, 0, 4, 4,
    3, 4, 3, 4, 3, 3, 4, 0, 0, 3, 3,
    3, 3, 3, 3, 3, 3, 0, 0, 0, 3, 3,
    3, 3, 3, 3, 3, 3, 0, 0, 0, 3, 3,
    3, 3, 3, 3, 3, 3, 0, 0, 0, 3, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 2, 1, 2, 0, 2, 1, 0, 1, 1,
    1, 2, 2, 1, 1, 0, 2, 1, 0, 2, 2,
    1, 1, 1, 1, 1, 0, 0, 1, 0, 1, 1,
    2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    1, 2, 1, 0, 1, 0, 2, 1, 0, 1, 1,
    1, 0, 1, 0, 0, 0, 2, 1, 0, 1, 1,
    2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    1, 1, 1, 1, 1, 0, 0, 1, 0, 1, 1,
    2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    2, 0, 2, 2, 2, 0, 2, 0, 0, 2, 2,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 5, 0, 6, 0, 0, 5, 0, 0,
    5, 0, 6, 5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    5, 6, 5, 6, 6, 6, 0, 0, 5, 5, 5,
    0, 0, 0, 5, 6, 6, 0, 0, 0, 0, 6,
    6, 0, 6, 0, 6, 0, 0, 0, 0, 6, 6,
    6, 0, 6, 0, 6, 6, 0, 0, 0, 0, 0,
    6, 6, 6, 6, 6, 6, 0, 0, 0, 6, 6,
    6, 6, 6, 6, 6, 6, 0, 0, 0, 6, 6,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    5, 5, 0, 5, 0, 0, 0, 0, 5, 5, 5,
    5, 5, 5, 5, 5, 0, 0, 0, 5, 5, 5,
    5, 5, 5, 5, 5, 0, 0, 0, 5, 5, 5,
    0, 5, 0, 5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
};

u8 panelCueIds[4] = {
    109, 110, 115, 116,
};

s32 panelCueMasks[9] = {
    0x11111100, 0x01010100, 0x11111110,
    0x01010100, 0x10101010, 0x01010101,
    0x01010101, 0x00010000, 0x10101010,
};

u8 panelCueLabels[8] = {
    0, 4, 7, 8, 1, 2, 5, 0,
};

#endif

VECTOR groupOffsets[9] = {
    {-409600, 81920, 0, 0},
    {-409600, 81920, -409600, 0},
    {409600, 81920, -409600, 0},
    {-819200, 245760, -819200, 0},
    {0, 245760, -819200, 0},
    {819200, 245760, -819200, 0},
    {-409600, -81920, -1228800, 0},
    {0, -81920, -1228800, 0},
    {409600, -81920, -1228800, 0},
};

u8 groupOffsetIndices[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 2, 0, 0, 0, 0, 0},
    {0, 1, 2, 4, 0, 0, 0, 0},
    {0, 1, 2, 3, 5, 0, 0, 0},
    {0, 1, 2, 3, 4, 5, 0, 0},
    {0, 1, 2, 3, 4, 5, 7, 0},
    {0, 1, 2, 3, 4, 5, 6, 8},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

u16 groupRolls[10] = {
    62464, 63488, 2048, 7168, 8192,
    58368, 60416, 0, 5120, 0,
};

u8 groupRollIndices[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 2, 0, 0, 0, 0, 0},
    {0, 1, 2, 4, 0, 0, 0, 0},
    {0, 1, 2, 3, 5, 0, 0, 0},
    {0, 1, 2, 3, 4, 5, 0, 0},
    {0, 1, 2, 3, 4, 5, 7, 0},
    {0, 1, 2, 3, 4, 5, 6, 8},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

#ifdef REGION_INTERNATIONAL
u8 messageGlyphRects[35][4] = {
    {0, 160, 20, 20}, {20, 160, 20, 20}, {40, 160, 20, 20}, {60, 160, 20, 20},
    {80, 160, 20, 20}, {100, 160, 20, 20}, {120, 160, 20, 20}, {140, 160, 20, 20},
    {160, 160, 16, 20}, {176, 160, 20, 20}, {0, 182, 20, 20}, {20, 182, 20, 20},
    {40, 182, 22, 20}, {62, 182, 20, 20}, {82, 182, 20, 20}, {102, 182, 20, 20},
    {122, 182, 20, 20}, {142, 182, 20, 20}, {162, 182, 20, 20}, {0, 204, 20, 20},
    {20, 204, 20, 20}, {40, 204, 23, 20}, {64, 204, 23, 20}, {88, 204, 20, 20},
    {108, 204, 20, 20}, {128, 204, 20, 20}, {150, 204, 10, 20}, {160, 204, 9, 20},
    {170, 204, 19, 20}, {86, 226, 7, 12}, {184, 182, 9, 15}, {20, 226, 13, 12},
    {34, 226, 13, 12}, {48, 226, 18, 12}, {66, 226, 19, 12},
};
#else
u8 messageGlyphRects[39][4] = {
    {0, 160, 20, 22}, {20, 160, 20, 22}, {40, 160, 20, 22},
    {60, 160, 20, 22}, {80, 160, 20, 22}, {100, 160, 20, 22},
    {120, 160, 20, 22}, {140, 160, 20, 22}, {160, 160, 15, 22},
    {176, 160, 20, 22}, {0, 182, 20, 22}, {20, 182, 20, 22},
    {40, 182, 22, 22}, {62, 182, 20, 22}, {82, 182, 20, 22},
    {102, 182, 20, 22}, {122, 182, 20, 22}, {142, 182, 20, 22},
    {162, 182, 20, 22}, {0, 204, 21, 22}, {22, 204, 20, 22},
    {42, 204, 24, 22}, {66, 204, 22, 22}, {88, 204, 20, 22},
    {108, 204, 20, 22}, {128, 204, 21, 22}, {150, 204, 9, 22},
    {160, 204, 10, 22}, {170, 204, 19, 22}, {0, 226, 20, 22},
    {20, 226, 15, 22}, {36, 226, 20, 22}, {56, 226, 20, 22},
    {76, 226, 20, 22}, {96, 226, 20, 22}, {116, 226, 20, 22},
    {136, 226, 20, 22}, {156, 226, 20, 22}, {176, 226, 20, 22},
};
#endif

/* Europe gets the localized lines and timing from the current mission block. */
#ifndef REGION_EUR
#ifdef REGION_USA
u8 messageStreamCommands[8][12] = {
    {0x4F, 8}, {0x50, 8}, {0x51, 8}, {0x52, 8},
    {0x53, 8}, {0x54, 8}, {0x55, 8}, {0x56, 8},
};
#else
u8 messageStreamCommands[8][12] = {
    {9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {10, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {11, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {12, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {13, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {14, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {15, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {16, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};
#endif

extern const u8 displayText00[];
extern const u8 displayText01[];
extern const u8 displayText02[];
extern const u8 displayText03[];
extern const u8 displayText04[];
extern const u8 displayText05[];
extern const u8 displayText06[];
extern const u8 displayText07[];
extern const u8 displayText08[];
extern const u8 displayText09[];
extern const u8 displayText10[];
extern const u8 displayText11[];
extern const u8 displayText12[];
extern const u8 displayText13[];
extern const u8 displayText14[];
extern const u8 displayText15[];
extern const u8 displayText16[];
extern const u8 displayText17[];
extern const u8 displayText18[];
extern const u8 displayText19[];
extern const u8 displayText20[];
extern const u8 displayText21[];
extern const u8 displayText22[];
extern const u8 displayText23[];
extern const u8 displayText24[];
extern const u8 displayText25[];
extern const u8 displayText26[];
extern const u8 displayText27[];
extern const u8 displayText28[];
extern const u8 displayText29[];
extern const u8 displayText30[];
extern const u8 displayText31[];
extern const u8 displayText32[];
extern const u8 displayText33[];
extern const u8 displayText34[];
extern const u8 displayText35[];
extern const u8 displayText36[];
extern const u8 displayText37[];
extern const u8 displayText38[];
extern const u8 displayText39[];
extern const u8 displayText40[];
extern const u8 displayText41[];
extern const u8 displayText42[];
extern const u8 displayText43[];
extern const u8 displayText44[];
extern const u8 displayText45[];
extern const u8 displayText46[];
extern const u8 displayText47[];
extern const u8 displayText48[];
extern const u8 displayText49[];
extern const u8 displayText50[];
extern const u8 displayText51[];
extern const u8 displayText52[];
extern const u8 displayText53[];
extern const u8 displayText54[];
extern const u8 displayText55[];
extern const u8 displayText56[];
extern const u8 displayText57[];
extern const u8 displayText58[];
extern const u8 displayText59[];
extern const u8 displayText60[];
extern const u8 displayText61[];
extern const u8 displayText62[];

DisplayMessage displayMessages[DISPLAY_MESSAGE_COUNT] = {
    {1, 150, 0, 2, {{98, 100, displayText62}, {48, 120, displayText30}}, 77},
    {1, 150, 1, 2, {{98, 100, displayText62}, {120, 120, displayText61}}, 78},
    {1, 150, 2, 2, {{98, 100, displayText62}, {106, 120, displayText60}}, 79},
    {1, 60, 0, 2, {{68, 100, displayText29}, {122, 120, displayText59}}, 55},
    {1, 60, 1, 1, {{104, 100, displayText58}, {0, 0, displayText57}}, 82},
    {1, 60, 0, 2, {{102, 100, displayText56}, {102, 120, displayText55}}, 83},
    {1, 30, 1, 1, {{114, 100, displayText54}, {0, 0, displayText57}}, 75},
#ifdef REGION_USA
    {1, 30, 1, 1, {{78, 100, displayText28}, {0, 0, displayText57}}, 76},
#else
    {1, 30, 1, 1, {{80, 100, displayText28}, {0, 0, displayText57}}, 76},
#endif
    {1, 60, 0, 1, {{102, 100, displayText53}, {0, 0, displayText57}}, 111},
    {1, 60, 1, 1, {{76, 100, displayText27}, {0, 0, displayText57}}, 80},
    {1, 60, 0, 1, {{88, 100, displayText26}, {0, 0, displayText57}}, 81},
    {1, 60, 1, 1, {{96, 100, displayText52}, {0, 0, displayText57}}, 99},
    {2, 60, 1, 2, {{124, 100, displayText51}, {96, 120, displayText52}}, 0},
    {2, 60, 1, 2, {{102, 100, displayText50}, {96, 120, displayText52}}, 0},
    {1, 60, 0, 2, {{122, 100, displayText49}, {82, 120, displayText25}}, 100},
    {1, 60, 1, 2, {{60, 100, displayText24}, {88, 120, displayText23}}, 100},
    {1, 60, 1, 2, {{76, 100, displayText22}, {114, 120, displayText48}}, 99},
    {1, 60, 0, 1, {{94, 100, displayText47}, {0, 0, displayText57}}, 102},
    {1, 60, 0, 1, {{116, 100, displayText46}, {0, 0, displayText57}}, 100},
    {1, 60, 1, 1, {{104, 100, displayText45}, {0, 0, displayText57}}, 101},
    {2, 60, 1, 2, {{78, 100, displayText21}, {82, 120, displayText20}}, 1},
    {1, 60, 0, 2, {{70, 100, displayText19}, {104, 120, displayText58}}, 111},
    {1, 60, 1, 2, {{112, 100, displayText44}, {76, 120, displayText18}}, 99},
    {1, 60, 1, 2, {{86, 100, displayText17}, {46, 120, displayText16}}, 101},
    {1, 60, 1, 2, {{124, 100, displayText43}, {86, 120, displayText15}}, 102},
    {0, 60, 1, 1, {{90, 100, displayText14}, {0, 0, displayText57}}, 0},
    {0, 60, 1, 1, {{102, 100, displayText42}, {0, 0, displayText57}}, 0},
    {1, 60, 1, 1, {{84, 100, displayText13}, {0, 0, displayText57}}, 99},
    {1, 60, 0, 2, {{98, 100, displayText41}, {84, 120, displayText12}}, 99},
    {1, 60, 1, 1, {{96, 100, displayText40}, {0, 0, displayText57}}, 103},
    {1, 60, 1, 2, {{114, 100, displayText39}, {74, 120, displayText11}}, 99},
    {1, 60, 0, 2, {{56, 100, displayText10}, {74, 120, displayText09}}, 99},
    {1, 60, 0, 1, {{96, 100, displayText38}, {0, 0, displayText57}}, 99},
    {0, 60, 1, 1, {{100, 100, displayText37}, {0, 0, displayText57}}, 0},
    {1, 60, 1, 2, {{86, 100, displayText17}, {36, 120, displayText08}}, 100},
    {1, 60, 1, 1, {{94, 100, displayText36}, {0, 0, displayText57}}, 99},
    {1, 60, 0, 1, {{122, 100, displayText35}, {0, 0, displayText57}}, 101},
    {1, 60, 0, 2, {{68, 100, displayText07}, {86, 120, displayText06}}, 102},
    {1, 60, 1, 2, {{94, 100, displayText34}, {64, 120, displayText05}}, 101},
    {1, 60, 1, 2, {{56, 100, displayText04}, {112, 120, displayText33}}, 102},
    {1, 60, 1, 1, {{68, 100, displayText03}, {0, 0, displayText57}}, 99},
    {2, 60, 2, 2, {{96, 100, displayText52}, {106, 120, displayText60}}, 2},
    {2, 60, 2, 2, {{102, 100, displayText45}, {106, 120, displayText60}}, 3},
    {2, 60, 1, 2, {{96, 100, displayText40}, {82, 120, displayText20}}, 4},
    {2, 60, 2, 2, {{96, 100, displayText40}, {106, 120, displayText60}}, 5},
    {1, 60, 0, 1, {{106, 100, displayText32}, {0, 0, displayText57}}, 98},
    {1, 60, 1, 1, {{82, 100, displayText02}, {0, 0, displayText57}}, 98},
    {2, 60, 1, 1, {{72, 100, displayText01}, {0, 0, displayText57}}, 6},
    {2, 60, 2, 2, {{112, 100, displayText33}, {106, 120, displayText60}}, 7},
    {1, 60, 1, 1, {{88, 100, displayText23}, {0, 0, displayText57}}, 112},
    {0, 60, 1, 2, {{56, 100, displayText31}, {106, 120, displayText00}}, 0},
    {1, 60, 1, 2, {{96, 100, displayText38}, {82, 120, displayText20}}, 98},
#if DISPLAY_MESSAGE_COUNT == 54
    {1, 60, 0, 1, {{102, 100, displayText53}, {0, 0, displayText57}}, 99},
    {1, 60, 0, 1, {{122, 100, displayText35}, {0, 0, displayText57}}, 100},
#endif
};

#endif

u8 objectEventMasks[4] = {
    17, 33, 34, 49,
};
