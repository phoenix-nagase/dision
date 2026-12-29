#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_equipment.h"

extern int menuMissionIndex(int);
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);

extern DVECTOR menuRadarPoints[6];
extern int sprintf(char *, const char *, ...);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);

extern MenuLoadout menuLoadouts[21];
extern MenuWeapon menuGuns[7], menuMissiles[8];
extern int playGameSample(int);
extern MenuAircraft menuAircraftTable[21];

#define PAGE menuPage2
#define DISPLAY ((GameDisplayState *)gameDisplayState)

void buildMenuAircraftList(void)
{
    u8 *available = PAGE->available;
    u8 mission = menuMissionIndex(DISPLAY->missionSlot);
    u8 *entries;
    int i;

    entries = DISPLAY->menuModeFlags & 16 ? MENU_RECORDS->stageEntryFlags : MENU_RECORDS->slotEntryFlags;
    for (i = 0; i < 24; i++)
        available[i] = 0;
    if (mission == 12 || mission == 19) {
        available[17] = 1;
        DISPLAY->stageEntryId = 17;
    } else if (mission == 16) {
        available[18] = 1;
        DISPLAY->stageEntryId = 18;
    } else {
        for (i = 0; i < 24; i++) {
            if (i == 17)
                continue;
            if (i == 18)
                continue;
            if (entries[i] == 1)
                available[i] = 1;
        }
        if (!available[DISPLAY->stageEntryId]) {
            for (i = 0; i < 24; i++) {
                if (available[i] == 1) {
                    DISPLAY->stageEntryId = i;
                    break;
                }
            }
        }
    }
}

#define BLEND(field, ticks) (from->field + (to->field - from->field) * frame / (ticks))

void stepMenuAircraftStats(void)
{
    if (PAGE->flags & 1) {
        MenuAircraft *from = &PAGE->from;
        MenuAircraft *out = &PAGE->current;
        MenuAircraft *to = &PAGE->target;
        int frame = PAGE->frame;

        out->id = to->id;
        out->bars[0] = BLEND(bars[0], 50);
        out->bars[1] = BLEND(bars[1], 50);
        out->bars[2] = BLEND(bars[2], 50);
        out->bars[3] = BLEND(bars[3], 50);
        out->bars[4] = BLEND(bars[4], 50);
        out->stats[0] = BLEND(stats[0], 50);
        out->stats[1] = BLEND(stats[1], 50);
        out->stats[2] = BLEND(stats[2], 50);
        out->stats[3] = BLEND(stats[3], 50);
        out->stats[4] = BLEND(stats[4], 50);
        out->labelA = to->labelA;
        out->labelB = to->labelB;
        out->labelC = to->labelC;
        if (frame < 50)
            PAGE->frame++;
        else {
            PAGE->frame = 0;
            PAGE->flags &= ~1;
        }
    }
}

void stepMenuWeaponStats(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (PAGE->motion[i] & 1) {
            MenuWeapon *from = &PAGE->previous[i];
            MenuWeapon *out = &PAGE->weapon[i];
            MenuWeapon *to = &PAGE->next[i];
            int frame = PAGE->blend[i];

            out->id = to->id;
            out->bars[0] = BLEND(bars[0], 10);
            out->bars[1] = BLEND(bars[1], 10);
            out->bars[2] = BLEND(bars[2], 10);
            out->label = to->label;
            if (frame < 10)
                PAGE->blend[i]++;
            else {
                PAGE->blend[i] = 0;
                PAGE->motion[i] &= ~1;
            }
        }
    }
}

void stepMenuWeaponLabels(void)
{
    int i, start, motion, x;

    for (i = 0; i < 7; i++)
        setMenuDrawValue(i + 9, 0);
    for (i = 0; i < 8; i++)
        setMenuDrawValue(i + 16, 0);
    for (i = 0; i < 2; i++) {
        if (PAGE->motion[i] & 6) {
            if (PAGE->scroll[i] < 10)
                PAGE->scroll[i]++;
            else {
                PAGE->scroll[i] = 0;
                PAGE->motion[i] &= ~6;
            }
        }
        x = PAGE->scroll[i] * 5;
        motion = PAGE->motion[i];
        if (!i)
            start = 9;
        else if (i == 1)
            start = 16;
        else
            start = 0;
        if (motion & 6) {
            setMenuDrawValue(PAGE->previous[i].id + start, 1);
            setMenuDrawValue(PAGE->next[i].id + start, 1);
            if (motion & 2) {
                setMenuDrawOffset(PAGE->previous[i].id + start, x, 0);
                setMenuDrawOffset(PAGE->next[i].id + start, x - 50, 0);
            } else if (motion & 4) {
                setMenuDrawOffset(PAGE->previous[i].id + start, -x, 0);
                setMenuDrawOffset(PAGE->next[i].id + start, -x + 50, 0);
            }
        } else {
            setMenuDrawValue(PAGE->weapon[i].id + start, 1);
        }
    }
    if (PAGE->flags & 0x80000) {
        clearMenuLabels();
        if (!PAGE->row)
            enableMenuLabel(PAGE->weapon[0].id + 170, 1);
        else if (PAGE->row == 1)
            enableMenuLabel(PAGE->weapon[1].id + 177, 1);
        setMenuDrawValue(7, PAGE->weapon[PAGE->row].label);
    }
}

void scaleMenuAircraftBars(MenuAircraft *item)
{
    item->bars[0] *= 16;
    item->bars[1] *= 16;
    item->bars[2] *= 16;
    item->bars[3] *= 16;
    item->bars[4] *= 16;
}

void scaleMenuWeaponBars(MenuWeapon *item)
{
    item->bars[0] *= 16;
    item->bars[1] *= 16;
    item->bars[2] *= 16;
}

void updateMenuWeaponArrows(int gun, int missile)
{
    u8 *guns = PAGE->enabled[0];
    u8 *missiles = PAGE->enabled[1];
    int i;

    PAGE->flags &= ~0xF00;
    for (i = gun + 1; i < 8; i++)
        if (guns[i] == 1)
            PAGE->flags |= 0x200;
    for (i = gun - 1; i >= 0; i--)
        if (guns[i] == 1)
            PAGE->flags |= 0x100;
    for (i = missile + 1; i < 8; i++)
        if (missiles[i] == 1)
            PAGE->flags |= 0x800;
    for (i = missile - 1; i >= 0; i--)
        if (missiles[i] == 1)
            PAGE->flags |= 0x400;
    if (PAGE->flags & 0x100)
        setMenuDrawValue(1, 2);
    else
        setMenuDrawValue(1, 0);
    if (PAGE->flags & 0x200)
        setMenuDrawValue(2, 2);
    else
        setMenuDrawValue(2, 0);
    if (PAGE->flags & 0x400)
        setMenuDrawValue(3, 2);
    else
        setMenuDrawValue(3, 0);
    if (PAGE->flags & 0x800)
        setMenuDrawValue(4, 2);
    else
        setMenuDrawValue(4, 0);
    setMenuDrawValue(5, PAGE->row + 1);
    setMenuDrawValue(6, 2);
    if (PAGE->flags & 0xF010) {
        if (PAGE->flags & 0x1000)
            setMenuDrawValue(1, 1);
        if (PAGE->flags & 0x2000)
            setMenuDrawValue(2, 1);
        if (PAGE->flags & 0x4000)
            setMenuDrawValue(3, 1);
        if (PAGE->flags & 0x8000)
            setMenuDrawValue(4, 1);
        if (PAGE->flags & 16)
            setMenuDrawValue(6, 1);
        if (PAGE->flash < 10)
            PAGE->flash++;
        else {
            PAGE->flash = 0;
            PAGE->flags &= ~0xF010;
        }
    }
}

int drawMenuRadarAxes(int packet, u_long *ot)
{
    LINE_F2 *line;
    DVECTOR *points = menuRadarPoints;
    int x = PAGE->offset[0];
    int i;

    for (i = 1; i < 6; i++) {
        int center = 236 + x;

        line = (LINE_F2 *)packet;
        packet += sizeof(LINE_F2);
        setLineF2(line);
        line->r0 = 64;
        line->g0 = 64;
        line->b0 = 64;
        line->x0 = points[0].vx + center;
        line->y0 = points[0].vy + 308;
        line->x1 = points[i].vx + center;
        line->y1 = points[i].vy + 308;
        addPrim(ot, line);
    }
    for (i = 0; i < 5; i++) {
        DVECTOR *rim = menuRadarPoints + 1;
        DVECTOR *end = &rim[(i + 1) % 5];
        int center;

        line = (LINE_F2 *)packet;
        packet += sizeof(LINE_F2);
        setLineF2(line);
        center = x + 236;
        line->r0 = 64;
        line->g0 = 64;
        line->b0 = 64;
        line->x0 = rim[i].vx + center;
        line->y0 = rim[i].vy + 308;
        line->x1 = end->vx + center;
        line->y1 = end->vy + 308;
        addPrim(ot, line);
    }
    return packet;
}

int drawMenuRadarFill(int packet, u_long *ot)
{
    MenuAircraft *plane = &PAGE->current;
    int x = PAGE->offset[0];
    DVECTOR *points = menuRadarPoints;
    int values[5];
    int i;

    values[0] = plane->bars[0];
    values[1] = plane->bars[1];
    values[2] = plane->bars[4];
    values[3] = plane->bars[2];
    values[4] = plane->bars[3];
    for (i = 0; i < 5; i++) {
        DVECTOR *rim = &menuRadarPoints[1];
        DVECTOR *start = rim + i;
        DVECTOR *end = rim + (i + 1) % 5;
        int center = x + 236;
        int a = values[i];
        int b = values[(i + 1) % 5];
        POLY_F3 *poly = (POLY_F3 *)packet;

        packet += sizeof(POLY_F3);
        setPolyF3(poly);
        poly->r0 = 207;
        poly->g0 = 139;
        poly->b0 = 23;
        poly->x0 = points[0].vx + center;
        poly->y0 = points[0].vy + 308;
        poly->x1 = start->vx * a / 240 + center;
        poly->y1 = start->vy * a / 240 + 308;
        poly->x2 = end->vx * b / 240 + center;
        poly->y2 = end->vy * b / 240 + 308;
        addPrim(ot, poly);
    }
    return packet;
}

int drawMenuAircraftNumbers(int packet, u_long *ot)
{
    MenuAircraft *plane = &PAGE->current;
    char text[80];
    int x = PAGE->offset[1];
    int font = 23;

    if (PAGE->flags & 0x80000)
        font = 24;
    sprintf(text, "%2d.%2d", plane->stats[1] / 100, plane->stats[1] % 100);
    if (text[3] == ' ')
        text[3] = '0';
    packet = drawMenuText(font, text, ot, packet, x + 78, 249, 0x808080);
    sprintf(text, "%2d.%2d", plane->stats[0] / 100, plane->stats[0] % 100);
    if (text[3] == ' ')
        text[3] = '0';
    packet = drawMenuText(font, text, ot, packet, x + 78, 261, 0x808080);
    sprintf(text, "%2d.%2d", plane->stats[2] / 100, plane->stats[2] % 100);
    if (text[3] == ' ')
        text[3] = '0';
    packet = drawMenuText(font, text, ot, packet, x + 78, 273, 0x808080);
    sprintf(text, "%5d", plane->stats[3]);
    packet = drawMenuText(font, text, ot, packet, x + 78, 285, 0x808080);
    sprintf(text, "%5d", plane->stats[4]);
    packet = drawMenuText(font, text, ot, packet, x + 68, 297, 0x808080);

    clearMenuLabels();
    if (plane->labelB)
        enableMenuLabel(plane->labelB + 163, 1);
    return packet;
}

int drawMenuWeaponBars(int packet, u_long *ot)
{
    MenuWeapon *item = &PAGE->weapon[PAGE->row];
    int x = PAGE->offset[3] + 266;
    TILE *bar;

    bar = (TILE *)packet;
    packet += sizeof(TILE);
    setTile(bar);
    bar->x0 = x;
    bar->y0 = 314;
    bar->w = item->bars[0] * 38 / 240;
    bar->h = 8;
    bar->r0 = 229;
    bar->g0 = 229;
    bar->b0 = 213;
    addPrim(ot, bar);

    bar = (TILE *)packet;
    packet += sizeof(TILE);
    setTile(bar);
    bar->x0 = x;
    bar->y0 = 333;
    bar->w = item->bars[1] * 38 / 240;
    bar->h = 8;
    bar->r0 = 229;
    bar->g0 = 229;
    bar->b0 = 213;
    addPrim(ot, bar);

    bar = (TILE *)packet;
    packet += sizeof(TILE);
    setTile(bar);
    bar->x0 = x;
    bar->y0 = 352;
    bar->w = item->bars[2] * 38 / 240;
    bar->h = 8;
    bar->r0 = 229;
    bar->g0 = 229;
    bar->b0 = 213;
    addPrim(ot, bar);

    return packet;
}

int drawMenuEquipment(int packet, u_long *ot)
{
    packet = drawMenuRadarAxes(packet, ot);
    packet = drawMenuRadarFill(packet, ot);
    packet = drawMenuAircraftNumbers(packet, ot);
    return drawMenuWeaponBars(packet, ot);
}

void requestMenuAircraftImage(void)
{
    if (!(PAGE->flags & 0x10000)) {
        PAGE->flags &= ~0x20000;
        PAGE->flags |= 0x10000;
    }
}

void stepMenuAircraftImage(void)
{
    if (PAGE->flags & 0x10000) {
        if (PAGE->imageFrame < 25)
            PAGE->imageFrame++;
        else {
            MenuAircraft *plane = &PAGE->current;

            uploadMenuTim(menuFrame->f200AC, PAGE->index, 14368, &PAGE->area, 1);
            uploadMenuTim(menuFrame->f200B0, PAGE->index, 2088, 0, 1);
            setMenuDrawValue(31, plane->labelB);
            setMenuDrawValue(32, plane->labelA);
            PAGE->flags &= ~0x10000;
            PAGE->flags |= 0x20000;
        }
    } else if (PAGE->flags & 0x20000) {
        if (PAGE->imageFrame > 0)
            PAGE->imageFrame--;
        else
            PAGE->flags &= ~0x20000;
    }
    setMenuDrawOffset(5, -PAGE->imageFrame * PAGE->imageFrame + PAGE->offset[2], 0);
}

void updateMenuAircraftArrows(int id)
{
    int i;

    setMenuDrawValue(1, 3);
    setMenuDrawValue(2, 3);
    setMenuDrawValue(3, 2);
    for (i = id + 1; i < 22; i++)
        if (PAGE->available[i] == 1)
            setMenuDrawValue(2, 2);
    for (i = id - 1; i >= 0; i--)
        if (PAGE->available[i] == 1)
            setMenuDrawValue(1, 2);
    if (PAGE->flags & 28) {
        if (PAGE->flags & 4)
            setMenuDrawValue(1, 1);
        if (PAGE->flags & 8)
            setMenuDrawValue(2, 1);
        if (PAGE->flags & 16)
            setMenuDrawValue(3, 1);
        if (PAGE->flash < 25)
            PAGE->flash++;
        else {
            PAGE->flash = 0;
            PAGE->flags &= ~28;
        }
    }
}

int beginMenuAircraftList(void)
{
    int i;

    PAGE->frame = 0;
    PAGE->flags &= ~0x80000;
    selectMenuDrawList(4);
    PAGE->slide = 25;
    setMenuDrawOffset(6, -625, 0);
    setMenuDrawOffset(7, 625, 0);
    PAGE->offset[0] = 625;
    PAGE->offset[3] = 625;
    if (PAGE->flags & 0x40000) {
        setMenuDrawOffset(2, 0, -625);
        setMenuDrawOffset(3, 625, 0);
        setMenuDrawOffset(4, -625, 0);
        PAGE->offset[1] = -625;
        PAGE->offset[2] = -625;
    } else {
        setMenuDrawOffset(2, 0, 0);
        setMenuDrawOffset(3, 0, 0);
        setMenuDrawOffset(4, 0, 0);
        PAGE->offset[1] = 0;
        PAGE->offset[2] = 0;
    }
    playGameSample(90);
    buildMenuAircraftList();
    PAGE->area.x = 960;
    PAGE->area.y = 256;
    PAGE->area.w = 32;
    PAGE->area.h = 144;
    for (i = 0; i < 21; i++) {
        if (menuAircraftTable[i].id == DISPLAY->stageEntryId) {
            MenuAircraft *plane;

            PAGE->index = i;
            PAGE->current = menuAircraftTable[i];
            scaleMenuAircraftBars(&PAGE->current);
            plane = &PAGE->current;
            uploadMenuTim(menuFrame->f200AC, PAGE->index, 14368, &PAGE->area, 1);
            uploadMenuTim(menuFrame->f200B0, PAGE->index, 2088, 0, 1);
            setMenuDrawValue(31, plane->labelB);
            setMenuDrawValue(32, plane->labelA);
            updateMenuAircraftArrows(PAGE->current.id);
            return 1;
        }
    }
    updateMenuAircraftArrows(PAGE->current.id);
    return 1;
}

int openMenuAircraftList(void)
{
    int t = PAGE->slide;

    if (t > 0) {
        setMenuDrawOffset(6, -t * t, 0);
        setMenuDrawOffset(7, t * t, 0);
        PAGE->offset[0] = t * t;
        if (PAGE->flags & 0x40000) {
            setMenuDrawOffset(2, 0, -t * t);
            setMenuDrawOffset(3, t * t, 0);
            setMenuDrawOffset(4, -t * t, 0);
            PAGE->offset[1] = -t * t;
            PAGE->offset[2] = -t * t;
        }
        PAGE->slide--;
    } else {
        setMenuDrawOffset(6, 0, 0);
        setMenuDrawOffset(7, 0, 0);
        setMenuDrawOffset(2, 0, 0);
        setMenuDrawOffset(3, 0, 0);
        setMenuDrawOffset(4, 0, 0);
        PAGE->offset[0] = 0;
        PAGE->offset[1] = 0;
        PAGE->offset[2] = 0;
        PAGE->slide = 0;
        PAGE->flags &= ~0x40000;
        PAGE->flags |= 0x1000000;
        return 1;
    }
    return 0;
}

int chooseMenuAircraft(void)
{
    u8 *available = PAGE->available;
    int i;

    if (DISPLAY->input.pressed & 16) {
        PAGE->flash = 0;
        PAGE->flags &= ~28;
        PAGE->flags |= 16;
        playGameSample(60);
        playGameSample(91);
        return 1;
    } else if (DISPLAY->input.pressed & 32) {
        PAGE->flags |= 0x40000;
        PAGE->flags &= ~0x1000000;
        playGameSample(59);
        playGameSample(91);
        return 1;
    } else if (DISPLAY->input.pressed & 8) {
        for (i = PAGE->index + 1; i < 21; i++) {
            if (available[menuAircraftTable[i].id]) {
                playGameSample(61);
                PAGE->index = i;
                requestMenuAircraftImage();
                PAGE->flash = 0;
                PAGE->flags &= ~28;
                PAGE->flags |= 8;
                PAGE->from = PAGE->current;
                PAGE->target = menuAircraftTable[PAGE->index];
                scaleMenuAircraftBars(&PAGE->target);
                PAGE->frame = 0;
                PAGE->flags |= 1;
                break;
            }
        }
    } else if (DISPLAY->input.pressed & 4) {
        for (i = PAGE->index - 1; i >= 0; i--) {
            if (available[menuAircraftTable[i].id]) {
                playGameSample(61);
                PAGE->index = i;
                requestMenuAircraftImage();
                PAGE->flash = 0;
                PAGE->flags &= ~28;
                PAGE->flags |= 4;
                PAGE->from = PAGE->current;
                PAGE->target = menuAircraftTable[PAGE->index];
                scaleMenuAircraftBars(&PAGE->target);
                PAGE->frame = 0;
                PAGE->flags |= 1;
                break;
            }
        }
    }
    updateMenuAircraftArrows(PAGE->current.id);
    return 0;
}

int closeMenuAircraftList(void)
{
    int t = PAGE->slide;

    updateMenuAircraftArrows(PAGE->current.id);
    if (PAGE->slide < 25) {
        setMenuDrawOffset(6, -t * t, 0);
        setMenuDrawOffset(7, t * t, 0);
        PAGE->offset[0] = t * t;
        if (PAGE->flags & 0x40000) {
            setMenuDrawOffset(2, 0, -t * t);
            setMenuDrawOffset(3, t * t, 0);
            setMenuDrawOffset(4, -t * t, 0);
            PAGE->offset[1] = -t * t;
            PAGE->offset[2] = -t * t;
        }
        PAGE->slide++;
    } else {
        if (PAGE->flags & 0x40000)
            return 16;
        return 1;
    }
    return 0;
}

int acceptMenuAircraft(void)
{
    DISPLAY->stageEntryId = PAGE->current.id;
    return 2;
}

int beginMenuWeaponList(void)
{
    u8 *guns = PAGE->enabled[0];
    u8 *missiles = PAGE->enabled[1];
    u8 mission = menuMissionIndex(DISPLAY->missionSlot);
    /* Both retail tables cover every selectable aircraft ID. */
    MenuLoadout *loadout;
    int i, t;

    PAGE->flags |= 0x80000;
    selectMenuDrawList(5);
    PAGE->slide = 25;
    t = PAGE->slide;
    for (i = 0; i < 7; i++)
        setMenuDrawOffset(i + 9, t * t, 0);
    for (i = 0; i < 8; i++)
        setMenuDrawOffset(i + 16, t * t, 0);
    PAGE->row = 0;
    for (i = 0; i < 8; i++) {
        guns[i] = missiles[i] = 0;
    }
    for (i = 0; i < 21; i++) {
        if (menuLoadouts[i].id == DISPLAY->stageEntryId) {
            loadout = &menuLoadouts[i];
            break;
        }
    }
    if (mission == 18) {
        guns[6] = 1;
        missiles[7] = 1;
        PAGE->selection[0] = 6;
        PAGE->selection[1] = 7;
    } else {
        for (i = 0; i < loadout->guns; i++)
            guns[loadout->gunIds[i]] = 1;
        for (i = 0; i < loadout->missiles; i++)
            missiles[loadout->missileIds[i]] = 1;
        PAGE->selection[0] = loadout->gun;
        PAGE->selection[1] = loadout->missile;
    }
    PAGE->weapon[0] = menuGuns[PAGE->selection[0]];
    PAGE->weapon[1] = menuMissiles[PAGE->selection[1]];
    for (i = 0; i < 2; i++) {
        scaleMenuWeaponBars(&PAGE->weapon[i]);
        PAGE->blend[i] = 0;
        PAGE->motion[i] &= ~1;
    }
    if (mission != 16 && mission != 18 && (DISPLAY->menuModeFlags & 16)) {
        if (mission != 31 && mission != 32 && mission != 33 && MENU_RECORDS->stageOptionFlags[11])
            missiles[5] = 1;
        if ((DISPLAY->menuModeFlags & 16) && MENU_RECORDS->stageOptionFlags[12])
            missiles[6] = 1;
    }
    updateMenuWeaponArrows(PAGE->weapon[0].id, PAGE->weapon[1].id);
    clearMenuLabels();
    enableMenuLabel(PAGE->weapon[0].id + 170, 1);
    enableMenuLabel(PAGE->weapon[1].id + 177, 1);
    playGameSample(90);
    return 1;
}

int openMenuWeaponList(void)
{
    int t = PAGE->slide;
    int i;

    if (t > 0) {
        PAGE->offset[3] = t * t;
        setMenuDrawOffset(6, -t * t, 0);
        setMenuDrawOffset(7, t * t, 0);
        for (i = 0; i < 7; i++)
            setMenuDrawOffset(i + 9, t * t, 0);
        for (i = 0; i < 8; i++)
            setMenuDrawOffset(i + 16, t * t, 0);
        PAGE->slide--;
    } else {
        PAGE->slide = 0;
        PAGE->offset[3] = 0;
        setMenuDrawOffset(6, 0, 0);
        setMenuDrawOffset(7, 0, 0);
        for (i = 0; i < 7; i++)
            setMenuDrawOffset(i + 9, 0, 0);
        for (i = 0; i < 8; i++)
            setMenuDrawOffset(i + 16, 0, 0);
        return 1;
    }
    return 0;
}

int chooseMenuWeapons(void)
{
    int row = PAGE->row;
    u8 *enabled = PAGE->enabled[row];
    short *selection = &PAGE->selection[row];
    int *scroll = &PAGE->scroll[row];
    int i;

    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        playGameSample(91);
        return 1;
    } else if (DISPLAY->input.pressed & 16) {
        PAGE->flash = 0;
        PAGE->flags &= ~0xF010;
        PAGE->flags |= 0x40010;
        PAGE->flags &= ~0x1000000;
        playGameSample(60);
        playGameSample(91);
        return 1;
    } else if (DISPLAY->input.pressed & 3) {
        PAGE->row ^= 1;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 8) {
        /* Both directions continue scanning after a change. A second
         * enabled choice plays the cue before the motion check stops it. */
        for (i = *selection + 1; i < 8; i++) {
            if (enabled[i] == 1) {
                playGameSample(61);
                if (PAGE->motion[row] & 4)
                    break;
                if (PAGE->motion[row] & 2) {
                    PAGE->motion[row] &= ~2;
                    PAGE->motion[row] |= 4;
                    *scroll = 10 - *scroll;
                } else {
                    PAGE->motion[row] |= 4;
                    *scroll = 0;
                }
                *selection = i;
                PAGE->flags &= ~0xF010;
                if (PAGE->row == 0)
                    PAGE->flags |= 0x2000;
                else if (PAGE->row == 1)
                    PAGE->flags |= 0x8000;
                PAGE->flash = 0;
                PAGE->previous[PAGE->row] = PAGE->weapon[PAGE->row];
                if (PAGE->row == 0)
                    PAGE->next[0] = menuGuns[*selection];
                else if (PAGE->row == 1)
                    PAGE->next[1] = menuMissiles[*selection];
                scaleMenuWeaponBars(&PAGE->next[PAGE->row]);
                PAGE->blend[PAGE->row] = 0;
                PAGE->motion[PAGE->row] |= 1;
            }
        }
    } else if (DISPLAY->input.pressed & 4) {
        for (i = *selection - 1; i >= 0; i--) {
            if (enabled[i] == 1) {
                playGameSample(61);
                if (PAGE->motion[row] & 2)
                    break;
                if (PAGE->motion[row] & 4) {
                    PAGE->motion[row] &= ~4;
                    PAGE->motion[row] |= 2;
                    *scroll = 10 - *scroll;
                } else {
                    PAGE->motion[row] |= 2;
                    *scroll = 0;
                }
                *selection = i;
                PAGE->flags &= ~0xF010;
                if (PAGE->row == 0)
                    PAGE->flags |= 0x1000;
                else if (PAGE->row == 1)
                    PAGE->flags |= 0x4000;
                PAGE->flash = 0;
                PAGE->previous[PAGE->row] = PAGE->weapon[PAGE->row];
                if (PAGE->row == 0)
                    PAGE->next[0] = menuGuns[*selection];
                else if (PAGE->row == 1)
                    PAGE->next[1] = menuMissiles[*selection];
                scaleMenuWeaponBars(&PAGE->next[PAGE->row]);
                PAGE->blend[PAGE->row] = 0;
                PAGE->motion[PAGE->row] |= 1;
            }
        }
    }
    updateMenuWeaponArrows(PAGE->weapon[0].id, PAGE->weapon[1].id);
    return 0;
}

int closeMenuWeaponList(void)
{
    int t = PAGE->slide;
    int i;

    if (t < 25) {
        PAGE->offset[3] = t * t;
        setMenuDrawOffset(6, -t * t, 0);
        setMenuDrawOffset(7, t * t, 0);
        if (PAGE->flags & 0x40000) {
            setMenuDrawOffset(4, -t * t, 0);
            setMenuDrawOffset(3, -t * t, 0);
            PAGE->offset[1] = -t * t;
            PAGE->offset[2] = -t * t;
        }
        for (i = 0; i < 7; i++)
            setMenuDrawOffset(i + 9, t * t, 0);
        for (i = 0; i < 8; i++)
            setMenuDrawOffset(i + 16, t * t, 0);
        PAGE->slide++;
    } else {
        PAGE->slide = 0;
        PAGE->offset[3] = t * t;
        if (PAGE->flags & 0x40000)
            return 1;
        return 8;
    }
    return 0;
}

int acceptMenuWeapons(void)
{
    switch (PAGE->selection[0]) {
    case 0:
        DISPLAY->gunId = 1;
        break;
    case 1:
        DISPLAY->gunId = 2;
        break;
    case 2:
        DISPLAY->gunId = 3;
        break;
    case 3:
        DISPLAY->gunId = 4;
        break;
    case 4:
        DISPLAY->gunId = 5;
        break;
    case 5:
        DISPLAY->gunId = 6;
        break;
    case 6:
        DISPLAY->gunId = 0;
        break;
    }
    switch (PAGE->selection[1]) {
    case 0:
        DISPLAY->primaryWeaponId = 1;
        DISPLAY->alternateWeaponId = 1;
        break;
    case 1:
        DISPLAY->primaryWeaponId = 2;
        DISPLAY->alternateWeaponId = 2;
        break;
    case 2:
        DISPLAY->primaryWeaponId = 1;
        DISPLAY->alternateWeaponId = 3;
        break;
    case 3:
        DISPLAY->primaryWeaponId = 4;
        DISPLAY->alternateWeaponId = 4;
        break;
    case 4:
        DISPLAY->primaryWeaponId = 10;
        DISPLAY->alternateWeaponId = 10;
        break;
    case 5:
        DISPLAY->primaryWeaponId = 7;
        DISPLAY->alternateWeaponId = 7;
        break;
    case 6:
        DISPLAY->primaryWeaponId = 1;
        DISPLAY->alternateWeaponId = 5;
        break;
    case 7:
        DISPLAY->primaryWeaponId = 6;
        DISPLAY->alternateWeaponId = 6;
        break;
    }
    return 4;
}

extern MenuPage2 menuEquipmentState;
MenuPage2 *menuPage2 = &menuEquipmentState;
DVECTOR menuRadarPoints[6] = {
    {0, 0}, {0, -82}, {-36, -32}, {-24, 64}, {24, 64}, {36, -32},
};

typedef int (*MenuEquipmentStep)(void);

MenuEquipmentStep menuAircraftSteps[] = {
    beginMenuAircraftList, openMenuAircraftList, chooseMenuAircraft,
    closeMenuAircraftList, acceptMenuAircraft,
};
MenuEquipmentStep menuWeaponSteps[] = {
    beginMenuWeaponList, openMenuWeaponList, chooseMenuWeapons,
    closeMenuWeaponList, acceptMenuWeapons,
};
MenuEquipmentStep *menuPage2Handlers[] = {menuAircraftSteps, menuWeaponSteps};
