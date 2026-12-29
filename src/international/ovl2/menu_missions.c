#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

extern u_long *getMenuDrawTable(void);
extern void stepMenuPanel(int);
extern int drawMenuPanelQuads(int, u_long *);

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
        menuPanel->angle[i] = 0xE00;
        menuPanel->speed[i] = 0;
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
    stepMenuPanel(arg);
    packet = drawMenuPanelQuads(packet, ot);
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
