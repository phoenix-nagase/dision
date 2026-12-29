#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

extern int menuMissionIndex(int);
extern int playGameSample(int);
extern char *menuResultAircraft[], *menuResultObjects[];
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
extern int func_800ADD48(void);

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define PAGE menuResultPage

void saveMenuResult(void)
{
    MenuRecords *records = MENU_RECORDS;
    u16 frames = DISPLAY->replay.frames.ticks;
    int difficulty = DISPLAY->difficulty;
    u8 rank = DISPLAY->replay.rank;
    ReplayData *replay = &DISPLAY->replay;
    u8 index = menuMissionIndex(DISPLAY->replay.mission);

    if (frames) {
        records->lastFrames[index] = frames;
        if (difficulty == 0 && (frames < records->bestFrames[0][index] || !records->bestFrames[0][index]))
            records->bestFrames[0][index] = frames;
        if (difficulty == 1 && (frames < records->bestFrames[1][index] || !records->bestFrames[1][index]))
            records->bestFrames[1][index] = frames;
        if (difficulty == 2 && (frames < records->bestFrames[2][index] || !records->bestFrames[2][index]))
            records->bestFrames[2][index] = frames;
        if (difficulty == 3 && (frames < records->bestFrames[3][index] || !records->bestFrames[3][index]))
            records->bestFrames[3][index] = frames;
        records->totalMissionFrames += frames;
        records->savedMissionFrames += frames;
    }
    records->lastRank[index] = rank;
    if (difficulty == 0) {
        if (records->bestRank[0][index] == 0)
            records->bestRank[0][index] = rank;
        else if (rank < records->bestRank[0][index])
            records->bestRank[0][index] = rank;
    }
    if (difficulty == 1) {
        if (records->bestRank[1][index] == 0)
            records->bestRank[1][index] = rank;
        else if (rank < records->bestRank[1][index])
            records->bestRank[1][index] = rank;
    }
    if (difficulty == 2) {
        if (records->bestRank[2][index] == 0)
            records->bestRank[2][index] = rank;
        else if (rank < records->bestRank[2][index])
            records->bestRank[2][index] = rank;
    }
    if (difficulty == 3) {
        if (records->bestRank[3][index] == 0)
            records->bestRank[3][index] = rank;
        else if (rank < records->bestRank[3][index])
            records->bestRank[3][index] = rank;
    }
    DISPLAY->lastDebriefEventCount[index] = replay->count;
    DISPLAY->totalDebriefEvents += replay->count;
    DISPLAY->missionCrashes[index] += (short)DISPLAY->stageCrashCount;
    DISPLAY->menuCrashTotal += (short)DISPLAY->stageCrashCount;
    DISPLAY->stageCrashCount = 0;
}

int updateMenuResultMarkers(void)
{
    int time, kind, i, found;
    ReplayEvent *event;
    MenuResultMarker *marker;

    if (PAGE->event >= menuResultReplay->count)
        return 0;
    time = PAGE->seconds;
    if (time / 4 >= DISPLAY->replay.samples)
        time = DISPLAY->replay.samples;
    if (time < 0)
        time = 0;
    event = &menuResultReplay->events[PAGE->event];
    marker = &PAGE->markers[PAGE->event];
    if (event->id >= 64) {
        if (event->id >= 112 && event->id <= 116)
            kind = 2;
        else
            kind = 0;
    } else {
        kind = 1;
    }
    while (time >= event->time && PAGE->event < menuResultReplay->count) {
        marker->active = 1;
        marker->x = event->x;
        marker->y = event->y;
        marker->color = event->color;
        PAGE->event++;
        found = 0;
        if (kind == 1) {
            for (i = 0; i < PAGE->aircraftCount; i++) {
                if (PAGE->aircraft[i].id == event->id) {
                    PAGE->aircraft[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                PAGE->aircraft[i].id = event->id;
                strcpy(PAGE->aircraft[i].name, menuResultAircraft[event->id]);
                PAGE->aircraft[i].count = 1;
                PAGE->aircraftCount++;
            }
            playGameSample(46);
        } else if (kind == 2) {
            for (i = 0; i < PAGE->objectCount; i++) {
                if (PAGE->objects[i].id == event->id) {
                    PAGE->objects[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                PAGE->objects[i].id = event->id;
                strcpy(PAGE->objects[i].name, menuResultObjects[event->id - 112]);
                PAGE->objects[i].count = 1;
                PAGE->objectCount++;
            }
            playGameSample(47);
        }
        if (PAGE->event == menuResultReplay->count)
            break;
        event = &menuResultReplay->events[PAGE->event];
        marker = &PAGE->markers[PAGE->event];
        if (event->id >= 64) {
            if (event->id >= 112 && event->id <= 116)
                kind = 2;
            else
                kind = 0;
        } else {
            kind = 1;
        }
    }
    return 1;
}

#ifdef REGION_USA
#define RESULT_Y 0
#else
#define RESULT_Y 4
#endif

int drawMenuResultTallies(int packet, u_long *ot)
{
    int i;
    char buf[8];

    for (i = 0; i < PAGE->aircraftCount; i++) {
        packet = drawMenuText(18, PAGE->aircraft[i].name, ot, packet, 165, 45 + RESULT_Y + i * 22, 0x808080);
        sprintf(buf, "%2d\n", PAGE->aircraft[i].count);
        if (PAGE->aircraft[i].count < 10)
            buf[0] = '0';
        packet = drawMenuText(18, buf, ot, packet, 274, 52 + RESULT_Y + i * 22, 0x808080);
    }
    for (i = 0; i < PAGE->objectCount; i++) {
        packet = drawMenuText(18, PAGE->objects[i].name, ot, packet, 165, 208 + RESULT_Y + i * 22, 0x808080);
        sprintf(buf, "%2d\n", PAGE->objects[i].count);
        if (PAGE->objects[i].count < 10)
            buf[0] = '0';
        packet = drawMenuText(18, buf, ot, packet, 274, 216 + RESULT_Y + i * 22, 0x808080);
    }
    return packet;
}

int drawMenuResultClock(int packet, u_long *ot)
{
    char buf[24];
    int i, fraction;
#ifdef REGION_EUR
    int seconds = PAGE->seconds * 30 / 25;
#else
    int seconds = PAGE->seconds;
#endif
    u16 ticks = DISPLAY->replay.frames.ticks;

    if (PAGE->seconds < (u16)(ticks / 30))
        fraction = func_800ADD48() % 100;
    else {
#ifdef REGION_USA
        fraction = (u16)(ticks % 30) * 100 / 30;
#else
        fraction = (u16)(ticks % 25) * 4;
#endif
    }
    sprintf(buf, "%2d:%2d.%2d", seconds / 60, seconds % 60, fraction);
    for (i = 0; i < (int)strlen(buf); i++) {
        if (buf[i] == ' ')
            buf[i] = '0';
    }
#ifdef REGION_USA
    packet = drawMenuText(18, buf, ot, packet, 30, 329, 0x808080);
#else
    packet = drawMenuText(18, buf, ot, packet, 30, 335, 0x808080);
#endif
    return packet;
}

int setMenuResultClip(int packet, int mode)
{
    DR_AREA *area = (DR_AREA *)packet;
    RECT r;

    packet += sizeof(DR_AREA);
    if (mode == 0) {
        r.x = 0;
        r.y = 0;
        r.w = 320;
        r.h = 480;
    } else if (mode == 1) {
        r.x = 20;
        r.y = 70;
        r.w = 128;
        r.h = 240;
    }
    SetDrawArea(area, &r);
    addPrim(menuFrame->ot, area);
    return packet;
}

extern char menuResultName0[];
extern char menuResultName1[];
extern char menuResultName2[];
extern char menuResultName3[];
extern char menuResultName4[];
extern char menuResultName5[];
extern char menuResultName6[];
extern char menuResultName7[];
extern char menuResultName8[];
extern char menuResultName9[];
extern char menuResultName10[];
extern char menuResultName11[];
extern char menuResultName12[];
extern char menuResultName13[];
extern char menuResultName14[];
extern char menuResultName15[];
extern char menuResultName16[];
extern char menuResultName17[];
extern char menuResultName18[];
extern char menuResultName19[];
extern char menuResultName20[];
extern char menuResultName21[];
extern char menuResultName22[];
extern char menuResultName23[];
extern char menuResultName24[];
extern char menuResultName25[];
extern char menuResultName26[];
extern char menuResultName27[];
extern char menuResultName28[];
extern char menuResultName29[];
extern char menuResultName30[];
extern char menuResultName31[];
extern char menuResultName32[];
extern char menuResultName33[];
extern char menuResultName34[];
extern char menuResultName35[];
extern char menuResultName36[];
extern char menuResultName37[];
extern char menuResultName38[];
extern char menuResultName39[];
extern char menuResultName40[];
extern char menuResultName41[];
extern char menuResultName42[];
extern char menuResultName43[];
extern char menuResultName44[];
extern char menuResultName45[];

extern MenuResultPage menuResultStorage;
MenuResultPage *menuResultPage = &menuResultStorage;

char *menuResultAircraft[] = {
    menuResultName0, menuResultName1, menuResultName2, menuResultName3,
    menuResultName4, menuResultName5, menuResultName6, menuResultName7,
    menuResultName8, menuResultName9, menuResultName10, menuResultName11,
    menuResultName12, menuResultName13, menuResultName14, menuResultName15,
    menuResultName16, menuResultName17, menuResultName18, menuResultName19,
    menuResultName20, menuResultName21, menuResultName22, menuResultName23,
    menuResultName7, menuResultName8, menuResultName9, menuResultName10,
    menuResultName16, menuResultName17, menuResultName24, menuResultName25,
    menuResultName26, menuResultName12, menuResultName13, menuResultName15,
    menuResultName18, menuResultName27, menuResultName5, menuResultName6,
    menuResultName16, menuResultName14, menuResultName15, menuResultName8,
    menuResultName9, menuResultName11, menuResultName12, menuResultName15,
    menuResultName28, menuResultName29, menuResultName30, menuResultName31,
    menuResultName32, menuResultName17, menuResultName33, menuResultName34,
    menuResultName35, menuResultName36, menuResultName27, menuResultName37,
    menuResultName18, menuResultName38, menuResultName39, menuResultName40,
};

char *menuResultObjects[] = {
    menuResultName41, menuResultName42, menuResultName43, menuResultName44,
    menuResultName45,
};
