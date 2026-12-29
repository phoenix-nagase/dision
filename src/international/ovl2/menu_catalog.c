#include "ovl2/international_equipment.h"
#include "ovl2/international_menu.h"

/* The title and in-game menus keep separate copies of the same catalog.
 * Mission and aircraft display names share four strings in each overlay. */
extern char menuMissionName0[];
extern char menuMissionName1[];
extern char menuMissionName2[];
extern char menuMissionName3[];
extern char menuMissionName4[];
extern char menuMissionName5[];
extern char menuMissionName6[];
extern char menuMissionName7[];
extern char menuMissionName8[];
extern char menuMissionName9[];
extern char menuMissionName10[];
extern char menuMissionName11[];
extern char menuMissionName12[];
extern char menuMissionName13[];
extern char menuMissionName14[];
extern char menuMissionName15[];
extern char menuMissionName16[];
extern char menuMissionName17[];
extern char menuMissionName18[];
extern char menuMissionName19[];
extern char menuMissionName20[];
extern char menuMissionName21[];
extern char menuMissionName22[];
extern char menuMissionName23[];
extern char menuMissionName24[];
extern char menuMissionName25[];
extern char menuMissionName26[];
extern char menuMissionName27[];
extern char menuMissionName28[];
extern char menuMissionName29[];
extern char menuMissionName30[];
extern char menuMissionName31[];
extern char menuMissionName32[];
extern char menuMissionName33[];
extern char menuMissionName34[];
extern char menuMissionName35[];
extern char menuMissionName36[];
extern char menuMissionName37[];
extern char menuMissionName38[];
extern char menuMissionName39[];
extern char menuMissionName40[];

extern char menuAircraftName0[];
extern char menuAircraftDetail0[];
extern char menuAircraftName1[];
extern char menuAircraftDetail1[];
extern char menuAircraftName2[];
extern char menuAircraftDetail2[];
extern char menuAircraftName3[];
extern char menuAircraftDetail3[];
extern char menuAircraftName4[];
extern char menuAircraftDetail4[];
extern char menuAircraftName5[];
extern char menuAircraftDetail5[];
extern char menuAircraftName6[];
extern char menuAircraftDetail6[];
extern char menuAircraftName7[];
extern char menuAircraftDetail7[];
extern char menuAircraftName8[];
extern char menuAircraftDetail8[];
extern char menuAircraftName9[];
extern char menuAircraftDetail9[];
extern char menuAircraftName10[];
extern char menuAircraftDetail10[];
extern char menuAircraftName11[];
extern char menuAircraftDetail11[];
extern char menuAircraftName12[];
extern char menuAircraftDetail12[];
extern char menuAircraftName13[];
extern char menuAircraftDetail13[];
extern char menuAircraftName14[];
extern char menuAircraftDetail14[];
extern char menuAircraftName15[];
extern char menuAircraftDetail15[];
extern char menuAircraftName16[];
extern char menuAircraftName17[];
extern char menuAircraftDetail17[];
extern char menuAircraftName18[];
extern char menuAircraftName19[];
extern char menuAircraftName20[];

MenuAircraft menuAircraftTable[21] = {
    {1, {6, 5, 3, 5, 8}, {1575, 1050, 640, 18144, 3776},
     1, 2, 0, 0, 1, 0, 0, 99, menuAircraftName0, menuAircraftDetail0},
    {2, {8, 6, 4, 6, 5}, {1732, 1136, 473, 18000, 3821},
     2, 2, 0, 0, 0, 0, 0, 3, menuAircraftName1, menuAircraftDetail1},
    {3, {4, 5, 8, 6, 8}, {1831, 1362, 488, 29937, 3153},
     2, 1, 0, 0, 0, 0, 0, 6, menuAircraftName2, menuAircraftDetail2},
    {4, {6, 6, 6, 8, 5}, {1508, 945, 536, 11372, 3927},
     1, 2, 0, 0, 5, 0, 0, 99, menuAircraftName3, menuAircraftDetail3},
    {5, {8, 7, 8, 6, 2}, {2048, 1260, 410, 8098, 3992},
     1, 1, 0, 0, 0, 0, 0, 13, menuAircraftName4, menuAircraftDetail4},
    {6, {2, 8, 12, 2, 12}, {1813, 2060, 290, 25013, 2026},
     3, 3, 0, 0, 0, 0, 0, 18, menuAircraftName5, menuAircraftDetail5},
    {7, {12, 5, 3, 6, 12}, {1651, 1043, 536, 15772, 3979},
     1, 1, 0, 0, 0, 0, 1, 8, menuAircraftName6, menuAircraftDetail6},
    {8, {10, 7, 6, 8, 8}, {1943, 1305, 563, 36740, 4080},
     3, 2, 0, 0, 14, 0, 1, 99, menuAircraftName7, menuAircraftDetail7},
    {9, {8, 8, 15, 8, 8}, {1892, 1356, 505, 27200, 3681},
     2, 2, 1, 0, 18, 0, 1, 99, menuAircraftName8, menuAircraftDetail8},
    {10, {4, 7, 14, 10, 12}, {1372, 1097, 351, 22680, 2981},
     1, 1, 1, 0, 0, 0, 1, 21, menuAircraftName9, menuAircraftDetail9},
    {11, {10, 11, 10, 10, 8}, {2210, 1470, 632, 34420, 3803},
     2, 4, 1, 0, 23, 0, 2, 99, menuAircraftName10, menuAircraftDetail10},
    {12, {10, 12, 8, 12, 8}, {2052, 1320, 450, 9057, 4129},
     1, 1, 1, 0, 0, 0, 2, 6, menuAircraftName11, menuAircraftDetail11},
    {13, {12, 12, 14, 4, 12}, {2256, 820, 221, 12022, 3767},
     2, 3, 1, 0, 0, 0, 2, 10, menuAircraftName12, menuAircraftDetail12},
    {14, {10, 14, 8, 15, 12}, {2260, 1670, 640, 34900, 4153},
     2, 4, 1, 0, 26, 0, 2, 99, menuAircraftName13, menuAircraftDetail13},
    {15, {15, 14, 12, 10, 8}, {2066, 1380, 490, 10040, 4290},
     2, 4, 1, 0, 0, 0, 2, 18, menuAircraftName14, menuAircraftDetail14},
    {16, {12, 15, 10, 12, 12}, {1951, 1320, 280, 32116, 3802},
     2, 4, 1, 0, 30, 0, 3, 99, menuAircraftName15, menuAircraftDetail15},
    {17, {15, 5, 6, 2, 12}, {3165, 1694, 564, 78020, 4883},
     3, 5, 0, 0, 12, 1, 1, 99, menuAircraftName16, menuMissionName19},
    {18, {4, 5, 8, 14, 15}, {3016, 1074, 490, 60280, 3981},
     3, 6, 0, 0, 16, 1, 1, 99, menuAircraftName17, menuAircraftDetail17},
    {19, {15, 13, 4, 15, 15}, {1718, 2995, 372, 30218, 4634},
     3, 4, 1, 0, 0, 1, 4, 99, menuAircraftName18, menuMissionName36},
    {20, {15, 13, 4, 15, 15}, {1720, 3011, 382, 39940, 4693},
     3, 4, 1, 0, 0, 1, 4, 99, menuAircraftName19, menuMissionName32},
    {21, {15, 15, 10, 14, 12}, {3036, 1714, 625, 60100, 4264},
     3, 4, 1, 0, 0, 1, 4, 99, menuAircraftName20, menuMissionName34},
};

MenuLoadout menuLoadouts[21] = {
    {1, 1, 1, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {2, 1, 1, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {3, 2, 2, 0, 2, {0, 1, 0, 0}, {1, 2, 0, 0}},
    {4, 2, 1, 1, 0, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {5, 1, 1, 1, 0, {1, 0, 0, 0}, {0, 0, 0, 0}},
    {6, 1, 3, 2, 2, {2, 0, 0, 0}, {1, 2, 3, 0}},
    {11, 2, 1, 0, 0, {0, 2, 0, 0}, {0, 0, 0, 0}},
    {14, 3, 2, 2, 0, {0, 1, 2, 0}, {0, 3, 0, 0}},
    {7, 2, 1, 0, 2, {0, 1, 0, 0}, {2, 0, 0, 0}},
    {8, 2, 3, 0, 0, {0, 2, 0, 0}, {0, 1, 3, 0}},
    {9, 2, 1, 1, 0, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {10, 2, 2, 0, 2, {0, 2, 0, 0}, {1, 2, 0, 0}},
    {16, 3, 3, 2, 0, {0, 1, 2, 0}, {0, 1, 3, 0}},
    {12, 2, 1, 3, 0, {1, 3, 0, 0}, {0, 0, 0, 0}},
    {13, 2, 2, 3, 2, {2, 3, 0, 0}, {1, 2, 0, 0}},
    {15, 3, 2, 3, 0, {1, 2, 3, 0}, {0, 3, 0, 0}},
    {17, 2, 3, 1, 0, {0, 1, 0, 0}, {0, 1, 3, 0}},
    {18, 1, 1, 5, 4, {5, 0, 0, 0}, {4, 0, 0, 0}},
    {19, 1, 3, 4, 3, {4, 0, 0, 0}, {1, 2, 3, 0}},
    {20, 1, 3, 4, 3, {4, 0, 0, 0}, {1, 2, 3, 0}},
    {21, 3, 3, 2, 3, {0, 1, 2, 0}, {1, 2, 3, 0}},
};

MenuWeapon menuGuns[7] = {
    {0, {5, 13, 6}, 1},
    {1, {8, 12, 4}, 1},
    {2, {14, 9, 6}, 1},
    {3, {6, 13, 8}, 2},
    {4, {15, 0, 15}, 2},
    {5, {10, 12, 10}, 2},
    {6, {0, 0, 0}, 0},
};

MenuWeapon menuMissiles[8] = {
    {0, {8, 8, 13}, 1},
    {1, {8, 13, 4}, 1},
    {2, {12, 8, 2}, 1},
    {3, {2, 6, 6}, 1},
    {4, {8, 8, 13}, 2},
    {5, {15, 6, 15}, 2},
    {6, {15, 6, 0}, 1},
    {7, {15, 6, 0}, 2},
};

MenuMissionTable menuMissions = {{
    {
        {0, 0, 0, 4, 73, menuMissionName0},
        {1, 1, 1, 0, 74, menuMissionName1},
        {2, 2, 2, 0, 75, menuMissionName2},
        {3, 3, 3, 0, 76, menuMissionName3},
        {4, 4, 4, 0, 77, menuMissionName4},
        {5, 20, 5, 0, 78, menuMissionName5},
        {6, 22, 6, 0, 79, menuMissionName6},
        {7, 8, 7, 0, 80, menuMissionName7},
        {8, 21, 8, 0, 81, menuMissionName8},
        {9, 23, 9, 0, 82, menuMissionName9},
        {10, 6, 10, 0, 83, menuMissionName10},
        {11, 9, 11, 0, 84, menuMissionName11},
        {12, 25, 12, 1, 85, menuMissionName12},
        {13, 28, 13, 1, 86, menuMissionName13},
        {14, 11, 14, 1, 87, menuMissionName14},
        {15, 41, 15, 1, 88, menuMissionName15},
        {16, 56, 16, 1, 89, menuMissionName16},
        {17, 42, 16, 1, 89, menuMissionName16},
        {18, 12, 17, 1, 90, menuMissionName17},
        {19, 13, 18, 1, 91, menuMissionName18},
        {20, 10, 19, 1, 92, menuMissionName19},
        {21, 29, 20, 1, 93, menuMissionName20},
        {22, 51, 21, 1, 94, menuMissionName21},
        {23, 14, 22, 2, 95, menuMissionName22},
        {24, 30, 23, 2, 96, menuMissionName23},
        {25, 15, 24, 2, 97, menuMissionName24},
        {26, 18, 25, 2, 98, menuMissionName25},
        {27, 43, 26, 2, 99, menuMissionName26},
        {28, 44, 27, 2, 100, menuMissionName27},
        {29, 45, 28, 2, 101, menuMissionName28},
        {30, 50, 29, 2, 102, menuMissionName29},
        {31, 46, 30, 3, 103, menuMissionName30},
        {32, 55, 31, 3, 104, menuMissionName31},
        {33, 47, 32, 3, 105, menuMissionName32},
        {34, 32, 33, 3, 106, menuMissionName33},
        {35, 33, 34, 3, 107, menuMissionName34},
        {36, 39, 35, 3, 108, menuMissionName35},
        {37, 58, 35, 3, 108, menuMissionName35},
        {38, 59, 35, 3, 108, menuMissionName35},
        {39, 34, 36, 4, 109, menuMissionName36},
        {40, 54, 36, 4, 109, menuMissionName36},
    },
    {menuMissionName37, menuMissionName38, menuMissionName39, menuMissionName40}
}};

/* Each image is followed by its palette. Widths count VRAM words. */
RECT menuBackupRects[3][2] = {
    {{512, 0, 64, 154}, {768, 500, 256, 1}},
    {{477, 212, 13, 10}, {384, 13, 16, 1}},
    {{448, 220, 26, 8}, {416, 50, 16, 1}}
};

u32 menuStageMap[32] = {
    0x00000000, 0x00000000, 0x000000C0, 0x000001E0,
    0x000003F0, 0x00004FE0, 0x000047F0, 0x00008FE0,
    0x00001FE0, 0x00000FC0, 0x00004FC0, 0x0000DFC0,
    0x0000FFF0, 0x0000FFF0, 0x00007FF8, 0x0000FFF0,
    0x0000FFF4, 0x0008FFF4, 0x000FFFFE, 0x000FFF03,
    0x0003FF93, 0x0003FF8B, 0x00007F96, 0x00007FF2,
    0x00001FE8, 0x00006FC0, 0x000061C0, 0x00044F08,
    0x0003071C, 0x00035038, 0x00001810, 0x00000020,
};

/* Indexed by stage ID, including the unused slots. */
MenuStageBit menuStageBits[64] = {
    {5, 5}, {24, 11}, {18, 10}, {14, 13}, {30, 12}, {18, 10},
    {11, 9}, {24, 11}, {9, 14}, {5, 5}, {14, 4}, {23, 20},
    {15, 8}, {14, 13}, {24, 11}, {21, 7}, {27, 5}, {24, 11},
    {24, 11}, {5, 5}, {18, 10}, {31, 10}, {24, 11}, {19, 15},
    {5, 5}, {14, 4}, {23, 20}, {23, 20}, {7, 7}, {26, 6},
    {30, 7}, {30, 7}, {24, 2}, {21, 7}, {21, 7}, {21, 7},
    {27, 12}, {24, 11}, {27, 12}, {27, 12}, {14, 4}, {23, 20},
    {23, 20}, {30, 8}, {14, 4}, {24, 11}, {30, 7}, {24, 2},
    {21, 7}, {5, 5}, {21, 7}, {25, 4}, {25, 4}, {24, 2},
    {5, 5}, {24, 2}, {23, 20}, {5, 5}, {5, 5}, {48, 48},
    {5, 5}, {5, 5}, {5, 5}, {5, 5},
};
