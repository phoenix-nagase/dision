#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    int flags;
    short f4[4], fC[4], x[4], y[4];
} MenuPanel;
extern MenuPanel *menuPanel;
extern u_long *getMenuDrawTable(void);
extern void func_800D1880(int);
extern int func_800D197C(int, u_long *);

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

void initMenuPanel(void)
{
    int i;

    menuPanel->flags = 0;
    menuPanel->x[0] = 48;
    menuPanel->y[0] = 131;
    menuPanel->x[1] = 86;
    menuPanel->y[1] = 88;
    menuPanel->x[2] = 124;
    menuPanel->y[2] = 131;
    menuPanel->x[3] = 162;
    menuPanel->y[3] = 88;
    for (i = 0; i < 4; i++) {
        menuPanel->fC[i] = 0xE00;
        menuPanel->f4[i] = 0;
    }
}

int drawMenuPanel(int packet, int arg, int enabled)
{
    u_long *ot = getMenuDrawTable();

    if (enabled == 1)
        menuPanel->flags |= 1;
    else
        menuPanel->flags &= ~1;
    ot += 15;
    func_800D1880(arg);
    packet = func_800D197C(packet, ot);
    return packet;
}

int menuMissionIndexAt(int slot)
{
    return menuMissions.data.rows[slot].index;
}

int menuMissionIndex(int slot)
{
    int i;

    for (i = 0; i < 41; i++) {
        if (menuMissions.data.rows[i].slot == slot)
            return menuMissions.data.rows[i].index;
    }
    /* Retail reads byte two of the following name pointer on a miss. */
    return menuMissions.lookup[i].index;
}

int menuMissionSlot(int index)
{
    int i;

    for (i = 0; i < 41; i++) {
        if (menuMissions.data.rows[i].index == index)
            return menuMissions.data.rows[i].slot;
    }
    return menuMissions.data.rows[0].slot;
}

int menuMissionStage(int slot)
{
    return menuMissions.data.rows[slot].stage;
}

int menuMissionFile(int slot)
{
    int i;

    if ((((GameDisplayState *)gameDisplayState)->menuModeFlags & 0x50) == 0x50)
        return 110;
    for (i = 0; i < 41; i++) {
        if (menuMissions.data.rows[i].slot == slot)
            return menuMissions.data.rows[i].file;
    }
    return menuMissions.data.rows[0].file;
}

int menuMissionGroup(int slot)
{
    return menuMissions.data.rows[slot].group;
}
