#include "common.h"
#include "psyq/string.h"
#include "psyq/libetc.h"
#include "ovl2/structs.h"
#include "ovl2/ground_commands.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "ovl2/menu_list.h"
#include "ovl2/map_steps.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

#ifndef REGION_INTERNATIONAL
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StageEntryOptions) == 12, "entry options stride");
_Static_assert(sizeof(GroundMarker) == 0x20, "map marker");
_Static_assert(sizeof(GroundCommand) == 0x10, "view command");
_Static_assert(__builtin_offsetof(GroundView, markers) == 0x9DC, "map markers");
_Static_assert(__builtin_offsetof(GroundView, sel) == 0xA5C, "map selections");
_Static_assert(sizeof(GroundView) == 0xA7C, "map view");
#endif

/* Used by this file alone; defined in another. */
extern unsigned char *recordPageState;
extern char *groundView;
extern int menuFadeFrames;
extern char *stageScene;
extern PreviewEntry previewEntries[];

short D_80112E2C = 0;
short D_80112E2E = 0;
char *previewWorkBuffer = 0;

void updateRecordDiscPrompt(void)
{
    int s1, f, r;

    s1 = getDiscStatus();
    f = discCheckSteps[OVL2_GS->discStep](discCheckSteps);
    if (f & 1)
        OVL2_GS->discStep++;
    if (f & 2) {
        recordPageState[1] = 1;
        return;
    }
    if (f & 4)
        OVL2_GS->discStep = 1;
    r = getDiscCheckResult();
    if (r != 0)
        setActiveDrawSlotMask(0, 0xA000003);
    switch (r) {
    case 1:
        *(char *)(menuGridState[0x17] + 0x3D) = 4;
        return;
    case 2:
        *(char *)(menuGridState[0x17] + 0x3D) = 0;
        goto chk; /* FAKE(goto): lays the shared tail between cases 5 and 6, as retail does */
    case 3:
        *(char *)(menuGridState[0x17] + 0x3D) = 1;
        goto chk;
    case 4:
        *(char *)(menuGridState[0x17] + 0x3D) = 2;
        if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F) && s1 != 4 && s1 != -1) {
            if (tryCdStandby() != 0)
                recordPageState[1] = 2;
            playGameSample(0x3B);
        }
        return;
    case 5:
        *(char *)(menuGridState[0x17] + 0x3D) = 3;
        goto chk;
    case 6:
        goto c6;
    default:
        return;
    }
chk:
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F) && s1 != 4 && s1 != -1) {
        if (tryCdStandby() != 0)
            recordPageState[1] = 2;
        playGameSample(0x3B);
    }
    return;
c6:
    *(char *)(menuGridState[0x17] + 0x3D) = 5;
}

#define RECORD_PAGE ((RecordPage *)recordPageState)

void initRecordPage(void)
{
    MenuRecordBlock *p;
    u8 *r;
    int i;

    p = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    r = (u8 *)allocResidentBytes(sizeof(RecordPage));
    recordPageState = r;
    RECORD_PAGE->step = 0;
    RECORD_PAGE->result = 0;
    RECORD_PAGE->action = 0;
    RECORD_PAGE->row = 0;
    RECORD_PAGE->page = 0;
    RECORD_PAGE->count = 0;
    for (i = 0; i < 60; i++) {
        if (p->bestRank[0][i] != 0 || p->bestRank[1][i] != 0 ||
            p->bestRank[2][i] != 0 || p->bestRank[3][i] != 0) {
            RECORD_PAGE->entries[RECORD_PAGE->count] = i;
            RECORD_PAGE->count++;
        }
    }
    setActiveDrawSlotMask(0, 0x04000003);
    OVL2_GS->menuStep++;
}

int advanceRecordViewerStep(void)
{
    unsigned short *p = (unsigned short *)((char *)menuGraphics + 0x86);
    int v = *p + 1;
    *p = v;
    return v;
}

extern void (*recordPageSteps[8])(void);


void updateRecordViewer(void)
{
    RecordPage *p;
    Ovl2Gs *q;
    GameDisplayState *r;

    recordPageSteps[RECORD_PAGE->step]();

    p = RECORD_PAGE;

    switch (p->result) {
    case 1:
        r = (GameDisplayState *)gameDisplayState;
        q = (Ovl2Gs *)menuGraphics;
        q->viewerBank = 2;
        q->menuStep = 0;
        r->missionSlot = p->entries[p->row + (p->page << 2)];
        setResidentArenaCursor(q->f28);
        break;
    case 2:
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        setResidentArenaCursor(OVL2_GS->f28);
        break;
    }
}

#undef RECORD_PAGE

int getStageEntryIndexInGroup(int a0, int a1)
{
    int r;

    r = getStageEntryGroup(a0, a1);
    switch (r)
    {
    case 1:
        a1 -= 0x1;
        break;
    case 0:
        a1 -= 0xA;
        break;
    case 2:
        a1 -= 0x12;
        break;
    case 3:
        a1 -= 0x1A;
        break;
    case 4:
        a1 -= 0x1F;
        break;
    }
    return a1;
}

int getStageEntryGroup(int a0, int a1)
{
    int r;

    if (OVL2_CX->menuModeFlags & 0x10) {
        if (a1 < 10) {
            r = 1;
        } else if (a1 < 18) {
            r = 0;
        } else if (a1 < 26) {
            r = 2;
        } else if (a1 < 31) {
            r = 3;
        } else {
            r = 4;
        }
    } else {
        if ((unsigned)a0 >= 60) {
            a0 = 0;
        }
        r = stageEntryLists[a0].group;
    }
    return r;
}

int countStageEntries(int a0, int a1)
{
    int start;
    int end;
    int i;
    int count;

    if (OVL2_CX->menuModeFlags & 0x10) {
        switch (a1) {
        case 1:
            start = 1;
            end = 10;
            break;
        case 0:
            start = 10;
            end = 18;
            break;
        case 2:
            start = 18;
            end = 26;
            break;
        case 3:
            start = 26;
            end = 31;
            break;
        case 4:
            start = 31;
            end = 37;
            break;
        default:
            return 0;
        }
        count = 0;
        for (i = start; i < end; i++) {
            if (OVL2_CX->pageOpen[i] == 1) {
                count++;
            }
        }
    } else {
        count = stageEntryLists[a0].count;
    }
    return count;
}

int getStageEntryResourceIndex(unsigned int a0, unsigned int a1, int unused) {
    if (OVL2_CX->menuModeFlags & 0x10) {
        return 0;
    }
    if (a0 >= 0x3C) {
        a0 = 0;
    }
    if (a1 >= 7) {
        a1 = 0;
    }
    return getStageEntryIndexInGroup(a0, stageEntryLists[a0].entries[a1]);
}

int getStageEntryId(int a0, unsigned int a1)
{
    if (OVL2_CX->menuModeFlags & 0x10)
    {
        short *p;
        if (a1 >= 0x40)
            a1 = 0;
        p = (short *)menuGraphics;
        p += a1;
        return p[0xF0];
    }
    else
    {
        if (a1 >= 7)
            a1 = 0;
        return stageEntryLists[a0].entries[a1];
    }
}

void markStageEntries(unsigned idx)
{
    int i, n;

    if (idx >= 60)
        idx = 0;
    n = stageEntryLists[idx].count;
    for (i = 0; i < n; i++) {
        char *b = gameDisplayState;
        *(b + stageEntryLists[idx].entries[i] + 0x974) = 1;
    }
}

int countStageOptions(int a0, unsigned int a1, int a2)
{
    int v;
    unsigned char *p;
    int i;

    if (a1 >= 0x25)
        a1 = 0;
    if (a2 == 0)
        return stageEntryOptions[a1].countA;
    if (a0 == 13)
        return 1;
    p = (unsigned char *)&stageEntryOptions;
    i = a1 * sizeof(StageEntryOptions);
    v = p[i + 1];
    if (a0 == 0x2A)
        return v;
    if (OVL2_CX->menuModeFlags & 0x10) {
        v++;
        if (a0 != 0x20 && a0 != 0x2F && a0 != 0x35 && a0 != 0x37 && (OVL2_GS->unlockMask & 8))
            v++;
    } else if (a0 == 0xE || a0 == 0x1C || a0 == 0x1D || a0 == 0x2B || a0 == 0x2C) {
        v++;
    }
    return v;
}

int defaultStageOption(int stage, unsigned idx, int list)
{
    StageEntryOptions *p;
    int i, id;

    if (idx >= 37)
        idx = 0;
    p = &stageEntryOptions[idx];
    if (!list) {
        id = p->defaultA;
        for (i = 0; i < 4; i++)
            if (p->listA[i] == id)
                return i;
    } else {
        if (stage == 13)
            return 0;
        if (stage == 14 || stage == 28 || stage == 29 || stage == 43 || stage == 44)
            return p->countB;
        id = p->defaultB;
        for (i = 0; i < 4; i++)
            if (p->listB[i] == id)
                return i;
    }
    return 0;
}

int getStageOptionId(int a0, int a1, int a2, int a3)
{
    unsigned char *p;
    int i;
    int b;
    int r;

    if ((unsigned)a1 >= 0x25)
        a1 = 0;

    if (a2 == 0)
    {
        if ((unsigned)a3 >= 4)
            a3 = 0;
        return stageEntryOptions[a1].listA[a3];
    }

    if (a0 == 13)
    {
        r = 8;
    }
    else
    {
        p = (unsigned char *)&stageEntryOptions;
        i = a1 * sizeof(StageEntryOptions);
        b = p[i + 1];
        if (a3 == b + 1)
        {
            r = 6;
        }
        else if (a3 == b)
        {
            r = 7;
        }
        else
        {
            if ((unsigned)a3 >= 4)
                a3 = 0;
            r = p[a3 + i + 8];
        }
    }

    if (a2 == 2)
        r += 6;
    return r;
}

void markStageOptions(unsigned int a)
{
    int i, j, k, n, c;

    if (a >= 0x3C)
        a = 0;
    switch (a - 0xD) {
    case 0:
        gameDisplayState[0x9C2] = 1;
        break;
    case 1:
    case 15:
    case 16:
    case 30:
    case 31:
        gameDisplayState[0x9C1] = 1;
        break;
    }
    n = stageEntryLists[a].count;
    for (i = 0; i < n; i++) {
        k = stageEntryLists[a].entries[i];
        if ((unsigned)(k - 1) < 0x24) {
            c = stageEntryOptions[k].countA;
            for (j = 0; j < c; j++) {
                char *b = gameDisplayState;
                *(b + stageEntryOptions[k].listA[j] + 0x9B4) = 1;
            }
            c = stageEntryOptions[k].countB;
            for (j = 0; j < c; j++) {
                char *b = gameDisplayState;
                b[stageEntryOptions[k].listB[j] + 0x9BA] = 1;
            }
        }
    }
}

int unlockDetailsForStage(int stage)
{
    int i, j;

    for (i = 0; i < 0x3E; i++)
    {
        for (j = 0; j < 4; j++)
        {
            if (detailStages[i][j] == stage)
            {
                if (((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus[i] == 0)
                {
                    ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus[i] = 1;
                }
            }
        }
    }
    return 1;
}

void unlockDetailsForPicture(int picture)
{
    int i;
    int j;

    for (i = 0; i < 0x3E; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if (detailPictures[i][j] == picture)
            {
                if (((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus[i] == 0)
                {
                    ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus[i] = 1;
                }
            }
        }
    }
}

int getDiscCheckResult(void) {
    return discCheck->result;
}

void setDiscCheckStage(int arg)
{
    discCheck->entry = arg;
}

int resetDiscCheck(void *steps)
{
    DiscCheck *p = discCheck;

    p->retry = 0;
    p->result = 0;
    return 1;
}

int checkRecordStageDisc(void *steps)
{
    int status;
    int result;
    DiscCheck *s;
    unsigned char mask;

    status = getDiscStatus();
    if (status == 0) {
        discCheck->result = 1;
        return 0;
    }
    s = discCheck;
    mask = stageDiscMask[s->entry];
    if (mask == 3 || status == 3) {
        s->result = 0;
        return 2;
    }
    if (status == 4 || status == -1) {
        if (mask == 1) {
            result = 4;
            if (s->retry == 0)
                result = 2;
            s->result = result;
        }
        if (stageDiscMask[discCheck->entry] == 2) {
            result = 5;
            if (discCheck->retry == 0)
                result = 3;
            discCheck->result = result;
        }
        beginCdStop();
        return 1;
    }
    if (status == 1) {
        if (mask == 1) {
            s->result = 6;
            return 2;
        }
        if (s->retry == 0)
            s->result = 3;
        else
            s->result = 5;
        beginCdStop();
        return 1;
    }
    if (status == 2) {
        if (mask == status) {
            s->result = 6;
            return 2;
        }
        if (s->retry == 0)
            s->result = status;
        else
            s->result = 4;
        beginCdStop();
        return 1;
    }
    return 0;
}

int waitForDiscCheckStop(void *steps)
{
    return getCdRecoveryPhase() == 3;
}

int retryDiscCheckWhenBusy(void *steps)
{
    int a;
    DiscCheck *p;

    a = getCdRecoveryPhase();
    if (a != 1)
        return 0;
    p = discCheck;
    p->result = a;
    p->retry = a;
    return 4;
}

#endif

#ifdef REGION_INTERNATIONAL
/* The five voices now belong to the effect. Read the current
 * pointer again between the calls, as on the PSX. */
static inline void setMenuTrailVoices(int level, int frames)
{
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[0], level, frames);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[1], level, frames);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[2], level, frames);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[3], level, frames);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[4], level, frames);
}

void setMenuClearColor(int red, int green, int blue)
{
    displayControl->clearR = red;
    displayControl->clearG = green;
    displayControl->clearB = blue;
    displayControl->requestFlags |= 8;
}

void fadeMenuTrailVoices(int level, int frames)
{
    setMenuTrailVoices(level, frames);
}
#endif

#define EFFECT_TABLES ((u_long **)menuEffects)

void linkMenuEffectOrderingTable(u_long *dst)
{
    u_long **slot = EFFECT_TABLES + OVL2_CX->displayBufferIndex;

    EFFECT_TABLES[2] = *slot;
    ClearOTagR(EFFECT_TABLES[2], 0x100);
    setaddr(EFFECT_TABLES[2], getaddr(dst));
    setaddr(dst, &EFFECT_TABLES[2][0xFF]);
}

#undef EFFECT_TABLES

void setMenuTrailState(int a0)
{
    ((MenuEffectState *)menuEffects)->ringState = a0;
    ((MenuEffectState *)menuEffects)->ringTransitionSteps = 0;
    switch (a0) {
#ifdef REGION_INTERNATIONAL
    case 1:
        playGameSample(0x62);
        setMenuTrailVoices(100, 60);
        break;
    case 2:
        setMenuTrailVoices(100, 10);
        break;
    case 3:
        playGameSample(0x63);
        setMenuTrailVoices(0, 60);
        break;
#else
    case 1:
        playGameSample(0x62);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[0], 0x64, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[1], 0x64, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[2], 0x64, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[3], 0x64, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[4], 0x64, 0x78);
        break;
    case 3:
        playGameSample(0x63);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[0], 0, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[1], 0, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[2], 0, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[3], 0, 0x78);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[4], 0, 0x78);
        break;
#endif
    }
}

void startMenuTrail(void) {
    playGameSample(0x62);
#ifdef REGION_INTERNATIONAL
    setMenuTrailVoices(100, 60);
#endif
    ((MenuEffectState *)menuEffects)->ringState = 1;
    ((MenuEffectState *)menuEffects)->ringTransitionSteps = 0;
}

void retractMenuTrailAndStopVoices(void)
{
    ((MenuEffectState *)menuEffects)->ringState = 3;
    ((MenuEffectState *)menuEffects)->ringTransitionSteps = 0;
    playGameSample(0x63);
#ifdef REGION_INTERNATIONAL
    setMenuTrailVoices(0, 60);
#else
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
#endif
}

#ifdef REGION_INTERNATIONAL
extern RECT menuTrailRects[2];

void readMenuTrailPalette(void)
{
    char *p = menuEffects;
    StoreImage2(&menuTrailRects[1], (u_long *)(p + 0xBC));
    DrawSync(0);
}

INCLUDE_ASM(OVL2_ASM "/game_800FE1E8", initMenuRingTrail);
#else
const RECT paletteSampleRect = {0x3F0, 0xD1, 16, 1};

void initMenuRingTrail(void *arg)
{
    char *a = arg;
    RECT r;
    short *q;
    int i;

    *(int *)(a + 0x78) = 0xC8;
    ((MenuEffectState *)a)->pathIncrement = 0x100;
    *(short *)(a + 0x108) = 0x200;
    ((MenuEffectState *)a)->pathWavePhase = 0;
    ((MenuEffectState *)a)->ringScrollPhase = 0;
    ((MenuEffectState *)a)->pathRemainder = 0;
    *(short *)(a + 0x10A) = 0;
    ((MenuEffectState *)a)->effectFrame = 0;
    r = paletteSampleRect;
    q = (short *)(a + 0xB0);
    q[0] = 0xF;
    q[1] = 0x347F;
    q[3] = 0xC0;
    q[2] = 0;
    q[4] = 0x1F;
    q[5] = 0x1F;
    StoreImage(&r, (u_long *)(a + 0xBC));
    for (i = 0; i < 2; i++)
        *(int *)(a + i * 4) = (int)allocResidentBytes(0x400);
    for (i = 0; i < 0x40; i++) {
        *(int *)(i * 8 + *(char **)(a + 0x80)) = 0;
        *(int *)(i * 8 + *(char **)(a + 0x80) + 4) = 0;
        ((MenuEffectState *)a)->pathPositions[i].vx = 0;
        ((MenuEffectState *)a)->pathPositions[i].vy = 0;
        ((MenuEffectState *)a)->pathPositions[i].vz = 0x5DA8 - (i * 0xC35 * 8) / 64;
    }
}
#endif

#ifdef REGION_INTERNATIONAL
void initMenuTrailVoices(void)
{
    ((MenuEffectState *)menuEffects)->menuVoiceIndices[0] = playGameSample(0x5D);
    ((MenuEffectState *)menuEffects)->menuVoiceIndices[1] = playGameSample(0x5E);
    ((MenuEffectState *)menuEffects)->menuVoiceIndices[2] = playGameSample(0x5F);
    ((MenuEffectState *)menuEffects)->menuVoiceIndices[3] = playGameSample(0x60);
    {
        /* PSX loads the first voice before writing the fifth. */
        int last = playGameSample(0x61);
        MenuEffectState *effect = (MenuEffectState *)menuEffects;
        int first = effect->menuVoiceIndices[0];

        effect->menuVoiceIndices[4] = last;
        setGameVoiceLevelTarget(first, 0, 0);
    }
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[1], 0, 0);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[2], 0, 0);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[3], 0, 0);
    setGameVoiceLevelTarget(((MenuEffectState *)menuEffects)->menuVoiceIndices[4], 0, 0);
}
#endif

/* The resident import is RotMatrix_gte on each disc. */
extern void func_800A79A8(SVECTOR *, MATRIX *);

/* Outside International fast-forward, the speed is 0x80 plus the distance
   of the frame counter's low nine bits from 0x100. It accumulates in f72. Each 390
   units is one step (f74) and f72 keeps the rest. On a step the frame counter
   f7C and the two optional counters move on, the 8-byte angle records (f80)
   and 16-byte positions (f84) shift up by that many places with the positions
   rebased on the old last one, and each freed place gets angles from
   rsin and a position: (0, 390, 0) turned by the next record's
   matrix and added to the next position. Afterwards the last segment scaled
   by f72 / 390 gives v90 (negated into the two translations), the same
   fraction between places 42 and 43 gives the point aimed at, and its two
   angles build m4C, m2C and the final translation.

   va, vb and vc are shared temporaries: retail keeps one register for each
   through both loops (v1, a0, a1). */
void advanceMenuTrailPath(MenuEffectState *a, Unk801016A4_1 *w)
{
    int i, ang;
    int r;
#ifndef REGION_INTERNATIONAL
    int t;
#endif
    SVECTOR *psv;
    VECTOR *pv;
    int bx, by, bz;
    int dx, dy, dz;
    int x, y, z;
    VECTOR *q;
    int va, vb, vc;

#ifdef REGION_INTERNATIONAL
    /* The US release also fast-forwards during sprite retraction. */
    if (a->ringState == 1 || a->ringState == 3
#ifdef REGION_USA
        || a->spriteState == 3
#endif
    ) {
        a->pathIncrement = 0x200;
    } else {
        a->pathIncrement = abs((a->effectFrame & 0x1FF) - 0x100) + 0x80;
    }
    a->pathRemainder += a->pathIncrement;
    a->pathSteps = a->pathRemainder / 390;
    a->pathRemainder %= 390;
#else
    t = abs((a->effectFrame & 0x1FF) - 0x100) + 0x80;
    a->pathRemainder += t;
    a->pathSteps = a->pathRemainder / 390;
    a->pathRemainder %= 390;
    a->pathIncrement = t;
#endif
    if (a->pathSteps != 0) {
        a->ringScrollPhase = (a->ringScrollPhase + a->pathSteps) & 7;
        if (a->ringState == 1 || a->ringState == 3)
            a->ringTransitionSteps += a->pathSteps;
        if (a->spriteState == 1 || a->spriteState == 3)
            a->spriteTransitionSteps += a->pathSteps;
        i = 0x40;
        ang = a->pathSteps;
        psv = &a->pathAngles[62];
        pv = &a->pathPositions[62];
        bx = pv->vx;
        by = pv->vy;
        bz = pv->vz;
        while (ang < i) {
            i--;
            va = ((int *)psv)[0];
            vb = ((int *)psv)[1];
            ((int *)psv)[2] = va;
            ((int *)psv)[3] = vb;
            psv--;
            va = pv->vx;
            vb = pv->vy;
            vc = pv->vz;
            pv[1].vx = va - bx;
            pv[1].vy = vb - by;
            pv[1].vz = vc - bz;
            pv--;
        }
        i = a->pathSteps;
        ang = a->pathWavePhase;
        psv = &a->pathAngles[i - 1];
        pv = &a->pathPositions[i];
        gte_mtc2(0, 0);
        gte_mtc2(0x186, 1);
        do {
            ang++;
            va = rsin(ang * 16);
            psv->vx = va >> 6;
            psv->vy = va >> 5;
            psv->vz = 0;
            func_800A79A8(psv + 1, &w->m1BC);
            gte_SetRotMatrix(&w->m1BC);
            vb = pv->vy;
            vc = pv->vz;
            gte_ctc2(pv->vx, 5);
            gte_ctc2(vb, 6);
            gte_ctc2(vc, 7);
            i--;
            psv--;
            gte_rtv0tr();
            pv--;
            gte_stlvnl(pv);
        } while (i > 0);
        a->pathWavePhase = ang;
    }
    vc = a->pathRemainder;
    va = (vc << 12) / 390;
    q = &a->pathPositions[62];
    dx = q[0].vx - q[1].vx;
    dz = q[0].vz - q[1].vz;
    dy = q[0].vy - q[1].vy;
    gte_lddp(va);
    gte_mtc2(dx, 9);
    gte_mtc2(dy, 10);
    gte_mtc2(dz, 11);
    w->v194.vz = 0;
    ((SVECTOR *)&a->viewAnglesXY)->vz = 0;
    gte_gpf12_b();
    q = &a->pathPositions[42];
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_mfc2(z, 27);
    gte_ldlvl(q);
    q = &a->pathPositions[43];
    gte_ldrfc(q->vx);
    gte_ldgfc(q->vy);
    gte_ldbfc(q->vz);
    a->eye.vx = x;
    a->eye.vy = y;
    gte_intpl();
    a->eye.vz = z;
    w->v1AC.vx = a->cameraMatrix.t[0] = -x;
    w->v1AC.vy = a->cameraMatrix.t[1] = -y;
    w->v1AC.vz = a->cameraMatrix.t[2] = -z;
    {
        int ex, ey, ez;
        gte_mfc2(ex, 25);
        gte_mfc2(ey, 26);
        gte_mfc2(ez, 27);
        dx = ex - x;
        dz = ez - z;
        dy = ey - y;
    }
    ((SVECTOR *)&a->viewAnglesXY)->vx = w->v194.vx = ratan2(dy, dz);
    ((SVECTOR *)&a->viewAnglesXY)->vy = w->v194.vy = ratan2(dx, dz);
    RotMatrix(&w->v194, &a->cameraMatrix);
    TransposeMatrix(&a->cameraMatrix, &a->viewMatrix);
    ApplyMatrixLV(&a->viewMatrix, &w->v1AC, &w->v1AC);
    {
        vc = w->v1AC.vx;
        va = w->v1AC.vy;
        r = w->v1AC.vz;
        a->viewTranslation.vx = a->viewMatrix.t[0] = vc;
        a->viewTranslation.vy = a->viewMatrix.t[1] = va;
        a->viewTranslation.vz = a->viewMatrix.t[2] = r;
    }
}

/* Scratch layout of the trail renderer: the current ring's 16 projected
   points and the previous ring's 16 behind them. */
typedef struct {
    int pad;
    DVECTOR xy[32];
    s32 depth[32];
    s32 cue[32];
    char pad184[0x38];
    MATRIX local;
    MATRIX screen;
} TrailProjection;

/* The parameters are used directly: a typed local copy of either one
   reorders the prologue moves. */
#define ACT ((MenuEffectState *)actor)
#define PRJ ((TrailProjection *)scratch)

#ifdef REGION_INTERNATIONAL
/* The image and palette are adjacent VRAM rectangles. The image is 4 bpp. */
#define TRAIL_U ((short)(image->x % 64) * 4)
#define TRAIL_V ((short)(image->y % 256))
INCLUDE_ASM(OVL2_ASM "/game_800FE1E8", drawSpacedMenuTrailRings);
#else
/* The trail's 16 ring points, reread after every store to them. */
#define PTS (*(SVECTOR **)((char *)ACT + 0x104))

/* Sets a ring point's depth while the trail grows (state 1) or shrinks
   (state 3) through this ring; f20 counts eighths of a ring. */
#define TRAIL_Z(i) \
    if (ACT->ringTransitionSteps / 8 == ring - 1) { \
        if (ACT->ringState == 1) { \
            PTS[i].vz = (7 - (ACT->ringTransitionSteps - (ring - 1) * 8)) * 25000 / 64; \
        } else { \
            PTS[i].vz = 0; \
        } \
    } else if (ACT->ringTransitionSteps / 8 == ring) { \
        if (ACT->ringState == 3) { \
            PTS[i].vz = (-ACT->ringTransitionSteps % 8) * 25000 / 64; \
        } else { \
            PTS[i].vz = 0; \
        } \
    }

/* Draws the first seven rings of the trail and, after each ring's quads, a
   16-colour palette upload faded by the ring's depth cue. The cursor is
   advanced before the upload packet's words are written, so they go through
   the packet pointer and the list link through the saved cursor. */
int drawSpacedMenuTrailRings(void *actor, int scratch, int cursor)
{
    int idx;
    int ring;
    int tpage;
    int clut;
    int v;
    int *ot;
    int i;
    int mac;
    int uv0;
    int uv1;
    int uv2;
    int uv3;
    u_long *pkt;
    u_long *load;
    DVECTOR *p;
    DVECTOR *q;
    DVECTOR *prevP;
    DVECTOR *prevQ;
    int x;
    int y;
    int z;
    int *slot;
    int c;
    int *out;
    int k;

    idx = 0;
    ring = 0;
    tpage = *(u16 *)((char *)ACT + 0xB0);
    clut = *(u16 *)((char *)ACT + 0xB2);
    v = 0xE0 - ((ACT->ringScrollPhase << 2) & 0x1F);
    ot = (int *)ACT->activeOrderingTable;
    for (; ring < 7; ring++, idx += 8) {
        func_800A79A8(&((MenuEffectState *)menuEffects)->pathAngles[idx], &PRJ->local);
        func_800A6ED8(&PRJ->local, &ACT->pathPositions[idx]);
        func_800A6748(&ACT->viewMatrix, &PRJ->local, &PRJ->screen);
        gte_SetRotMatrix(&PRJ->screen);
        gte_SetTransMatrix(&PRJ->screen);
        i = 0;
        do {
            TRAIL_Z(i);
            gte_ldv0(&PTS[i]);
            i++;
            if (i < 16) {
                TRAIL_Z(i);
                gte_ldv1(&PTS[i]);
            } else {
                gte_rtps_b();
                gte_stsxy(&PRJ->xy[i - 1]);
                gte_stsz(&PRJ->depth[i - 1]);
                gte_swc2o(&PRJ->cue[i - 1], 24, 0);
                break;
            }
            i++;
            if (i < 16) {
                TRAIL_Z(i);
                gte_ldv2(&PTS[i]);
            } else {
                gte_rtpt_b();
                out = (int *)&PRJ->xy[i - 2];
                gte_swc2o(out, 12, 0);
                gte_swc2o(out, 13, 4);
                out = &PRJ->depth[i - 2];
                gte_mfc2(mac, 24);
                gte_swc2o(out, 17, 0);
                gte_swc2o(out, 18, 4);
                PRJ->cue[i - 2] = PRJ->cue[i - 1] = mac;
                break;
            }
            i++;
            gte_rtpt_b();
            out = (int *)&PRJ->xy[i - 3];
            gte_stsxy3c(out);
            out = &PRJ->depth[i - 3];
            gte_mfc2(mac, 8);
            gte_stsz3c(out);
            PRJ->cue[i - 3] = PRJ->cue[i - 2] = PRJ->cue[i - 1] = mac;
        } while (i < 16);
        if (ring != 0) {
            gte_ldfc123(0x800);
            pkt = (u_long *)cursor;
            i = 0;
            uv0 = (v << 8) | (clut << 16);
            {
                int page = (tpage << 16) | 0x1F;
                uv1 = (v << 8) | page;
            }
            uv2 = (v + 0x1F) << 8;
            uv3 = uv2 | 0x1F;
            for (; i < 16; i++) {
                if (ACT->ringState == 1 && ACT->ringTransitionSteps / 8 < ring - 1) {
                    break;
                }
                if (ACT->ringState == 3 && ring - 1 < ACT->ringTransitionSteps / 8) {
                    break;
                }
                x = (i + 1) % 16;
                prevP = &PRJ->xy[i + 16];
                prevQ = &PRJ->xy[x + 16];
                p = &PRJ->xy[i];
                q = &PRJ->xy[x];
                if (prevP->vx < 0 && prevQ->vx < 0 && p->vx < 0 && q->vx < 0) {
                    continue;
                }
                if (prevP->vy < 0 && prevQ->vy < 0 && p->vy < 0 && q->vy < 0) {
                    continue;
                }
                if (prevP->vx > 320 && prevQ->vx > 320 && p->vx > 320 && q->vx > 320) {
                    continue;
                }
                if (prevP->vy > 480 && prevQ->vy > 480 && p->vy > 480 && q->vy > 480) {
                    continue;
                }
                x = *(int *)prevP;
                c = *(int *)p;
                z = *(int *)q;
                gte_mtc2(x, 12);
                gte_mtc2(c, 13);
                gte_mtc2(z, 14);
                pkt[2] = x;
                pkt[6] = c;
                gte_nclip_b();
                pkt[1] = 0x2C838383;
                y = *(int *)prevQ;
                pkt[8] = z;
                pkt[4] = y;
                {
                    int side;

                    gte_mfc2_n(side, 24);
                    if (side < 0) {
                        continue;
                    }
                }
                pkt[3] = uv0;
                pkt[5] = uv1;
                pkt[7] = uv2;
                pkt[9] = uv3;
                x = PRJ->depth[i + 16] >> 8;
                if (x >= 0x100) {
                    x = 0xFF;
                }
                slot = (int *)((x << 2) + (int)ot);
                pkt[0] = *slot | 0x09000000;
                *slot = (u_long)pkt << 8 >> 8;
                pkt += 10;
            }
            cursor = (int)pkt;
            load = (u_long *)cursor;
            cursor += 0x34;
            pkt[0] = 0x0C000000;
            pkt[1] = 0xA0000000;
            pkt[12] = 0x01000000;
            pkt[2] = 0x00D103F0;
            pkt[3] = 0x00010010;
            gte_ldrfc(displayControl->clearR << 4);
            gte_ldgfc(displayControl->clearG << 4);
            gte_ldbfc(displayControl->clearB << 4);
            for (k = 0; k < 16; k++) {
                x = ((s16 *)((char *)ACT + 0xBC))[k];
                y = PRJ->cue[0];
                gte_mtc2(x, 28);
                gte_mtc2(y, 8);
                gte_intpl();
                gte_mfc2_n(y, 29);
                ((u16 *)pkt)[k + 8] = y;
            }
            x = (PRJ->depth[16] >> 8) + 5;
            if (x >= 0x100) {
                x = 0xFF;
            }
            {
                int *head = (int *)((x << 2) + (int)ot);
                addPrims_lu(head, load, load);
            }
        }
        for (i = 0; i < 16; i++) {
            x = *(int *)&PRJ->xy[i];
            y = PRJ->depth[i];
            c = PRJ->cue[i];
            *(int *)&PRJ->xy[i + 16] = x;
            PRJ->depth[i + 16] = y;
            PRJ->cue[i + 16] = c;
        }
    }
    return cursor;
}

#undef PTS
#undef TRAIL_Z
#endif

/* Draws the 16-ring trail as textured quads between consecutive rings.
   One variable carries the neighbour index, the copied corner words and the
   table bucket, another the three packed words: both stay out of the loop
   pass and keep their registers. The store operands share one pointer so
   the following depth-cue addresses are computed again. */
int drawConsecutiveMenuTrailRings(void *actor, int scratch, int cursor)
{
    int idx;
    int ring;
    int tpage;
    int clut;
    int scroll;
    int *ot;
    int i;
    int mac;
    int v;
    int uv0;
#ifndef REGION_INTERNATIONAL
    int uv1;
    int uv2;
#endif
    u_long *pkt;
    DVECTOR *p;
    DVECTOR *q;
    DVECTOR *prevP;
    DVECTOR *prevQ;
    int x;
    int y;
    int z;
    int *slot;
    int c;
    int *out;

#ifdef REGION_INTERNATIONAL
    RECT *image = menuTrailRects;
    RECT *palette = &menuTrailRects[1];

    idx = 48;
    ring = 0;
    scroll = (ACT->ringScrollPhase & 7) << 2;
    ot = (int *)ACT->activeOrderingTable;
    tpage = getTPage(0, 0, image->x, image->y);
    clut = getClut(palette->x, palette->y);
#else
    idx = 48;
    ring = 0;
    tpage = *(u16 *)((char *)ACT + 0xB0);
    clut = *(u16 *)((char *)ACT + 0xB2);
    scroll = (ACT->ringScrollPhase & 7) << 2;
    ot = (int *)ACT->activeOrderingTable;
#endif
    for (; ring < 16; ring++, idx++) {
        func_800A79A8(&ACT->pathAngles[idx], &PRJ->local);
        func_800A6ED8(&PRJ->local, &ACT->pathPositions[idx]);
        func_800A6748(&ACT->viewMatrix, &PRJ->local, &PRJ->screen);
        gte_SetRotMatrix(&PRJ->screen);
        gte_SetTransMatrix(&PRJ->screen);
        i = 0;
        do {
            SVECTOR *points = *(SVECTOR **)((char *)ACT + 0x104);
            gte_ldv0(&points[i]);
            if (++i >= 16) {
                gte_rtps_b();
                gte_stsxy(&PRJ->xy[i - 1]);
                gte_stsz(&PRJ->depth[i - 1]);
                gte_swc2o(&PRJ->cue[i - 1], 24, 0);
                break;
            }
            gte_ldv1(&points[i]);
            if (++i >= 16) {
                gte_rtpt_b();
                out = (int *)&PRJ->xy[i - 2];
                gte_swc2o(out, 12, 0);
                gte_swc2o(out, 13, 4);
                out = &PRJ->depth[i - 2];
                gte_mfc2(mac, 24);
                gte_swc2o(out, 17, 0);
                gte_swc2o(out, 18, 4);
                PRJ->cue[i - 2] = PRJ->cue[i - 1] = mac;
                break;
            }
            gte_ldv2(&points[i]);
            i++;
            gte_rtpt_b();
            out = (int *)&PRJ->xy[i - 3];
            gte_stsxy3c(out);
            out = &PRJ->depth[i - 3];
            gte_mfc2(mac, 8);
            gte_stsz3c(out);
            PRJ->cue[i - 3] = PRJ->cue[i - 2] = PRJ->cue[i - 1] = mac;
        } while (i < 16);
        if (ring != 0) {
            gte_ldfc123(0x800);
            pkt = (u_long *)cursor;
            i = 0;
#ifndef REGION_INTERNATIONAL
            v = ((((ring - 1) & 7) << 2) - scroll) & 0x1F;
            uv0 = (v + 0xC0) << 8;
            uv1 = (v + 0xC7) << 8;
            uv2 = uv1 | 0x1F;
#endif
            for (; i < 16; i++) {
                if (ACT->ringState == 1 && ACT->ringTransitionSteps - 48 < ring) {
                    break;
                }
                if (ACT->ringState == 3 && ring < ACT->ringTransitionSteps - 48) {
                    break;
                }
                x = (i + 1) % 16;
                prevP = &PRJ->xy[i] + 16;
                prevQ = &PRJ->xy[x] + 16;
                p = &PRJ->xy[i];
                q = &PRJ->xy[x];
                if (prevP->vx < 0 && prevQ->vx < 0 && p->vx < 0 && q->vx < 0) {
                    continue;
                }
                if (prevP->vy < 0 && prevQ->vy < 0 && p->vy < 0 && q->vy < 0) {
                    continue;
                }
                if (prevP->vx > 320 && prevQ->vx > 320 && p->vx > 320 && q->vx > 320) {
                    continue;
                }
#ifdef REGION_INTERNATIONAL
                if (prevP->vy > 512 && prevQ->vy > 512 && p->vy > 512 && q->vy > 512) {
#else
                if (prevP->vy > 480 && prevQ->vy > 480 && p->vy > 480 && q->vy > 480) {
#endif
                    continue;
                }
                x = *(int *)prevP;
                y = *(int *)prevQ;
                pkt[2] = x;
                pkt[4] = y;
                x = *(int *)p;
                y = *(int *)q;
                z = 0x2C838383;
                pkt[1] = z;
#ifdef REGION_INTERNATIONAL
                pkt[6] = x;
                pkt[8] = y;
                uv0 = TRAIL_U;
                v = ((((ring - 1) & 7) << 2) - scroll) & 0x1F;
                pkt[3] = uv0 | ((v + TRAIL_V) << 8) | (clut << 16);
                pkt[5] = (TRAIL_U + 31) | ((v + TRAIL_V) << 8) | (tpage << 16);
                pkt[7] = TRAIL_U | ((v + TRAIL_V + 7) << 8);
                pkt[9] = (TRAIL_U + 31) | ((v + TRAIL_V + 7) << 8);
#else
                z = uv0 | (clut << 16);
                pkt[3] = z;
                pkt[7] = uv1;
                z = (tpage << 16) | 0x1F;
                pkt[5] = uv0 | z;
                pkt[6] = x;
                pkt[8] = y;
                pkt[9] = uv2;
#endif
                x = PRJ->depth[i + 16] >> 8;
                if (x >= 0x100) {
                    x = 0xFF;
                }
                slot = (int *)((x << 2) + (int)ot);
                pkt[0] = *slot | 0x09000000;
                *slot = (u_long)pkt << 8 >> 8;
                pkt += 10;
            }
            cursor = (int)pkt;
        }
        for (i = 0; i < 16; i++) {
            x = *(int *)&PRJ->xy[i];
            y = PRJ->depth[i];
            c = PRJ->cue[i];
            *(int *)&PRJ->xy[i + 16] = x;
            PRJ->cue[i + 16] = c;
            PRJ->depth[i + 16] = y;
        }
    }
    return cursor;
}

#undef ACT
#undef PRJ

int runMenuRingTrailFrame(char *a0, int a1, int a2)
{
    advanceMenuTrailPath((MenuEffectState *)a0, (Unk801016A4_1 *)a1);
    a2 = drawConsecutiveMenuTrailRings(a0, a1, drawSpacedMenuTrailRings(a0, a1, a2));
    if (((MenuEffectState *)a0)->ringState == 1) {
        if (((MenuEffectState *)a0)->ringTransitionSteps / 8 >= 0xC) {
            ((MenuEffectState *)a0)->ringTransitionSteps = 0;
            ((MenuEffectState *)a0)->ringState = 2;
#ifndef REGION_INTERNATIONAL
            OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
            OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
            OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
            OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
            OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
#endif
        }
    } else if (((MenuEffectState *)a0)->ringState == 3 && ((MenuEffectState *)a0)->ringTransitionSteps / 8 >= 0xC) {
        ((MenuEffectState *)a0)->ringTransitionSteps = 0;
        ((MenuEffectState *)a0)->ringState = 0;
    }
    return a2;
}

void startMenuPathSprites(void)
{
    ((MenuEffectState *)menuEffects)->spriteState = 1;
    ((MenuEffectState *)menuEffects)->spriteTransitionSteps = 0;
}

void retractMenuPathSprites(void)
{
    char *p = menuEffects;
    ((MenuEffectState *)p)->spriteState = 3;
    ((MenuEffectState *)p)->spriteTransitionSteps = 0;
}

#ifdef REGION_INTERNATIONAL
void setMenuPathSpriteState(int state)
{
    ((MenuEffectState *)menuEffects)->spriteState = state;
    ((MenuEffectState *)menuEffects)->spriteTransitionSteps = 0;
}
#endif

#define TRAIL_A ((MenuEffectState *)arg)
/* FAKE(expr): the four position loads put the scaled index before the base. */
#define trailPoint(i) ((VECTOR *)((i) * sizeof(VECTOR) + (u32)TRAIL_A->spriteOffsets))

void initMenuPathSprites(void *arg)
{
    int i;
    int t;
    VECTOR *e;

    for (i = 0; i < 0x30; i++) {
        TRAIL_A->spritePathIndices[i] = func_800ADD48() % 64;
        t = rcos(func_800ADD48() & 0xFFF);
        t = t * (func_800ADD48() % 1536);
        e = trailPoint(i);
        if (t < 0)
            t += 0xFFF;
        e->vx = t >> 12;
        t = rsin(func_800ADD48() & 0xFFF);
        t = t * (func_800ADD48() % 1536);
        e = trailPoint(i);
        if (t < 0)
            t += 0xFFF;
        e->vy = t >> 12;
        TRAIL_A->spriteOffsets[i].vz = func_800ADD48() % 1562;
        e = trailPoint(i);
        if (e->vx < 0)
            e->vx -= 0x180;
        else
            e->vx += 0x180;
        e = trailPoint(i);
        if (e->vy < 0)
            e->vy -= 0x180;
        else
            e->vy += 0x180;
    }
}
#undef trailPoint
#undef TRAIL_A

#ifdef REGION_INTERNATIONAL
extern RECT menuSpriteRects[2];
#endif

POLY_FT4 *advanceAndDrawMenuPathSprites(MenuEffectState *a, Unk80100B94_W *w, POLY_FT4 *p)
{
    int *ot;
    int i;
    int z;
    int size;
    int x1, y0, y1;
    POLY_FT4 *ret;
    int *o;

#ifdef REGION_INTERNATIONAL
    RECT *image = menuSpriteRects;
    RECT *palette = &menuSpriteRects[1];
#endif

    z = a->pathSteps;
    ot = (int *)a->activeOrderingTable;
    if (z != 0) {
        for (i = 0; i < 0x30; i++) {
            short *q = (short *)(i * 2 + (int)a->spritePathIndices); /* FAKE(expr): integer arithmetic puts the index first in the addu */
            y0 = *q; /* FAKE(var): the sprite loop's top edge; sharing it puts both in a0 */
            y0 += z;
            if (y0 >= 0x3E)
                y0 %= 0x3E;
            *q = y0;
        }
    }
    gte_ldrfc(displayControl->clearR << 4);
    gte_ldgfc(displayControl->clearG << 4);
    gte_ldbfc(displayControl->clearB << 4);
    gte_ldrgbdir(0x2CB4B4B4);
    for (i = 0; i < 0x30; i++) {
        if (a->spriteState == 1 && a->spriteTransitionSteps < a->spritePathIndices[i])
            continue;
        if (a->spriteState == 3 && a->spritePathIndices[i] < a->spriteTransitionSteps)
            continue;
        RotMatrix((SVECTOR *)&((MenuEffectState *)menuEffects)->viewAnglesXY, &w->m44);
        func_800A6ED8(&w->m44, &((MenuEffectState *)menuEffects)->spriteOffsets[i]);
        z = a->spritePathIndices[i];
        RotMatrix(&a->pathAngles[z], &w->m64);
        func_800A6ED8(&w->m64, &a->pathPositions[z]);
        func_800A6748(&w->m64, &w->m44, &w->m4);
        func_800A6748(&a->viewMatrix, &w->m4, &w->m24);
        gte_SetRotMatrix(&w->m24);
        gte_SetTransMatrix(&w->m24);
        gte_mtc2z(0);
        gte_mtc2z(1);
        gte_rtps();
#ifdef REGION_INTERNATIONAL
        *(int *)&p->u0 = (getClut(palette->x, palette->y) << 16) | (TRAIL_V << 8) | TRAIL_U;
        *(int *)&p->u1 = (getTPage(0, 0, image->x, image->y) << 16) | (TRAIL_V << 8) | (TRAIL_U + 15);
        *(short *)&p->u2 = ((TRAIL_V + 15) << 8) | TRAIL_U;
        *(short *)&p->u3 = ((TRAIL_V + 15) << 8) | (TRAIL_U + 15);
#else
        *(int *)&p->u0 = 0x343FE020;
        *(int *)&p->u1 = 0x000FE02F;
        *(short *)&p->u2 = 0xEF20;
        *(short *)&p->u3 = 0xEF2F;
#endif
        gte_mfc2(z, 19);
        gte_swc2o(w, 14, 0xA0);
        if (z <= 0)
            continue;
        gte_dpcs_b();
        size = 0xFA00 / z;
        if (size < 2)
            size = 2;
        w->depthBucket = z >> 8;
        z = w->xA0 - (size >> 2);
        x1 = z + (size >> 1);
        y0 = w->yA2 - (size >> 1);
        if (x1 < 0)
            continue;
        if (z > 0x140)
            continue;
        y1 = y0 + size;
        if (y1 < 0)
            continue;
#ifdef REGION_INTERNATIONAL
        if (y0 > 0x200)
#else
        if (y0 > 0x1E0)
#endif
            continue;
        *(int *)&p->x0 = (y0 << 16) | z;
        *(int *)&p->x1 = (y0 << 16) | x1;
        *(int *)&p->x2 = (y1 << 16) | z;
        *(int *)&p->x3 = (y1 << 16) | x1;
        gte_strgbo(p, 4);
        z = w->depthBucket;
        if (z >= 0x100)
            z = 0xFF;
        o = (int *)(z * 4 + (int)ot); /* FAKE(expr): integer arithmetic puts the index first in the addu */
        p->tag = *o | 0x09000000;
        *o = (u_long)p << 8 >> 8;
        p++;
    }
    ret = p;
    if (a->spriteState == 1 && a->spriteTransitionSteps >= 0x40) {
        a->spriteTransitionSteps = 0;
        a->spriteState = 2;
    }
    if (a->spriteState == 3 && a->spriteTransitionSteps >= 0x40) {
        a->spriteTransitionSteps = 0;
        a->spriteState = 0;
    }
    return ret;
}

#ifdef REGION_INTERNATIONAL
#undef TRAIL_U
#undef TRAIL_V
#endif

void startSaveMenuTrails(void) {
    ((MenuEffectState *)menuEffects)->saveTrailState = 1;
    ((MenuEffectState *)menuEffects)->saveTrailStopFrames = 0;
}

void requestSaveMenuTrailStop(void)
{
    int *p = *(int **)&menuEffects;
    p[7] = 3;
    p[10] = 0;
}

/* The record comes in as void * (functions.h); a local copy of the pointer changes the saved-register order. */
#define TRAIL_A ((MenuEffectState *)arg)

void resetMenuTrailAtViewEdge(int i, void *arg)
{
    int z;
    short w, h;
    int x, y;
    int j;

    z = func_800ADD48() & 0x3FFF;
    w = z * 0xA0 / 0xFA;
    h = z * 0xF0 / 0xFA;
    switch (func_800ADD48() & 3) {
    case 0:
        x = w;
#ifdef REGION_INTERNATIONAL
        y = (func_800ADD48() % 0x200 - 0x100) * z / 0xFA;
#else
        y = (func_800ADD48() % 0x1E0 - 0xF0) * z / 0xFA;
#endif
        TRAIL_A->trailPositions[i]->vx = x;
        TRAIL_A->trailPositions[i]->vy = y;
        TRAIL_A->trailPositions[i]->vz = z;
        TRAIL_A->trailAngles[i]->vx = func_800ADD48() & 0x1FF;
        TRAIL_A->trailAngles[i]->vy = func_800ADD48() & 0xDFF;
        TRAIL_A->trailAngles[i]->vz = 0;
        break;
    case 1:
        x = -w;
#ifdef REGION_INTERNATIONAL
        y = (func_800ADD48() % 0x200 - 0x100) * z / 0xFA;
#else
        y = (func_800ADD48() % 0x1E0 - 0xF0) * z / 0xFA;
#endif
        TRAIL_A->trailPositions[i]->vx = x;
        TRAIL_A->trailPositions[i]->vy = y;
        TRAIL_A->trailPositions[i]->vz = z;
        TRAIL_A->trailAngles[i]->vx = func_800ADD48() & 0x1FF;
        TRAIL_A->trailAngles[i]->vy = func_800ADD48() & 0x5FF;
        TRAIL_A->trailAngles[i]->vz = 0;
        break;
    case 2:
        x = (func_800ADD48() % 0x140 - 0xA0) * z / 0xFA;
        y = h;
        TRAIL_A->trailPositions[i]->vx = x;
        TRAIL_A->trailPositions[i]->vy = y;
        TRAIL_A->trailPositions[i]->vz = z;
        TRAIL_A->trailAngles[i]->vx = func_800ADD48() & 0xDFF;
        TRAIL_A->trailAngles[i]->vy = func_800ADD48() & 0xFFF;
        TRAIL_A->trailAngles[i]->vz = 0;
        break;
    case 3:
        x = (func_800ADD48() % 0x140 - 0xA0) * z / 0xFA;
        y = -h;
        TRAIL_A->trailPositions[i]->vx = x;
        TRAIL_A->trailPositions[i]->vy = y;
        TRAIL_A->trailPositions[i]->vz = z;
        TRAIL_A->trailAngles[i]->vx = func_800ADD48() & 0x5FF;
        TRAIL_A->trailAngles[i]->vy = func_800ADD48() & 0xFFF;
        TRAIL_A->trailAngles[i]->vz = 0;
        break;
    }
    for (j = 1; j < 15; j++) {
        TRAIL_A->trailAngles[i][j].vx = TRAIL_A->trailAngles[i][j - 1].vx;
        TRAIL_A->trailAngles[i][j].vy = TRAIL_A->trailAngles[i][j - 1].vy;
        TRAIL_A->trailAngles[i][j].vz = TRAIL_A->trailAngles[i][j - 1].vz;
        TRAIL_A->trailPositions[i][j].vx = TRAIL_A->trailPositions[i][j - 1].vx;
        TRAIL_A->trailPositions[i][j].vy = TRAIL_A->trailPositions[i][j - 1].vy;
        TRAIL_A->trailPositions[i][j].vz = TRAIL_A->trailPositions[i][j - 1].vz;
    }
}
#undef TRAIL_A

void *appendMenuTrailDrawMode(int mode, void *ot, void *p)
{
    SetDrawMode(p, 0, 0, (mode & 3) << 5, 0);
    addPrims_lu(ot, p, p);
    return (DR_MODE *)p + 1;
}

void initTrailGeometry(MenuEffectState *arg)
{
    int i, a, cosine, sine;

    arg->trailAngles = (SVECTOR **)allocResidentBytes(0xC);
    arg->trailPositions = (VECTOR **)allocResidentBytes(0xC);
    arg->trailVertices = (SVECTOR *)allocResidentBytes(0x28);
    for (i = 0; i < 3; i++) {
        arg->trailAngles[i] = (SVECTOR *)allocResidentBytes(0x78);
        arg->trailPositions[i] = (VECTOR *)allocResidentBytes(0xF0);
        resetMenuTrailAtViewEdge(i, arg);
    }
    i = 1;
    a = -0x200;
    ((int *)arg->trailVertices)[0] = 0;
    ((int *)arg->trailVertices)[1] = 0;
    for (; i < 5; i++) {
        cosine = rcos(a);
        sine = rsin(a);
        *(int *)&arg->trailVertices[i].vx = ((cosine / 32) & 0xFFFF) | ((u32)(sine / 32) << 16);
        *(int *)&arg->trailVertices[i].vz = 0;
        a += 0x400;
    }
    *(int *)&arg->trailStep.vx = 0;
    *(int *)&arg->trailStep.vz = 0x200;
}

void resetMenuTrailView(MenuEffectState *a, Unk801016A4_1 *b)
{
    a->viewAnglesXY = 0; a->viewAngleZAndPad = 0; a->eye.vx = 0; a->eye.vy = 0; a->eye.vz = 0;
    RotMatrix((SVECTOR *)&a->viewAnglesXY, &a->cameraMatrix);
    b->vD8.vx = -a->eye.vx;
    b->vD8.vy = -a->eye.vy;
    b->vD8.vz = -a->eye.vz;
    func_800A6ED8(&a->cameraMatrix, &b->vD8);
    a->viewMatrix = a->cameraMatrix;
    TransposeMatrix(&a->cameraMatrix, &a->viewMatrix);
    ApplyMatrixLV(&a->viewMatrix, &b->vD8, &a->viewTranslation);
    func_800A6ED8(&a->viewMatrix, &a->viewTranslation);
}

void projectMenuTrailSection(void *a, void *b, int n)
{
    SVECTOR *v = (SVECTOR *)a;
    int i = 0;
    long *out = (long *)((char *)b + 0x60);
    MATRIX *m = (MATRIX *)((char *)b + 0x40);

    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    do {
        gte_ldv0(v);
        v++;
        i++;
        if (i >= n) {
            gte_rtpt();
            gte_swc2o(&out[i - 1], 12, 0);
            return;
        }
        gte_ldv1(v);
        v++;
        i++;
        if (i >= n) {
            gte_rtpt();
            gte_swc2o(&out[i - 2], 12, 0);
            gte_swc2o(&out[i - 1], 13, 0);
            return;
        }
        gte_ldv2(v);
        v++;
        gte_rtpt();
        i++;
        gte_stsxy3(&out[i - 3], &out[i - 2], &out[i - 1]);
    } while (i < n);
}

/* Join each corner to the centre in the current and previous trail sections. */
void *drawMenuTrailSegment(void *trail, void *vertices, int n, void *prim)
{
    unsigned int *ot;
    int count, corner; /* FAKE(var): separate corner index keeps the count increment at loop entry. */
    DVECTOR *v = vertices;
    POLY_G4 *p = prim;
    short c0, c1;
    unsigned int w;

    ot = (unsigned int *)((MenuEffectState *)trail)->activeOrderingTable;
    count = corner = 1;

    c0 = 0x40 - (n << 6) / 15;
    c1 = 0x40 - ((n + 1) << 6) / 15;
    do {
        count++;
        w = c0 | (c0 << 8);
        w |= (c0 << 16);
        *(unsigned int *)&p->r0 = w;
        *(unsigned int *)&p->r1 = w;
        w = c1 | (c1 << 8);
        w |= (c1 << 16);
        *(unsigned int *)&p->r2 = w;
        *(unsigned int *)&p->r3 = w;
        *(unsigned int *)&p->x0 = ((unsigned int)v->vy << 16) | (unsigned short)v->vx;
        *(unsigned int *)&p->x1 = ((unsigned int)v[corner].vy << 16) | (unsigned short)v[corner].vx;
        *(unsigned int *)&p->x2 = ((unsigned int)v[5].vy << 16) | (unsigned short)v[5].vx;
        *(unsigned int *)&p->x3 = ((unsigned int)v[corner + 5].vy << 16) | (unsigned short)v[corner + 5].vx;

        p->code = 0x3A;
        *(unsigned int *)p = *ot | 0x08000000;
        *ot = ((unsigned int)p << 8) >> 8;

        p++;
        corner++;
    } while (count < 5);
    return p;
}

int hasMenuTrailPointInView(int *p)
{
    int result = 0;
    int i;

    for (i = 0; i < 15; i++)
    {
        int x = p[2];
        int y = p[1];
        int z = p[0];
        int q1;
        int q2;

        p += 4;

        if (x > 0x8000)
            continue;
        if (x < 0x1000)
            continue;

        q1 = x * 160 / 250;
        q2 = x * 240 / 250;

        if (z < -q1 || q1 < z)
            continue;
        if (y < -q2 || q2 < y)
            continue;

        result = 1;
    }

    return result;
}

void *advanceAndDrawMenuTrails(MenuEffectState *a, Unk801016A4_1 *w, void *prim)
{
    int i, j, k;

    prim = appendMenuTrailDrawMode(0, a->activeOrderingTable, prim);
    for (i = 0; i < 3; i++) {
        for (j = 14; j > 0; j--) {
            a->trailPositions[i][j].vx = a->trailPositions[i][j - 1].vx;
            a->trailPositions[i][j].vy = a->trailPositions[i][j - 1].vy;
            a->trailPositions[i][j].vz = a->trailPositions[i][j - 1].vz;
            a->trailAngles[i][j].vx = a->trailAngles[i][j - 1].vx;
            a->trailAngles[i][j].vy = a->trailAngles[i][j - 1].vy;
            a->trailAngles[i][j].vz = a->trailAngles[i][j - 1].vz;
        }
        a->trailAngles[i]->vx += func_800ADD48() & 0x1F;
        a->trailAngles[i]->vy += func_800ADD48() & 0x1F;
        a->trailAngles[i]->vz += func_800ADD48() & 0x1F;
        RotMatrix(a->trailAngles[i], &w->m0);
        func_800A6ED8(&w->m0, &a->trailPositions[i][1]);
        gte_SetRotMatrix(w);
        gte_SetTransMatrix(w);
        gte_ldv0(&a->trailStep);
        gte_rtv0tr();
        gte_stlvnl(a->trailPositions[i]);
        if (hasMenuTrailPointInView((int *)a->trailPositions[i]) == 0) {
            resetMenuTrailAtViewEdge(i, a);
        } else {
            for (j = 0; j < 15; j++) {
                RotMatrix(&a->trailAngles[i][j], &w->m0);
                func_800A6ED8(&w->m0, &a->trailPositions[i][j]);
                func_800A6748(&a->viewMatrix, &w->m0, &w->m40);
                projectMenuTrailSection(a->trailVertices, w, 5);
                if (j != 0)
                    prim = drawMenuTrailSegment(a, w->currentSectionSxy, j - 1, prim);
                for (k = 0; k < 5; k++)
                    w->previousSectionSxy[k] = w->currentSectionSxy[k];
            }
        }
    }
    return appendMenuTrailDrawMode(1, a->activeOrderingTable + 0x3FC, prim);
}

void *runMenuTrailFrame(MenuEffectState *a, Unk801016A4_1 *work, void *prim)
{
    void *cursor = prim;
    Unk801016A4_1 *w;

    if (a->saveTrailState == 1)
        a->saveTrailState = 2;
    if (a->saveTrailState == 3) {
        if (a->saveTrailStopFrames < 60)
            a->saveTrailStopFrames++;
        else
            a->saveTrailState = 0;
    }
    w = work;
    resetMenuTrailView(a, w);
    return advanceAndDrawMenuTrails(a, w, cursor);
}

void initMenuEffects(void)
{
    char *p;
    int i;
    int a, j, r;
    short *e;

#ifdef REGION_INTERNATIONAL
    menuEffects = p = (char *)allocResidentBytes(0x124);
#else
    menuEffects = p = (char *)allocResidentBytes(0x110);
#endif
    *(int *)(p + 0x80) = (int)allocResidentBytes(0x200);
    *(int *)(p + 0x84) = (int)allocResidentBytes(0x400);
    *(int *)(p + 0xDC) = (int)allocResidentBytes(0x60);
    *(int *)(p + 0xE0) = (int)allocResidentBytes(0x300);
    *(int *)(p + 0x104) = (int)allocResidentBytes(0x80);
    for (i = 0; i < 0x10; i++) {
        a = i << 8;
        r = rcos(a);
        j = i * 8;
        e = (short *)(j + *(int *)(p + 0x104));
        *e = r / 2;
        r = rsin(a);
        *(short *)(&(*(char **)(p + 0x104))[j + 2]) = r / 2;
        *(short *)(&(*(char **)(p + 0x104))[j + 4]) = 0;
    }
    ((MenuEffectState *)p)->effectFrame = 0;
    ((MenuEffectState *)p)->ringState = 0;
    ((MenuEffectState *)p)->spriteState = 0;
    ((MenuEffectState *)p)->saveTrailState = 0;
    initMenuRingTrail(p);
    initMenuPathSprites(p);
    initTrailGeometry((MenuEffectState *)p);
}

/* One frame of the effect: sets the screen offset (160, 240), the projection
   distance and the depth-cue coefficients, runs whichever of the three
   drawers are switched on (the third only when the first two are off), each
   taking and returning the packet cursor, and counts the frame. */
int drawMenuEffects(int prim)
{
    char *s;
    int first;
    int second;

    s = menuEffects;
    gte_ctc2(0xA00000, 24);
    gte_ctc2(0xF00000, 25);
    gte_ctc2(0xFA, 26);
    gte_ctc2(-0x2BB0, 27);
    gte_ctc2(0x1555000, 28);
    first = ((MenuEffectState *)s)->ringState;
    second = ((MenuEffectState *)s)->spriteState;
    if (first != 0) {
        prim = runMenuRingTrailFrame(s, 0x1F800000, prim);
    }
    if (second != 0) {
        prim = (int)advanceAndDrawMenuPathSprites((MenuEffectState *)s, (Unk80100B94_W *)0x1F800000, (POLY_FT4 *)prim);
    }
    if (first == 0 && second == 0 && ((MenuEffectState *)s)->saveTrailState != 0) {
        prim = (int)runMenuTrailFrame((MenuEffectState *)s, (Unk801016A4_1 *)0x1F800000, (void *)prim);
    }
    (((MenuEffectState *)s)->effectFrame)++;
    return prim;
}

#ifndef REGION_INTERNATIONAL
#define MAP_VIEW ((GroundView *)groundView)

void allocateGroundView(short mode)
{
    groundView = (char *)allocResidentBytes(sizeof(GroundView));
    MAP_VIEW->seconds = -1;
}

void resetGroundViewMotion(void)
{
    short *p = (short *)groundView;

    p[0x48] = 0x80;
    p[0x49] = 0x80;
    ((GroundView *)p)->targetSpeed = 0;
    ((GroundView *)p)->targetTicks = 0;
    p[0x3E] = 0;
    p[0x3F] = 0;
    p[0x40] = 0;
}

void halveGroundMatrixRowsXZ(MATRIX *m)
{
    m->m[0][0] >>= 1;
    m->m[0][1] >>= 1;
    m->m[0][2] >>= 1;
    m->m[2][0] >>= 1;
    m->m[2][1] >>= 1;
    m->m[2][2] >>= 1;
}

void updateGroundViewCamera(void)
{
    VECTOR neg;
    VECTOR out;
    SVECTOR sv;
    MATRIX m;
    int flag;
    int dx, dy, dz;
    int n, x, bx, by;

    SetGeomOffset(OVL2_GS->records[0][5].offsetX + 0x9A, (short)OVL2_GS->records[0][5].offsetY + 0x9A);
    if (MAP_VIEW->phase == 0 && menuGraphics[0x14] >= 0x52) {
        if (menuGraphics[0x14] < 0x72) {
            MAP_VIEW->orbitAngles.vx = 0x400 - (menuGraphics[0x14] - 0x52) * 16;
            MAP_VIEW->orbitAngles.vy = menuGraphics[0x14] * 8 + 0x570;
            MAP_VIEW->orbitAngles.vz = 0;
            MAP_VIEW->orbitDistance = 0x8000 - (menuGraphics[0x14] - 0x52) * (0x8000 - 0x125C) / 32;
            x = MAP_VIEW->targetX / 256 * (n = 0x72 - menuGraphics[0x14]) / 32; /* FAKE(expr): n is taken after the division by 256 */
            by = (short)OVL2_GS->records[0][5].offsetY;
            bx = OVL2_GS->records[0][5].offsetX + 0x9A;
            x += bx;
            by += 0x9A;
            SetGeomOffset(x, by - (MAP_VIEW->targetZ / 256 * n / 32) * 2);
        } else {
            goto far; /* FAKE(goto): two separate range tests share one else block */
        }
    } else {
    far:
        MAP_VIEW->orbitAngles.vx = 0x200;
        MAP_VIEW->orbitAngles.vy = 0x900;
        MAP_VIEW->orbitAngles.vz = 0;
        MAP_VIEW->orbitDistance = 0x125C;
        SetGeomOffset(OVL2_GS->records[0][5].offsetX + 0x9A, (short)OVL2_GS->records[0][5].offsetY + 0x9A);
    }
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = MAP_VIEW->orbitDistance;
    RotMatrixYXZ(&MAP_VIEW->orbitAngles, &m);
    func_800A6ED8(&m, (VECTOR *)&MAP_VIEW->targetX);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0tr();
    gte_stlvnl(&MAP_VIEW->eye);
    gte_stflg(&flag);
    dx = MAP_VIEW->targetX - MAP_VIEW->eye.vx;
    dz = MAP_VIEW->targetZ - MAP_VIEW->eye.vz;
    dy = MAP_VIEW->targetY - MAP_VIEW->eye.vy;
    MAP_VIEW->viewAngles.vx = -ratan2(dy, SquareRoot0(dx * dx + dz * dz));
    MAP_VIEW->viewAngles.vy = ratan2(dx, dz);
    MAP_VIEW->viewAngles.vz = 0;
    RotMatrixYXZ(&MAP_VIEW->viewAngles, &MAP_VIEW->cameraMatrix);
    neg.vx = -MAP_VIEW->eye.vx;
    neg.vy = -MAP_VIEW->eye.vy;
    neg.vz = -MAP_VIEW->eye.vz;
    func_800A6ED8(&MAP_VIEW->cameraMatrix, &neg);
    MAP_VIEW->viewMatrix = MAP_VIEW->cameraMatrix;
    TransposeMatrix(&MAP_VIEW->cameraMatrix, &MAP_VIEW->viewMatrix);
    halveGroundMatrixRowsXZ(&MAP_VIEW->viewMatrix);
    ApplyMatrixLV(&MAP_VIEW->viewMatrix, &neg, &out);
    func_800A6ED8(&MAP_VIEW->viewMatrix, &out);
}

void initGroundShadeColors(void)
{
    *(int *)((char *)groundView + 0x894) = 0x804040;
    *(int *)((char *)groundView + 0x898) = 0x606040;
    *(int *)((char *)groundView + 0x89C) = 0x608040;
    *(int *)((char *)groundView + 0x8A0) = 0x408040;
    *(int *)((char *)groundView + 0x8A4) = 0x408060;
    *(int *)((char *)groundView + 0x8A8) = 0x408080;
    *(int *)((char *)groundView + 0x8AC) = 0x406080;
    *(int *)((char *)groundView + 0x8B0) = 0x404080;
    *(int *)((char *)groundView + 0x8B4) = 0x404060;
    *(int *)((char *)groundView + 0x8B8) = 0x849494;
    *(int *)((char *)groundView + 0x8BC) = 0x90A0A0;
    *(int *)((char *)groundView + 0x8C0) = 0xACB4B4;
    *(int *)((char *)groundView + 0x8C4) = 0xB4C4C4;
    *(int *)((char *)groundView + 0x8C8) = 0xC8D2D2;
    *(int *)((char *)groundView + 0x8CC) = 0xD2DCDC;
    *(int *)((char *)groundView + 0x8D0) = 0xE6F0F0;
}

void groundCommandNoOp(void) {
}

void placeGroundMarker(int arg)
{
    GroundMarker *e;
    unsigned char k;
    short t;
    int i;
    char *b;
    int o;

    k = MAP_VIEW->groundCommand->slot;
    e = MAP_VIEW->markers[k];
    MAP_VIEW->markerMask |= 1U << k;
    e->state = MAP_VIEW->groundCommand->opcode;
    t = arg + 0xF;
    e->left = t;
    e->life = t;
    e->iconIndex = MAP_VIEW->groundCommand->opcodeArgument;
    e->x = ((int)MAP_VIEW->groundCommand->mapX - 0x80) * 0x80;
    e->y = -MAP_VIEW->groundCommand->mapY / 10;
    e->z = ((int)MAP_VIEW->groundCommand->mapZ - 0x80) * 0x80;
    e->angles.vx = 0;
    e->angles.vy = (MAP_VIEW->groundCommand->yawDegreesOrRows * 4096) / 360;
    e->angles.vz = 0;

    for (i = 0; i < 2; i++) {
        b = ((Unk80112DC4_84 *)menuGraphics)->mapQuadBuffers[i];
        o = MAP_VIEW->groundCommand->slot * 0x28;
        *(short *)(b + o + 0xB9A) = 0x303F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xB98) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x20;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xB99) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x40;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA0) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x2F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA1) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x40;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA8) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x20;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA9) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x31;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBB0) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x2F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBB1) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x31;
    }
}

void startGroundMarkerMove(void)
{
    GroundMarker *e;
    int x, z;
    int tx, tz;
    s16 dx, dz;

    e = MAP_VIEW->markers[MAP_VIEW->groundCommand->slot];
    e->state = MAP_VIEW->groundCommand->opcode;
    e->left = MAP_VIEW->groundCommand->opcodeArgument;
    e->life = MAP_VIEW->groundCommand->opcodeArgument;
    x = MAP_VIEW->groundCommand->mapX - 0x80;
    tx = x * 128;
    z = MAP_VIEW->groundCommand->mapZ - 0x80;
    tz = z * 128;
    dx = tx - e->x;
    dz = tz - e->z;
    e->angles.vy = ratan2((s16)tx - e->x, (s16)tz - e->z);
    e->speed = SquareRoot0(dx * dx + dz * dz) / (s16)MAP_VIEW->groundCommand->opcodeArgument;
}

void appendGroundSelection(void)
{
    unsigned char *s;

    MAP_VIEW->selectionMask |= 1 << MAP_VIEW->selectionCount;
    s = MAP_VIEW->sel[MAP_VIEW->selectionCount];
    s[0] = (u8)MAP_VIEW->groundCommand->opcodeArgument;
    s[1] = MAP_VIEW->groundCommand->slot;
    MAP_VIEW->selectionCount++;
    setMenuRamp(2, 1, 0, 0x1E);
    setDrawSelectionByte(5, s[0]);
    /* Retail reads back through the preceding four-byte allocations. */
    if (MAP_VIEW->selectionCount >= 2) {
        setMenuRamp(3, 1, 0, 0x1E);
        setDrawSelectionByte(6, s[-4]);
    }
    if (MAP_VIEW->selectionCount >= 3) {
        setMenuRamp(4, 1, 0, 0x1E);
        setDrawSelectionByte(7, s[-8]);
    }
    playGameSample(0x64);
}

typedef struct {
    char pad0[0x126C];
    POLY_FT4 quad;
} MapQuadBuffer;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MapQuadBuffer, quad) == 0x126C, "map quad");
_Static_assert(__builtin_offsetof(GroundView, f84) == 0x84, "map rows");
#endif

void setGroundQuadRows(void)
{
    int i;
    MapQuadBuffer *e;

    MAP_VIEW->f8C = (s16)MAP_VIEW->groundCommand->opcodeArgument;
    MAP_VIEW->f84 = MAP_VIEW->groundCommand->yawDegreesOrRows;
    MAP_VIEW->f88 = 0;
    for (i = 0; i < 2; i++) {
        e = (MapQuadBuffer *)OVL2_GS->f38[i];
        e->quad.x0 = 0x20;
        e->quad.y0 = 0x12C;
        e->quad.x1 = 0x120;
        e->quad.y1 = 0x12C;
        e->quad.x2 = 0x20;
        e->quad.y2 = MAP_VIEW->f84 * 0x18 + 0x12C;
        e->quad.x3 = 0x120;
        e->quad.y3 = MAP_VIEW->f84 * 0x18 + 0x12C;
        e->quad.u0 = 0;
        e->quad.v0 = MAP_VIEW->f86 * 0xC;
        e->quad.u1 = 0xFF;
        e->quad.v1 = MAP_VIEW->f86 * 0xC;
        e->quad.u2 = 0;
        e->quad.v2 = MAP_VIEW->f86 * 0xC + (MAP_VIEW->f84 * 0xC - 2);
        e->quad.u3 = 0xFF;
        e->quad.v3 = MAP_VIEW->f86 * 0xC + (MAP_VIEW->f84 * 0xC - 2);
    }
}

void startMapTargetMove(void) {
    char *q;
    int s1;
    int s0;
    int t;

    MAP_VIEW->targetTicks = (s16)MAP_VIEW->groundCommand->opcodeArgument;
    q = (char *)MAP_VIEW->groundCommand;
    s1 = (((GroundCommand *)q)->mapX - 0x80) * 128 - MAP_VIEW->targetX;
    s0 = (((GroundCommand *)q)->mapZ - 0x80) * 128 - MAP_VIEW->targetZ;
    t = s1 * s1;
    MAP_VIEW->targetSpeed = SquareRoot0(t + s0 * s0) / MAP_VIEW->targetTicks;
    MAP_VIEW->targetHeading = ratan2(s1, s0);
}

void setMapTargetPosition(void)
{
    GroundView *p = (GroundView *)groundView;
    int x;

    x = p->groundCommand->mapX;
    p->targetY = 0;
    p->targetX = (x - 0x80) << 7;
    x = p->groundCommand->mapZ;
    p->targetZ = (x - 0x80) << 7;
}

void setGroundTimer(void)
{
    GroundView *p = MAP_VIEW;
    GroundCommand *t;
    int v;

    v = p->groundCommand->mapX;
    p->timer.vx = (v - 0x80) * 128;
    t = p->groundCommand;
    p->timer.vy = t->mapY;
    v = t->mapZ;
    p->timer.vz = (v - 0x80) * 128;
    p->seconds = (s16)t->opcodeArgument;
}

void stepGroundMarkerPositions(void)
{
    GroundMarker *m;
    int i;
    int dx, dz;

    for (i = 0; i < 32; i++) {
        m = MAP_VIEW->markers[i];
        if (m->state == 2 && m->left > 0) {
            dx = m->speed * rsin(m->angles.vy) / 4096;
            dz = m->speed * rcos(m->angles.vy) / 4096;
            m->x += dx;
            m->z += dz;
            m->left--;
        }
    }
}

void updateGroundMarkers(void)
{
    stepGroundMarkerPositions();
}

typedef struct {
    char pad0[0xB8C];
    POLY_FT4 marks[32];
} MarkerPackets;

#define SPAN(m) (((m)->life - (m)->left) * 128 / (m)->life)
#define NSPAN(m) (-(((m)->life - (m)->left) * 128) / (m)->life)

void drawGroundMarkers(void)
{
    SVECTOR sv[4];
    SVECTOR sxy[4];
    MATRIX local;
    MATRIX screen;
    VECTOR pos;
    long p;
    long flag;
    long otz;
    MarkerPackets *buf;
    GroundMarker *m;
    int i;

    buf = (MarkerPackets *)menuGraphics[0x10];
    for (i = 0; i < 32; i++) {
        GroundView *g = (GroundView *)groundView;

        if (!((g->markerMask >> i) & 1)) {
            continue;
        }
        m = g->markers[i];
        m->sx = -1;
        m->sy = -1;
        if (abs(m->x - g->targetX) > 0x400) {
            continue;
        }
        if (abs(m->z - g->targetZ) > 0x400) {
            continue;
        }
        if (m->state == 1 && m->left > 0) {
            sv[0].vx = NSPAN(m);
            sv[0].vy = 0;
            sv[0].vz = SPAN(m);
            sv[1].vx = SPAN(m);
            sv[1].vy = 0;
            sv[1].vz = SPAN(m);
            sv[2].vx = NSPAN(m);
            sv[2].vy = 0;
            sv[2].vz = NSPAN(m);
            sv[3].vx = SPAN(m);
            sv[3].vy = 0;
            sv[3].vz = NSPAN(m);
            m->left--;
        } else {
            sv[0].vx = -0x80;
            sv[0].vy = 0;
            sv[0].vz = 0x80;
            sv[1].vx = 0x80;
            sv[1].vy = 0;
            sv[1].vz = 0x80;
            sv[2].vx = -0x80;
            sv[2].vy = 0;
            sv[2].vz = -0x80;
            sv[3].vx = 0x80;
            sv[3].vy = 0;
            sv[3].vz = -0x80;
        }
        func_800A79A8(&m->angles, &local);
        pos.vx = m->x;
        pos.vy = m->y;
        pos.vz = m->z;
        func_800A6ED8(&local, &pos);
        gte_MulMatrix0(&MAP_VIEW->viewMatrix, &local, &screen);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        gte_ldlv0((char *)&local + 20);
        gte_rtv0tr();
        gte_stlvnl((char *)&screen + 20);
        gte_SetRotMatrix(&screen);
        gte_SetTransMatrix(&screen);
        gte_ldv3(&sv[0], &sv[1], &sv[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        gte_ldv0(&sv[3]);
        gte_rtps();
        gte_stsxy(&sxy[3]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        m->sx = (sxy[0].vx + sxy[3].vx) / 2;
        m->sy = (sxy[0].vy + sxy[3].vy) / 2;
        setXY4(&buf->marks[i], sxy[0].vx, sxy[0].vy, sxy[1].vx, sxy[1].vy, sxy[2].vx, sxy[2].vy, sxy[3].vx, sxy[3].vy);
        addPrim(menuGraphics[5], &buf->marks[i]);
    }
}

void drawGroundMarkerLayer(void) {
    drawGroundMarkers();
}

#define MAP_N (MAP_VIEW->selectionCount)
#define MAP_HIDE (MAP_VIEW->hide)
#define MAP_FRAME (*(int *)(gameDisplayState + 4))
#define MAP_P1 (MAP_N > 1 || (MAP_N == 1 && a != 1))
#define MAP_P2 (MAP_N > 2 || (MAP_N == 2 && b != 1))

void drawGroundSelectionSprites(void)
{
    Ovl2PrimSrc2 box; /* filled but never drawn in retail */
    int a, b, c;
    int ta, tb;
    SPRT *sa;
    SPRT *sb;
    DR_MODE *m;
    u_long *ot;
    GroundMarker *e;

    a = getMenuRampState(2);
    b = getMenuRampState(3);
    c = getMenuRampState(4);
    ta = getMenuRampValue(3);
    tb = getMenuRampValue(4);
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x8D4));
    m = (DR_MODE *)(groundView + (MAP_FRAME * 0x24 + 0x924));
    sb = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x96C));
    ot = OVL2_GS->activeOrderingTable + 1;
    addPrim(ot, m);
    m++;
    box.r = 0x80;
    box.g = 0x80;
    box.b = 0x80;
    box.abe = 0;
    if (MAP_P1) {
        if (b == 0 || b == 2) {
            sa->u0 = (MAP_N - 1) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 1) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            sa->y0 = 0x49;
            sb->u0 = (MAP_N - 1) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 1) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = 0x93;
            e = MAP_VIEW->markers[*MAP_VIEW->sel[MAP_N - 1]];
            box.x0 = 0x4D;
            box.y0 = 0x6D;
            box.x1 = e->sx;
            box.y1 = e->sy;
        } else {
            int dy;

            sa->u0 = (MAP_N - 2) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 2) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            dy = ta * 0x6B / 0x1E;
            sa->y0 = dy + 0x49;
            sb->u0 = (MAP_N - 2) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = GetClut(0x190, (MAP_N - 2) / 4 + 0x33);
            sb->x0 = 0x11;
            sb->y0 = dy + 0x93;
        }
    }
    sa++;
    sb++;
    if (MAP_P2) {
        if (c == 0 || c == 2) {
            sa->u0 = (MAP_N - 2) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 2) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            sa->y0 = 0xB4;
            sb->u0 = (MAP_N - 2) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 2) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = 0xFE;
        } else {
            int dy;

            sa->u0 = (MAP_N - 3) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 3) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            dy = tb * 0x137 / 0x1E;
            sa->y0 = dy + 0xB4;
            sb->u0 = (MAP_N - 3) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 3) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = dy + 0xFE;
        }
    }
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x8D4));
    if (MAP_P1 && MAP_HIDE == 0) {
        addPrim(ot, sa);
        sa++;
    }
    if (MAP_P2 && MAP_HIDE == 0)
        addPrim(ot, sa);
    if (MAP_HIDE == 0) {
        addPrim(ot, m);
        m++;
    }
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x96C));
    if (MAP_P1 && MAP_HIDE == 0) {
        addPrim(ot, sa);
        sa++;
    }
    if (MAP_P2 && MAP_HIDE == 0)
        addPrim(ot, sa);
    addPrim(ot, m);
}

extern unsigned char *groundShadeMap;

int getGroundCornerShade(int cx, int cy, short corner)
{
    short x = cx;
    short y = cy;
    short index;

    if (corner == 1)
        x = cx + 1;
    if (corner == 2)
        y = cy + 1;
    if (corner == 3) {
        x++;
        y++;
    }
    index = (x + 0x80 + (y + 0x80) * 258) / 2;
    return ((groundShadeMap[index] >> ((x & 1) << 2)) & 0xF) << 7;
}

/* A quad with its map cell, the two split fractions and per-corner shade levels. */
typedef struct {
    s16 x, y;
    s16 tu;
    s16 tv;
    s16 shade[4];
    CVECTOR col[4];
    SVECTOR pos[4];
} ShadeQuad;

/* Moves colour d towards s by t/128 per channel, keeping d's code byte. */
#define BLEND(d, s, t) \
    *(u_long *)&(d) = ((d).r + ((s).r - (d).r) * (t) / 128) | \
                      (((d).g + ((s).g - (d).g) * (t) / 128) << 8) | \
                      (((d).b + ((s).b - (d).b) * (t) / 128) << 16) | ((d).cd << 24)

/* Projects the quad's corners into the packet (the first only when the
   quad was split along u), looks up the four corner colours by shade level
   and blends them along the split edges. */
void projectAndShadeGroundQuad(ShadeQuad *q, POLY_G4 *o, short su, short sv)
{
    long p;
    long flag;
    long otz;

    if (su == -8) {
        gte_ldv0(&q->pos[0]);
        gte_rtps();
        gte_stsxy(&o->x0);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
    } else {
        gte_swc2o(&o->x0, 12, 0);
    }
    gte_ldv3(&q->pos[1], &q->pos[2], &q->pos[3]);
    gte_rtpt();
    gte_swc2o(&o->x1, 12, 0);
    gte_swc2o(&o->x2, 13, 0);
    gte_stsxy(&o->x3);
    gte_stszotz(&otz);
    *(int *)&q->col[0] = ((int *)(groundView + 0x894))[q->shade[0] / 128];
    *(int *)&q->col[1] = ((int *)(groundView + 0x894))[q->shade[1] / 128];
    *(int *)&q->col[2] = ((int *)(groundView + 0x894))[q->shade[2] / 128];
    *(int *)&q->col[3] = ((int *)(groundView + 0x894))[q->shade[3] / 128];
    if (su == -8) {
        BLEND(q->col[0], q->col[1], q->tu);
        BLEND(q->col[2], q->col[3], q->tu);
    }
    if (sv == -8) {
        BLEND(q->col[0], q->col[2], q->tv);
        BLEND(q->col[1], q->col[3], q->tv);
    }
    if (su == 8) {
        BLEND(q->col[1], q->col[0], q->tu - 0x80);
        BLEND(q->col[3], q->col[2], q->tu - 0x80);
    }
    if (sv == 8) {
        BLEND(q->col[2], q->col[0], q->tv - 0x80);
        BLEND(q->col[3], q->col[1], q->tv - 0x80);
    }
    *(u_long *)&o->r0 = *(u_long *)&q->col[0] | (o->code << 24);
    *(u_long *)&o->r1 = *(u_long *)&q->col[1];
    *(u_long *)&o->r2 = *(u_long *)&q->col[2];
    *(u_long *)&o->r3 = *(u_long *)&q->col[3];
}


/* The draw area set before the ground grid: x 84, y 0, 150 by 256. */
const short groundGridDrawArea[4] = { 0x54, 0, 0x96, 0x100 };

/* Shade level (0 to 0x780) of map cell (cx, cy): the map is 258 cells wide
   with its origin at (0x80, 0x80), one nibble per cell. */
#define SHADE(cx, cy) \
    (((groundShadeMap[((cx) + 0x80 + ((cy) + 0x80) * 258) / 2] >> (((cx) & 1) * 4)) & 0xF) << 7)
#define OT ((u_long *)menuGraphics[5])
#define TIME menuGraphics[0x14]
#define BASE (*(u16 *)(menuGraphics[0x5B] + 0x42))

/* Draws the 17 by 17 ground grid around the view point as shaded quads into
   the packet buffer and returns the next free packet. Each cell's corners
   take their height and colour from the shade map; the cells on the four
   edges are clipped to the grid's fractional position (tu, tv). After frame
   0x3C a textured panel slides in over it, with a fading tile while it
   settles. */
/* The map dispatcher passes the packet cursor and current ordering table.
   This pass reads the table through OT so it sees any change to the global. */
int *drawGroundGridAndIntro(int *prim, u_long *ot)
{
    SVECTOR pts[4];
    long otz;
    ShadeQuad *q;
    POLY_G4 *o;
    short i, j;

    SetDrawArea((DR_AREA *)prim, (RECT *)groundGridDrawArea);
    addPrim(OT + 0xFF, prim);
    prim += 3;
    VSync(1);
    if (groundView[0x9D4] != 0 || TIME >= 0x53) {
        q = (ShadeQuad *)0x1F800000;
        gte_SetRotMatrix(&MAP_VIEW->viewMatrix);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        for (i = -8; i < 9; i++) {
            q->y = i + MAP_VIEW->targetZ / 128;
            q->tv = MAP_VIEW->targetZ % 128;
            if (MAP_VIEW->targetZ < 0) {
                q->y--;
                q->tv += 0x80;
            }
            for (j = -8; j < 9; j++) {
                otz = MAP_VIEW->targetX;
                q->x = j + otz / 128;
                q->tu = otz % 128;
                if (otz < 0) {
                    q->x--;
                    q->tu += 0x80;
                }
                o = (POLY_G4 *)prim;
                prim += 9;
                if (j == -8) {
                    q->shade[0] = SHADE(q->x, q->y);
                    q->pos[0].vx = q->x * 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[0].vz = q->y * 128;
                } else {
                    *(int *)&q->pos[0].vx = *(int *)&q->pos[1].vx;
                    *(int *)&q->pos[0].vz = *(int *)&q->pos[1].vz;
                    q->shade[0] = q->shade[1];
                }
                q->shade[1] = SHADE(q->x + 1, q->y);
                q->shade[2] = SHADE(q->x, q->y + 1);
                q->shade[3] = SHADE(q->x + 1, q->y + 1);
                q->pos[1].vx = (q->x + 1) * 128;
                q->pos[1].vy = -q->shade[1];
                q->pos[1].vz = q->y * 128;
                q->pos[2].vx = q->x * 128;
                q->pos[2].vy = -q->shade[2];
                q->pos[2].vz = (q->y * 128) + 0x80;
                q->pos[3].vx = (q->x + 1) * 128;
                q->pos[3].vy = -q->shade[3];
                q->pos[3].vz = (q->y * 128) + 0x80;
                if (j == -8) {
                    q->pos[0].vx += q->tu;
                    q->pos[2].vx += q->tu;
                    q->shade[0] += (q->shade[1] - q->shade[0]) * q->tu / 128;
                    q->shade[2] += (q->shade[3] - q->shade[2]) * q->tu / 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[2].vy = -q->shade[2];
                }
                if (j == 8) {
                    q->pos[1].vx += q->tu - 0x80;
                    q->pos[3].vx += q->tu - 0x80;
                    q->shade[1] += (q->shade[1] - q->shade[0]) * (q->tu - 0x80) / 128;
                    q->shade[3] += (q->shade[3] - q->shade[2]) * (q->tu - 0x80) / 128;
                    q->pos[1].vy = -q->shade[1];
                    q->pos[3].vy = -q->shade[3];
                }
                if (i == -8) {
                    q->pos[0].vz += q->tv;
                    q->pos[1].vz += q->tv;
                    q->shade[0] += (q->shade[2] - q->shade[0]) * q->tv / 128;
                    q->shade[1] += (q->shade[3] - q->shade[1]) * q->tv / 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[1].vy = -q->shade[1];
                }
                if (i == 8) {
                    q->pos[2].vz += q->tv - 0x80;
                    q->pos[3].vz += q->tv - 0x80;
                    q->shade[2] += (q->shade[2] - q->shade[0]) * (q->tv - 0x80) / 128;
                    q->shade[3] += (q->shade[3] - q->shade[1]) * (q->tv - 0x80) / 128;
                    q->pos[2].vy = -q->shade[2];
                    q->pos[3].vy = -q->shade[3];
                }
                if (j == -8) {
                    gte_ldv0(&q->pos[0]);
                    gte_rtps();
                    gte_stsxy(&o->x0);
                } else {
                    gte_swc2o(&o->x0, 12, 0);
                }
                gte_ldv3(&q->pos[1], &q->pos[2], &q->pos[3]);
                gte_rtpt();
                *(int *)&q->col[0] = ((int *)(groundView + 0x894))[q->shade[0] / 128];
                *(int *)&q->col[1] = ((int *)(groundView + 0x894))[q->shade[1] / 128];
                *(int *)&q->col[2] = ((int *)(groundView + 0x894))[q->shade[2] / 128];
                *(int *)&q->col[3] = ((int *)(groundView + 0x894))[q->shade[3] / 128];
                gte_swc2o(&o->x1, 12, 0);
                gte_swc2o(&o->x2, 13, 0);
                gte_stsxy(&o->x3);
                gte_stszotz(&otz);
                if (j == -8) {
                    BLEND(q->col[0], q->col[1], q->tu);
                    BLEND(q->col[2], q->col[3], q->tu);
                }
                if (i == -8) {
                    BLEND(q->col[0], q->col[2], q->tv);
                    BLEND(q->col[1], q->col[3], q->tv);
                }
                if (j == 8) {
                    BLEND(q->col[1], q->col[0], q->tu - 0x80);
                    BLEND(q->col[3], q->col[2], q->tu - 0x80);
                }
                if (i == 8) {
                    BLEND(q->col[2], q->col[0], q->tv - 0x80);
                    BLEND(q->col[3], q->col[1], q->tv - 0x80);
                }
                *(u_long *)&o->r0 = *(u_long *)&q->col[0] | 0x38000000;
                *(u_long *)&o->r1 = *(u_long *)&q->col[1];
                *(u_long *)&o->r2 = *(u_long *)&q->col[2];
                *(u_long *)&o->r3 = *(u_long *)&q->col[3];
                o->tag = OT[otz >> 6] | 0x08000000;
                OT[otz >> 6] = (u_long)o << 8 >> 8;
            }
        }
    }
    if (groundView[0x9D4] == 0 && TIME >= 0x3C) {
        TILE *t;
        POLY_FT4 *f;

        if (TIME < 0x42) {
            pts[0].vx = pts[2].vx = 0x9A - (TIME - 0x3C) * 8;
            pts[1].vx = pts[3].vx = TIME * 8 - 0x146;
            pts[0].vy = pts[1].vy = BASE + 0x99;
            pts[2].vy = pts[3].vy = BASE + 0x9B;
        } else if (TIME < 0x52) {
            pts[0].vx = pts[2].vx = 0x60;
            pts[1].vx = pts[3].vx = 0xE0;
            pts[0].vy = pts[1].vy = BASE + 0x9A - (TIME - 0x42) * 8;
            pts[2].vy = pts[3].vy = (TIME - 0x42) * 8 + (BASE + 0x9A);
        } else {
            pts[0].vx = pts[2].vx = 0x60;
            pts[1].vx = pts[3].vx = 0xE0;
            pts[0].vy = pts[1].vy = BASE + 0x1A;
            pts[2].vy = pts[3].vy = BASE + 0x11A;
        }
        if (TIME == 0x3C) {
            playGameSample(100);
        }
        if (TIME == 0x52) {
            playGameSample(0x66);
        }
        if ((unsigned)(TIME - 0x52) < 0x20) {
            t = (TILE *)prim;
            prim += 4;
            setlen(t, 3);
            setcode(t, 0x62);
            t->x0 = MAP_VIEW->targetX / 256 + 0x92;
            t->y0 = 0x9A - (MAP_VIEW->targetZ / 256 + 8) * 2;
            t->w = 0x10;
            t->h = 0x20;
            t->r0 = -0x80 - (TIME - 0x52) * 2;
            t->g0 = -0x80 - (TIME - 0x52) * 2;
            t->b0 = -0x80 - (TIME - 0x52) * 2;
            addPrim(OT + 0xFF, t);
        }
        f = (POLY_FT4 *)prim;
        prim += 10;
        setPolyFT4(f);
        f->x0 = pts[0].vx;
        f->y0 = pts[0].vy;
        f->x1 = pts[1].vx;
        f->y1 = pts[1].vy;
        f->x2 = pts[2].vx;
        f->y2 = pts[2].vy;
        f->x3 = pts[3].vx;
        f->y3 = pts[3].vy;
        if (TIME < 0x52) {
            f->r0 = 0x80;
            f->g0 = 0x80;
            f->b0 = 0x80;
        } else if (TIME < 0x72) {
            f->r0 = -0x80 - (TIME - 0x52) * 4;
            f->g0 = -0x80 - (TIME - 0x52) * 4;
            f->b0 = -0x80 - (TIME - 0x52) * 4;
        } else {
            f->r0 = 0;
            f->g0 = 0;
            f->b0 = 0;
        }
        f->tpage = 0x25;
        f->clut = 0x5714;
        f->u1 = 0x7F;
        f->v2 = 0x7F;
        f->u3 = 0x7F;
        f->v3 = 0x7F;
        f->u0 = 0;
        f->v0 = 0;
        f->v1 = 0;
        f->u2 = 0;
        addPrim(OT + 0xFF, f);
    }
    return prim;
}

#undef SHADE
#undef OT
#undef TIME
#undef BASE
#undef BLEND

/* The timer uses the text helpers and passes the packet cursor through. */
int *drawGroundTimer(int *prim, u_long *ot)
{
    int sp20;
    int sp1C;
    int sp18;
    short sp10[2];

    if (MAP_VIEW->seconds >= 0) {
        gte_SetRotMatrix(&MAP_VIEW->viewMatrix);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        gte_ldv0(&MAP_VIEW->timer);
        gte_rtps();
        gte_stsxy(sp10);
        gte_stdp(&sp18);
        gte_stflg(&sp1C);
        gte_stszotz(&sp20);
        setOverlayTextPosition(sp10[0] - 10, sp10[1]);
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText("%2d:%2d", MAP_VIEW->seconds / 60, MAP_VIEW->seconds % 60);
    }
    return prim;
}

int stepMapTarget(void)
{
    int dx, dz;

    if (MAP_VIEW->targetTicks <= 0)
        return 0;
    dx = MAP_VIEW->targetSpeed * rsin(MAP_VIEW->targetHeading) / 4096;
    dz = MAP_VIEW->targetSpeed * rcos(MAP_VIEW->targetHeading) / 4096;
    MAP_VIEW->targetX += dx;
    MAP_VIEW->targetZ += dz;
    MAP_VIEW->targetTicks--;
    return 1;
}

void groundCommandNoOp8(void) {
}

void stepGroundViewFrame(void)
{
    while (MAP_VIEW->groundCommand->frame == menuGraphics[0x14]) {
        groundCommandSteps.dispatch[MAP_VIEW->groundCommand->opcode](MAP_VIEW->groundCommand->frame);
        MAP_VIEW->groundCommand++;
    }
    stepMapTarget();
    updateGroundMarkers();
    menuGraphics[0x14]++;
}

void allocateGroundMarkers(void)
{
    int i;
    GroundMarker *m;

    for (i = 0; i < 32; i++) {
        m = (GroundMarker *)allocResidentBytes(sizeof(*m));
        MAP_VIEW->markers[i] = m;
        m->left = 0;
        m->life = 0;
        m->state = -1;
        m->sx = -1;
        m->sy = -1;
    }
}

void allocateMapSelectionSlots(void)
{
    int i;

    MAP_VIEW->selectionMask = 0;
    for (i = 0; i < 8; i++) {
        u8 *v = (u8 *)allocResidentBytes(4);
        MAP_VIEW->sel[i] = v;
    }
}

void rewindMapArena(void)
{
    setResidentArenaCursor((int)groundView);
}

void beginMapIntro(void)
{
    char *p;
    int i;

    p = groundView;
    p[0x9D5] = 1;
    menuGraphics[0x14] = 0;
    setMenuRamp(1, 1, 0, 0x78);
    for (i = 2; i < 5; i++) {
        setDrawSelectionByte(i, 0);
    }
}

void stepMapIntro(void)
{
    int t;

    updateGroundViewCamera();
    t = menuGraphics[0x14];
    if (t < 0x28) {
        groundView[0x9D9] = 1;
    } else if (t < 0x10E) {
        groundView[0x9D9] = 2;
    } else {
        groundView[0x9D9] = 0;
    }
    t = menuGraphics[0x14];
    if (t >= 0x1E) {
        if (t < 0x23) {
            groundView[0x9D8] = 1;
        } else if (t < 0x2D) {
            groundView[0x9D8] = 2;
        } else if (t < 0x32) {
            groundView[0x9D8] = 3;
        } else if (t < 0x37) {
            groundView[0x9D8] = 4;
        } else {
            groundView[0x9D8] = 0;
        }
    } else {
        groundView[0x9D8] = 0;
    }
    setDrawSelectionByte(1, groundView[0x9D8]);
    if (menuGraphics[0x14] >= 0x79) {
        groundView[0x9D4]++;
        groundView[0x9D5] = 0;
    }
    if (menuGraphics[0x14] < 0x79) {
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)
#ifdef REGION_JPN
            && OVL2_GS->mapInput != 2
#endif
        ) {
#ifdef REGION_JPN
            OVL2_GS->mapInput = 1;
#endif
            groundView[0x9D4]++;
            groundView[0x9D5] = 0;
            resetDrawSlotOffset(0, 5);
            resetDrawSlotOffset(0, 7);
            setMenuRamp(1, 2, 0x78, 0x78);
            setDrawSelectionByte(1, 0);
            setDrawSelectionByte(2, 0);
            menuGraphics[0x69] = 0x190;
        }
    }
    menuGraphics[0x14]++;
}

/* Initialize both map buffers before the first update. */
void initMapDrawBuffers(void)
{
    short i, j;
    int k, y;
    char *b;
    DR_MODE *p;
    SPRT *q, *small;
    Ovl2QuadTail *u;
    Ovl2PrimHead *w;

    D_80112E2E = 0;
    D_80112E2C = 0;
#ifdef REGION_JPN
    OVL2_GS->mapInput = 0;
#endif
    ((GroundView *)groundView)->markerMask = 0;
    ((Unk80112DC4_84 *)menuGraphics)->mapFrame = 0;
    ((GroundView *)groundView)->phaseStep += 1;
    ((GroundView *)groundView)->introDrawSelection = 0;
    updateMenuStream(1, OVL2_CX->missionSlot);
    j = 0;
    do {
        i = 0;
        b = ((Unk80112DC4_84 *)menuGraphics)->mapQuadBuffers[j];
        do {
            u = (Ovl2QuadTail *)(i * 0x28 + (unsigned long)b);
            i++;
            w = (Ovl2PrimHead *)((char *)u + 0xB8C);
            w->len = 9;
            w->code = 0x2C;
            u->tpage = 0xF;
            w->r = 0x80;
            w->g = 0x80;
            w->b = 0x80;
        } while (i < 0x20);
        j++;
    } while (j < 2);
    for (k = 0; k < 2; k++) {
        q = (SPRT *)(groundView + (k * 0x28 + 0x8D4));
        p = (DR_MODE *)(groundView + (k * 0x24 + 0x924));
        SetDrawMode(p, 0, 0, 0, 0);
        p++;
        SetDrawMode(p, 0, 0, 0x4C, 0);
        p++;
        SetDrawMode(p, 0, 0, 0xB, 0);
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
        q++;
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
    }
    for (y = 0; y < 2; y++) {
        small = (SPRT *)(groundView + (y * 0x28 + 0x96C));
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
        small++;
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
    }
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

void startMapPlaybackCountdown(void) {
    updateMenuStream(1, OVL2_CX->missionSlot);
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
    menuGraphics[0x53] = MENU_STREAM_COUNTDOWN;
    MAP_VIEW->phaseStep += 1;
}

int stepMapPlayback(void)
{
    int v;

    updateGroundViewCamera();
    stepGroundViewFrame();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
    if (getCdStreamTicks() == 0) {
        v = *(int *)((char *)menuGraphics + 0x14C);
        if (v >= 0) {
            *(int *)((char *)menuGraphics + 0x14C) = v - 1;
            return 0;
        }
    }
    OVL2_GS->packetCursor = (int)updateAndDrawInputSprites(OVL2_GS->activeOrderingTable, (u_long *)OVL2_GS->packetCursor);
    if ((getStreamPlaybackTicks(getQueuedMenuTrackId()) == -1
         || ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0))
#ifdef REGION_JPN
        && OVL2_GS->mapInput != 2
#endif
    ) {
#ifdef REGION_JPN
        OVL2_GS->mapInput = 1;
#endif
        MAP_VIEW->phase = MAP_VIEW->phase + 1;
        MAP_VIEW->phaseStep = 0;
        MAP_VIEW->hide = 1;
        reverseDrawSlotMotion(0, 5);
        reverseDrawSlotMotion(0, 7);
        setMenuRamp(1, 3, -1, -1);
        playGameSample(0x5B);
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0)
            playGameSample(0x3C);
    }
}

void beginMapExit(void)
{
    unsigned char *p;

    p = groundView;
    p[0x9D5] = p[0x9D5] + 1;
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

void stepMapExit(void)
{
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

/* PROTO: early zero, final void call has no result. */
int initMapScreen(void)
{
    short t;
#ifdef REGION_JPN
    /* FAKE(asm): the first release carries the track table in s0 across setup. */
    register Track *tracks __asm__("$16");
#else
    Track *tracks;
#endif

#ifdef REGION_JPN
    OVL2_GS->mapInput = 0;
#endif
    t = OVL2_CX->missionSlot;
    if (mapTracks[t].id == -1) {
        ((Unk80112DC4_84 *)menuGraphics)->viewerBank += 1;
        return 0;
    }
    tracks = mapTracks;
    allocateGroundView(t);
    allocateGroundMarkers();
    allocateMapSelectionSlots();
    resetGroundViewMotion();
    setMenuStreamRequestTable(tracks);
    if (mapStageAudio[OVL2_CX->missionSlot].passBundle6 == 1) {
        setInputSpriteLayout(2, 0, 0);
        ignoreMenuBundleEntry(OVL2_GS->groundBundle[6]);
    }
    if (mapStageAudio[OVL2_CX->missionSlot].passBundle6 == 0) {
        setInputSpriteLayout(2, 0, 0);
    }
    uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[3]);
    MAP_VIEW->groundCommand = OVL2_GS->viewCommands;
    while (MAP_VIEW->groundCommand->frame == -1) {
        groundCommandSteps.dispatch[MAP_VIEW->groundCommand->opcode](MAP_VIEW->groundCommand->frame);
        MAP_VIEW->groundCommand++;
    }
    MAP_VIEW->selectionCount = 0;
    initGroundShadeColors();
    ((Unk80112DC4_84 *)menuGraphics)->menuStep += 1;
    groundView[0x9D4] = 0;
    groundView[0x9D5] = 0;
    MAP_VIEW->hide = 0;
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    selectOverlayFont(7);
    setOverlayTextBlend(-1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    restartMenuVoicesWithNoteOffset(0x100);
}

#define MAP_CONTEXT ((Ovl2Ctx *)gameDisplayState)

void updateMapScreen(void)
{
    TILE *q;
    TILE *t;
    POLY_FT4 *g;
    GroundMarker *e;
    short cx, cz;
    int i;

    /* PROTO: The dispatcher ignores the integer result of stepMapPlayback in the middle phase. */
    MapStep **steps = (MapStep **)&mapPhaseSteps;

    steps[MAP_VIEW->phase][MAP_VIEW->phaseStep]();
    if (MAP_VIEW->hide == 0)
        OVL2_GS->packetCursor = (int)drawGroundGridAndIntro((int *)OVL2_GS->packetCursor, (u_long *)OVL2_GS->cur_sub);
    OVL2_GS->packetCursor = (int)drawGroundTimer((int *)OVL2_GS->packetCursor, (u_long *)OVL2_GS->cur_sub);
    {
        RECT full = { 0, 0, 0x140, 0x1E0 };
        int *d;
        u_long *ot;

        d = (int *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        OVL2_GS->packetCursor = (int)(d + 3);
        SetDrawArea((DR_AREA *)d, (RECT *)&full);
        addPrim(ot, d);
    }
    if (MAP_VIEW->phase != 0 && MAP_VIEW->phaseStep != 0) {
        u_long *ot;
        int x0, x1;

        q = (TILE *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        cx = MAP_VIEW->targetX / 128 + 0x80;
        cz = -MAP_VIEW->targetZ / 128 + 0x80;
        q++; /* The marker list starts one tile past the current cursor. */
        for (i = 0; i < 0x20; i++) {
            int visible = (MAP_VIEW->markerMask >> i) & 1;
            int ox = cx - 0x80;
            u8 green = 0x60; /* FAKE(var): Keep the marker green separate from the tile command. */

            if (visible) {
                e = MAP_VIEW->markers[i];
                if ((short)e->iconIndex != 9 && (short)e->iconIndex < 0xB) {
                    int dx = (e->x / 128 - ox) / 2;
                    int dy = -e->z / 128;
                    int code; /* FAKE(var): Load the tile command after the length byte. */

                    t = q++;
                    setlen(t, 3);
                    code = 0x60;
                    setcode(t, code);
                    t->x0 = dx + 0x113;
                    t->y0 = dy - cz + 0x124;
                    t->w = 3;
                    t->h = 6;
                    switch ((short)e->iconIndex) {
                    case 0:
                    case 1:
                    case 10:
                        t->r0 = 0x38;
                        t->g0 = green;
                        t->b0 = 0xC8;
                        break;
                    case 2:
                    case 3:
                        t->r0 = 0xFF;
                        t->g0 = 0xFF;
                        t->b0 = 0xFF;
                        break;
                    case 4:
                    case 5:
                        t->r0 = 0xE8;
                        t->g0 = 0xD0;
                        t->b0 = 0x68;
                        break;
                    case 6:
                    case 7:
                        t->r0 = 0xF0;
                        t->g0 = 0x50;
                        t->b0 = 0x68;
                        break;
                    case 8:
                        t->r0 = 0x90;
                        t->g0 = 0xD0;
                        t->b0 = 0xD0;
                        break;
                    }
                    if (MAP_VIEW->hide == 0)
                        addPrim(ot, t);
                }
            }
        }
        OVL2_GS->packetCursor = (int)q;
        g = (POLY_FT4 *)q;
        q = (TILE *)(g + 1);
        setPolyFT4(g);
        x0 = 0x113 - cx / 2;
        x1 = 0x193 - cx / 2;
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        setXY4(g, x0, 0xA4 - cz, x1, 0xA4 - cz, x0, 0x1A4 - cz, x1, 0x1A4 - cz);
        g->tpage = 5;
        setUV4(g, 0, 0, 0x80, 0, 0, 0x80, 0x80, 0x80);
        g->clut = 0x5714;
        if (MAP_VIEW->hide == 0)
            addPrim(ot, g);
        OVL2_GS->packetCursor = (int)q;
    }
    {
        RECT view = { 0xF3, 0x64, 0x40, 0x80 };
        int *d;
        u_long *ot;

        d = (int *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        OVL2_GS->packetCursor = (int)(d + 3);
        SetDrawArea((DR_AREA *)d, (RECT *)&view);
        addPrim(ot, d);
    }
    if ((MAP_CONTEXT->pressed & 0x20) && !(MAP_CONTEXT->held & 0x5F)
#ifdef REGION_JPN
        && OVL2_GS->mapInput != 1
#endif
    ) {
#ifdef REGION_JPN
        OVL2_GS->mapInput = 2;
#endif
        setInputSpriteLayout(0xFF, 0, 0);
        if (OVL2_GS->records[0][5].phase != 2) {
            startMenuPathSprites();
            setMenuRamp(1, 3, -1, -1);
            if (MAP_VIEW->phase == 0) {
                if (OVL2_GS->records[0][5].phase == 0) {
                    OVL2_GS->f1A4 = 0;
                } else if (OVL2_GS->records[0][5].phase == 1) {
                    OVL2_GS->f1A4 = (OVL2_GS->f1A4 - 0x102) * 0x1D / 64;
                    if (OVL2_GS->f1A4 < 0)
                        OVL2_GS->f1A4 = 0;
                    if (OVL2_GS->f1A4 > 0x1D)
                        OVL2_GS->f1A4 = 0x1D;
                } else {
                    OVL2_GS->f1A4 = 0x1D;
                }
            } else {
                OVL2_GS->f1A4 = 0x1D;
            }
            reverseDrawSlotMotion(0, 5);
            reverseDrawSlotMotion(0, 7);
            playGameSample(0x5B);
            playGameSample(0x3B);
        } else {
            OVL2_GS->records[0][5].phase = 3;
            setMenuRamp(1, 0, 0, 0);
        }
        MAP_VIEW->hide = 2;
    }
    if (OVL2_GS->records[0][5].phase == 3) {
        if (MAP_VIEW->hide == 1) {
            updateMenuStream(3, MAP_CONTEXT->missionSlot);
            OVL2_GS->viewerBank = 2;
            OVL2_GS->menuStep = 0;
        }
        if (MAP_VIEW->hide == 2) {
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->menuChoice = 0;
            initDrawSlotMotion(0, 1);
            updateMenuStream(3, MAP_CONTEXT->missionSlot);
        }
        rewindMapArena();
    }
}

#undef MAP_CONTEXT

void beginMenuFadeOut(void) {
    unsigned char *p = (unsigned char *)panelMenuState;

    p[1] = p[1] + 1;
    setMenuRamp(0xF, 1, 0, 0x14);
    setMenuTrailState(3);
}

void waitForMenuEffectFade(void)
{
    if (((MenuEffectState *)menuEffects)->ringState == 0)
    {
        panelMenuState[1] = panelMenuState[1] + 1;

        if (displayControl->clearR >= 0x8F)
            menuFadeFrames = 0x20;
        else
            menuFadeFrames = 1;
    }
}

void stepMenuColorFade(void)
{
    menuFadeFrames = menuFadeFrames - 1;
    if (menuFadeFrames == 0) {
        panelMenuState[1] = panelMenuState[1] + 1;
    }
    displayControl->clearR = (menuFadeFrames * 143) / 32;
    displayControl->clearG = (menuFadeFrames * 135) / 32;
    displayControl->clearB = (menuFadeFrames * 83) / 32;
    displayControl->requestFlags |= 8;
}

void finishMenuFadeOut(void) {
    int *p;

    p = menuGraphics;
    *((char *)p + 0x7F) = 1;
    setMenuRamp(2, 0, 0, 0);
    OVL2_CX->menuModeFlags |= 2;
}

#define PREVIEW_CAM ((Ovl2Cam *)stageScene)

void *collectPreviewObjects(void *arg)
{
    Unk801073B0_R *r = arg;
    int i;
    Ovl2Obj *e;
    Unk800BCE54_28 *c;
    int cur, sel;

    c = PREVIEW_CAM->activeCamera;
    cur = c->fC4;
    sel = c->fC8;
    for (i = 0; i < 0x20; i++) {
        e = sceneObjectSlots[i];
        if ((e->flags & 0x14000) != 0x14000 || cur == i)
            continue;
        if (e->modelFlags & 1) {
            if (sel == i) {
                if (PREVIEW_CAM->activeCamera->mode & 6) {
                    r->drawFlags = 2;
                } else {
                    goto four; /* FAKE(goto): shares the single r->f4 = 4 store of both paths */
                }
            } else {
four:
                r->drawFlags = 4;
            }
        } else {
            r->drawFlags = 1;
        }
        r->modelIndex = e->modelIndex;
        r->modelFlags = e->modelFlags;
        r->modelFrameQ12 = e->modelFrameQ12;
        r->position = &e->position;
        r->markId = e->flags;
        if (e->drawListSelector == 0x2B)
            r->f6 = 3;
        else if (e->drawListSelector == 0x23)
            r->f6 = 4;
        else if (e->drawListSelector == 0x24)
            r->f6 = 5;
        else
            r->f6 = 0;
        if (sel == i)
            r->isSelected = 1;
        else
            r->isSelected = 0;
        r++;
    }
    r->modelIndex = 0xFF;
    return r;
}

extern void buildTransposedYxzRotationQ12(SVECTOR *, MATRIX *);

/* The overlay's copy of ace3's buildSceneDrawLists without the far objects: sorts
   the object list (16-byte entries ended by a 0xFF model) into the plain
   list (flags 9), the list with animated parts (flag 2) and the list of
   parts without animation, and adds screen marks. An entry further than
   0x2C000 taxicab units (in 1/1024ths) from the eye, or with no flag in 0xF,
   is dropped. Each is culled against the view by its radius projected at its
   depth. Every list ends with a marker. The flag 2 path clears the filter of
   the other list's entry, as retail does. */
typedef struct { u8 modelIndex; u8 modelFlags; u16 modelFrameQ12; u8 drawFlags; u8 isSelected; u8 f6; u8 f7; VECTOR *position; s32 markId; } DrawEntry;
typedef struct {
    char pad0[4];
    VECTOR eye;
    char pad14[0xC];
    u16 screenWidth, screenHeight;
    s16 projectionScale;
    char pad26[6];
    s16 cameraOffsetX, cameraOffsetY, cameraOffsetZ;
    char pad32[0xB4 - 0x32];
    s16 viewAngleX, viewAngleY, viewAngleZ;
} DrawCam;
extern AxisFilter *flightAxisFilter;

#define EN ((DrawEntry *)arg1)
#define TB ((DrawTables *)arg0)
#define O1 ((DrawPlain *)arg2)
#define O2 ((DrawParts *)arg3)
#define O3 ((DrawParts *)arg4)
#define O4 ((DrawFar *)arg5)
#define MK ((DrawMarks *)arg6)

void buildPreviewDrawLists(int arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, int *arg6)
{
    MATRIX m;
    SVECTOR ang;
    DrawCam *cam;
    VECTOR *eye;
    MATRIX *rot;
    MATRIX *rot2;
    int lim;
    int h;
    int halfw;
    int halfh;
    AxisFilter *filter;
    int lod;
    int x, y, z;
    int idx;

    cam = (DrawCam *)PREVIEW_CAM->activeCamera;
    h = cam->projectionScale;
    lim = h << 2;
    lim += h << 3;
    eye = &cam->eye;
    rot = (MATRIX *)(stageScene + 0x4C);
    rot2 = (MATRIX *)(stageScene + 0x6C);
    halfw = (s16)cam->screenWidth >> 1;
    halfh = (s16)cam->screenHeight >> 1;
    for (; EN->modelIndex != 0xFF; arg1 = EN + 1) {
        VECTOR *pos = EN->position;
        int dx = pos->vx - eye->vx;
        int dy = pos->vy - eye->vy;
        int dz = pos->vz - eye->vz;
        int dist;

        x = dx >> 10;
        y = dy >> 10;
        z = dz >> 10;
        dist = abs(x) + abs(y) + abs(z);
        if (dist > 0x2C000) {
            continue;
        }
        if (EN->drawFlags & 0xF) {
            DrawModel *model;
            void *mesh;

            idx = EN->modelIndex;
            idx *= 4;
            filter = flightAxisFilter;
            if (lim * 4 < dist) {
                idx += 2;
            } else if (lim * 2 < dist) {
                idx += 1;
            }
            model = TB->near[idx];
            if (lim < dist) {
                lod = 0;
                mesh = model->mesh[0];
            } else if ((lim >> 1) < dist) {
                lod = 1;
                mesh = model->mesh[1];
            } else {
                lod = 2;
                mesh = model->mesh[2];
            }
            x >>= 2 - lod;
            y >>= 2 - lod;
            z >>= 2 - lod;
            gte_SetRotMatrix(rot);
            gte_mtc2_2((x & 0xFFFF) | (y << 16), z, 0, 1);
            gte_rtps();
            if (EN->drawFlags & 9) {
                O1->modelFlags = EN->modelFlags;
                O1->modelFrameQ12 = EN->modelFrameQ12;
                O1->slot = &TB->near[idx];
                O1->lod = lod;
                O1->model = model;
                O1->mesh = mesh;
                O1->setup = 0;
                gte_stlvnl(O1->m.t);
            } else if (EN->drawFlags & 2) {
                DrawModel **parts;
                int k;

                O3->filter = 0;
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->vertices[k] = v;
                    O2->models[k] = p;
                }
                O2->models[2] = parts[2];
                O2->models[3] = parts[7];
                O2->models[4] = parts[9];
                for (k = 0; k < 10; k++) {
                    DrawModel *p = parts[k + 2];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->blendSources[k] = v;
                    if (k == 0) {
                        O2->vertices[2] = v;
                    }
                    if (k == 5) {
                        O2->vertices[3] = v;
                    }
                    if (k == 7) {
                        O2->vertices[4] = v;
                    }
                }
                O2->lod = lod;
                gte_stlvnl(O2->m.t);
            } else {
                DrawModel **parts;
                DrawModel *a, *b, *c;
                void *va, *vb, *vc;
                int k;

                O3->filter = 0;
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O3->vertices[k] = v;
                    O3->models[k] = p;
                }
                O3->models[2] = parts[2];
                O3->models[3] = parts[7];
                O3->models[4] = parts[9];
                a = parts[2];
                b = parts[7];
                c = parts[9];
                if (lod == 0) {
                    va = a->mesh[0];
                    vb = b->mesh[0];
                    vc = c->mesh[0];
                } else if (lod == 1) {
                    va = a->mesh[1];
                    vb = b->mesh[1];
                    vc = c->mesh[1];
                } else {
                    va = a->mesh[2];
                    vb = b->mesh[2];
                    vc = c->mesh[2];
                }
                O3->vertices[4] = vc;
                O3->vertices[2] = va;
                O3->vertices[3] = vb;
                O3->lod = lod;
                gte_stlvnl(O3->m.t);
            }
            gte_mfc2_n(z, 27);
            z >>= lod;
            dist = model->radius >> (2 - lod);
            if (z < -dist) {
                continue;
            }
            gte_mfc2(y, 14);
            if (EN->drawFlags & 2) {
                O2->depth = z;
            } else if (EN->drawFlags & 4) {
                O3->depth = z;
            }
            if (z <= 0) {
                z = 1;
            }
            z = dist * h / z;
            x = (y << 16) >> 16;
            y >>= 16;
            if (dist * 16 < z) {
                z = dist * 4;
            }
            if (abs(x) > halfw + z) {
                continue;
            }
            if (abs(y) > halfh + z) {
                continue;
            }
            buildYxzRotationQ12((SVECTOR *)((char *)EN->position + 0x10), &m);
            if (EN->markId != 0) {
                int n = MK->count;

                MK->marks[n].id = EN->markId;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
            if (EN->drawFlags & 9) {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O1->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 4);
                arg2 = O1 + 1;
            } else if (EN->drawFlags & 2) {
                if (EN->isSelected != 0) {
                    int ax = cam->viewAngleX;
                    int ay = cam->viewAngleY;
                    u16 bx = cam->viewAngleX;
                    int sway = (abs(ax) + abs(ay)) * 4;
                    int az;

                    if (sway > 0x1000) {
                        sway = 0x1000;
                    }
                    sway = 0x1000 - sway;
                    ax = ((s16)*(u16 *)&filter->x >> 4) * sway / 4096;
                    ay = ((s16)*(u16 *)&filter->y >> 5) * sway / 4096;
                    az = ((s16)*(u16 *)&filter->z >> 3) * sway / 4096;
                    ang.vx = bx - ax;
                    ang.vy = cam->viewAngleY - ay;
                    ang.vz = cam->viewAngleZ - az;
                    buildTransposedYxzRotationQ12(&ang, &O2->m);
                    O2->m.t[0] = -cam->cameraOffsetX >> (-lod + 6);
                    O2->m.t[1] = -cam->cameraOffsetY >> (-lod + 6);
                    O2->m.t[2] = -cam->cameraOffsetZ >> (-lod + 6);
                } else {
                    gte_ldclmv(&m);
                    gte_rtir();
                    gte_stclmv(&O2->m);
                    gte_ldclmv((char *)&m + 2);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 2);
                    gte_ldclmv((char *)&m + 4);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 4);
                }
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O2->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 4);
                arg3 = O2 + 1;
            } else {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 4);
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 4);
                arg4 = O3 + 1;
            }
        }
    }
    O1->lod = -1;
    O2->lod = -1;
    O3->lod = -1;
    O4->model = 0;
}
#undef EN
#undef TB
#undef O1
#undef O2
#undef O3
#undef O4
#undef MK

int drawPreviewObjects(int a0, int a1, int a2, int *a3)
{
    char b20[0x400];
    DrawPlain b420[64];
    DrawParts b1220[2];
    DrawParts b1360[2];
    DrawFar b14A0[32];

    SceneDrawScratch *s = (SceneDrawScratch *)0x1F800000;
    char *q;

    *a3 = 0;
    q = b20;
    collectPreviewObjects(q);
    buildPreviewDrawLists(a0, q, b420, b1220, b1360, b14A0, a3);
    s->orderingTable = (u_long *)a1;
    s->outputCursor = (u_long *)a2;
    resolveFarModelFrames(b14A0, s);
    resolvePlainModelFrames(b420, s);
    blendFilteredPartVertices(b1220, s);
    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    drawFarModels(b14A0, s);
    drawPlainModels(b420, s);
    s->sceneTicksLow = *(unsigned short *)(stageScene + 0xC);
    drawModelParts(b1220, s);
    drawModelParts(b1360, s);
    return (int)s->outputCursor;
}


void queuePreviewFileRead(void)
{
    int buffer;

    displayScene->streamReadSlot = previewEntries[(u8)previewWorkBuffer[0x4000]].previewFile;
    buffer = streamReadListSize(&displayScene->streamReadSlot, 1);
    buffer = (int)allocResidentBytes(buffer);
    /* FAKE(expr): setting the pending flag in the argument shares the constant with the loader. */
    enqueueStreamReadList(&displayScene->streamReadSlot, OVL2_CX->assetReadPending = 1, buffer, clearAssetReadPending);
    previewWorkBuffer[0x4001] = 1;
}

extern void uploadMenuTimsAndPreparePaletteFade(int arg);

int tryInstallPreviewModel(void)
{
    int s1;
    int *t;
    char *p, *q, *r;

    if (*(unsigned char *)(previewWorkBuffer + 0x4001) != 0) {
        if (OVL2_CX->assetReadPending == 1)
            return 0;
        if (getMenuRampState(2) == 0) {
            s1 = displayScene->streamReadSlot;
            t = (int *)relocateOffsetList(*relocateOffsetList((void *)s1));
            uploadMenuTimsAndPreparePaletteFade(t[0]);
            func_800AFD08(t[1], (int)previewWorkBuffer);
            *(char **)(*(char **)(stageScene + 0x250) + 0x20) = previewWorkBuffer;
            p = *(char **)(*(char **)(stageScene + 0x250) + 0x20);
            relocateOffsets((int)p, (int *)(p + 4), 6);
            r = (char *)menuGraphics;
            q = previewWorkBuffer;
            ((Ovl2Gs *)r)->fFC = -0x100000;
            ((Ovl2Gs *)r)->f100.vx = 0xC00;
            ((Ovl2Gs *)r)->f100.vy = 0x2800;
            ((Ovl2Gs *)r)->f100.vz = 0;
            *(unsigned char *)(q + 0x4001) = 0;
            setMenuRamp(2, 1, 0, 0x19);
            setMenuRamp(8, 1, 0, 0x19);
            setResidentArenaCursor(s1);
            return 1;
        }
    }
    return -1;
}

int uploadScenePalette(int index)
{
    Ovl2Gs *p;
    if (index == 0) {
        p = (Ovl2Gs *)menuGraphics;
        return LoadImage(&p->paletteRect, (u_long *)p->paletteTo);
    } else if (index == 1) {
        p = (Ovl2Gs *)menuGraphics;
        return LoadImage(&p->paletteRect, (u_long *)p->paletteFrom);
    }
    return 1;
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Gs, fFC) == 0xFC, "view depth");
_Static_assert(__builtin_offsetof(Ovl2Gs, f100) == 0x100, "view angles");
_Static_assert(__builtin_offsetof(GameDisplayState, input.held) == 0x128, "held buttons");
#endif

void updatePreviewZoomAndRotation(short a0, int a1)
{
    SVECTOR v;
    int t;

    memset(&v, 0, sizeof(v));
    if (((GameDisplayState *)gameDisplayState)->input.held & 0x200) {
        t = OVL2_GS->fFC;
        if (t > -0x200000)
            OVL2_GS->fFC = t - 0x1000;
    }
    if (((GameDisplayState *)gameDisplayState)->input.held & 0x100) {
        t = OVL2_GS->fFC;
        if (t < -0x80000)
            OVL2_GS->fFC = t + 0x1000;
    }
    if (((GameDisplayState *)gameDisplayState)->input.held & 8)
        v.vy = 0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 4)
        v.vy = -0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 1)
        v.vx = -0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 2)
        v.vx = 0x80;
    applyOrientationDelta(&OVL2_GS->f100, &v);
}

void setPreviewPoseAndProjectionOffset(int mode)
{
    PreviewEntry *e;
    int a, s, r;

    a = getMenuRampValue(2);
    e = &previewEntries[(unsigned char)previewWorkBuffer[0x4000]];
    s = (e->selectionFile == 0) * 2;
    if (mode == 0) {
        { int t = 0x19 - a; t = t * -(t * 0x145); r = t / 625; SetGeomOffset(r + 0x50, 0x84); }
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vx = 0;
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vy = 0x1000;
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vz = 0;
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = 0xFFF00000;
        PREVIEW_CAM->activeCamera->positionZ = 0;
    } else if (mode == 1) {
        updatePreviewZoomAndRotation(e->objectIndex, a);
        SetGeomOffset(0xA0, 0xF0);
        sceneObjectSlots[s]->rotation.vx = ((unsigned short *)menuGraphics)[0x80];
        sceneObjectSlots[s]->rotation.vy = ((unsigned short *)menuGraphics)[0x81];
        sceneObjectSlots[s]->rotation.vz = ((unsigned short *)menuGraphics)[0x82];
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = menuGraphics[0x3F];
        PREVIEW_CAM->activeCamera->positionZ = 0;
    } else if (mode == 2) {
        { int t = 0x19 - a; t = t * -(t * 0x145); r = t / 625; SetGeomOffset(r + 0x50, 0x84); }
        sceneObjectSlots[2]->rotation.vx = 0;
        sceneObjectSlots[2]->rotation.vy = 0x1000;
        sceneObjectSlots[2]->rotation.vz = 0;
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = 0xFFF00000;
        PREVIEW_CAM->activeCamera->positionZ = 0;
    }
}


/* Mode 1 brackets the preview with clipping and full-screen draw areas. */
void drawPreviewScene(int mode)
{
    typedef struct { unsigned tag; } PreviewOTEntry;
    int buf[0x82];
    RECT clip;
    RECT full;
    DR_AREA *area;
    PreviewOTEntry *entry;
    int *firstMode;
    int *secondMode;
    int offset;

    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    SetTransMatrix((MATRIX *)(stageScene + 0x4C));
    SetBackColor(*(int *)(stageScene + 0xAC), *(int *)(stageScene + 0xB0), *(int *)(stageScene + 0xB4));
    SetColorMatrix((MATRIX *)(stageScene + 0x8C));
    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    SetTransMatrix((MATRIX *)(stageScene + 0x4C));
    PREVIEW_CAM->activeCamera->screenWidth = 0x140;
    PREVIEW_CAM->activeCamera->screenHeight = 0x1E0;
    PREVIEW_CAM->activeCamera->projectionScale = 0xFA;

    if (mode == 1) {
        offset = 0x19 - getMenuRampValue(1);
        offset = offset * -(offset * 0x145);
        area = (DR_AREA *)PREVIEW_CAM->packetCursor;
        PREVIEW_CAM->packetCursor = (int)(area + 1);
        clip.y = 0x3A;
        clip.w = 0x9B;
        clip.h = 0x93;
        clip.x = offset / 625 + 0x17;
        SetDrawArea(area, &clip);
        setaddr(area, getaddr((unsigned *)PREVIEW_CAM->activeOrderingTable + 0x3F));
        entry = (PreviewOTEntry *)((unsigned *)PREVIEW_CAM->activeOrderingTable + 0x3F);
        area = (DR_AREA *)((unsigned)area & 0xFFFFFF);
        entry->tag = (entry->tag & 0xFF000000) | (unsigned)area;
    }

    firstMode = (int *)PREVIEW_CAM->packetCursor;
    PREVIEW_CAM->packetCursor = (int)firstMode + 0xC;
    SetDrawMode((DR_MODE *)firstMode, 0, 0, 0, 0);
    addPrim((int *)PREVIEW_CAM->activeOrderingTable + 1, firstMode);

    secondMode = (int *)drawPreviewObjects((int)(stageScene + 0x244),
                                       (int)((int *)PREVIEW_CAM->activeOrderingTable + 1), PREVIEW_CAM->packetCursor, buf);
    PREVIEW_CAM->packetCursor = (int)secondMode + 0xC;
    SetDrawMode((DR_MODE *)secondMode, 0, 1, 0, 0);
    addPrim((int *)PREVIEW_CAM->activeOrderingTable, secondMode);

    if (mode == 1) {
        area = (DR_AREA *)PREVIEW_CAM->packetCursor;
        PREVIEW_CAM->packetCursor = (int)(area + 1);
        full.x = 0;
        full.y = 0;
        full.w = 0x140;
        full.h = 0x1E0;
        SetDrawArea(area, &full);
        setaddr(area, getaddr((unsigned *)PREVIEW_CAM->activeOrderingTable));
        entry = (PreviewOTEntry *)PREVIEW_CAM->activeOrderingTable;
        area = (DR_AREA *)((unsigned)area & 0xFFFFFF);
        entry->tag = (entry->tag & 0xFF000000) | (unsigned)area;
    }
}

#undef PREVIEW_CAM

void initPreviewList(void)
{
    previewWorkBuffer = (char *)allocResidentBytes(0x4008);
    previewWorkBuffer[0x4000] = 0;
    previewWorkBuffer[0x4001] = 1;
    previewWorkBuffer[0x4002] = 0;
    previewWorkBuffer[0x4003] = 0;
    allocateOverlaySceneBuffers();
    initOverlaySceneCamera();
    queuePreviewFileRead();
    uploadMenuTimBundleWithScratchSize(menuGraphics[0x29], 0x10000);
    resetDrawSlotOffset(2, 0x14);
    setActiveDrawSlotMask(2, 0x100000);
    resetDrawSlotOffset(0, 9);
    resetDrawSlotOffset(0, 0xC);
    resetDrawSlotOffset(0, 0xA);
    resetDrawSlotOffset(0, 0xE);
    resetDrawSlotOffset(0, 8);
    setActiveDrawSlotMask(0, 0x5701);
    panelMenuState[1] = 1;
    setMenuRamp(2, 0, 0, 0);
    setDrawSelectionByte(1, 0);
    sceneObjectSlots[0]->flags = 0;
    sceneObjectSlots[2]->flags = 0;
    sceneObjectSlots[0]->modelIndex = 2;
    sceneObjectSlots[2]->modelIndex = 2;
    sceneObjectSlots[0]->modelFlags |= 1;
    sceneObjectSlots[0]->position.vx = 0;
    sceneObjectSlots[0]->position.vy = 0;
    sceneObjectSlots[0]->position.vz = 0;
    sceneObjectSlots[0]->rotation.vx = 0;
    sceneObjectSlots[0]->rotation.vy = 0x1000;
    sceneObjectSlots[0]->rotation.vz = 0x1000;
    sceneObjectSlots[2]->position.vx = 0;
    sceneObjectSlots[2]->position.vy = 0;
    sceneObjectSlots[2]->position.vz = 0;
    sceneObjectSlots[2]->rotation.vx = 0;
    sceneObjectSlots[2]->rotation.vy = 0x1000;
    sceneObjectSlots[2]->rotation.vz = 0x1000;
    ((Ovl2Cam *)stageScene)->activeCamera->fC4 = 1;
}

void waitForPreviewListModel(void)
{
    Ovl2Obj **objects;

    if (tryInstallPreviewModel() == 1) {
        ((unsigned char *)panelMenuState)[1] = 2;
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
    }

    objects = sceneObjectSlots;
    objects[2]->flags |= 0x1C000;
    objects[0]->flags = 0;
    setDrawSelectionByte(1, 0);
    setDrawSelectionByte(3, 0);
    setDrawSelectionByte(2, 0);
    setDrawSelectionByte(4, 0);
}


#define PAD_HELD (*(int *)(gameDisplayState + 0x128))
#define PAD_HIT (*(int *)(gameDisplayState + 0x12C))
/* The index into previewEntries, and how the list was left (1 or 2). */
#define LIST_SEL (*(u8 *)(previewWorkBuffer + 0x4000))
#define LIST_LEFT (*(u8 *)(previewWorkBuffer + 0x4003))
/* The 0x40-entry ordering table at 0x10 of what stageScene points to. */
#define VIEW_OT (*(u_long **)(stageScene + 0x10))
#define MAIN_OT (*(u_long **)((char *)menuGraphics + 8))

/* State step over the preview list: two pad bits move the selection
 * (the 0x30 limit is one past the table), 0x10 loads the entry's file if it has one and leaves with 1,
 * 0x20 leaves with 2; the view's ordering table is cleared and linked into
 * entry 3 of the main one each pass. */
void updatePreviewList(void)
{
    int r;

    setDrawSelectionByte(1, 0);
    if (PAD_HELD & 4) {
        setDrawSelectionByte(2, 1);
    } else {
        setDrawSelectionByte(2, 0);
    }
    if (PAD_HELD & 8) {
        setDrawSelectionByte(3, 1);
    } else {
        setDrawSelectionByte(3, 0);
    }
    if (OVL2_GS->records[0][8].phase == 2) {
        setDrawSelectionByte(4, 1);
    } else {
        setDrawSelectionByte(4, 0);
    }
    if (PAD_HIT & 8) {
        if (LIST_SEL < 0x30) {
            LIST_SEL++;
        }
        queuePreviewFileRead();
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    if (PAD_HIT & 4) {
        if (LIST_SEL != 0) {
            LIST_SEL--;
        }
        queuePreviewFileRead();
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    if ((PAD_HIT & 0x10) && !(PAD_HELD & 0x2F)) {
        if (previewEntries[LIST_SEL].selectionFile != 0) {
            displayScene->streamReadSlot = previewEntries[LIST_SEL].selectionFile;
            r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
            /* FAKE(expr): the store of 1 to 0x44 is made while the arguments are
             * set up, sharing the constant with the second one */
            enqueueStreamReadList(&displayScene->streamReadSlot, OVL2_CX->assetReadPending = 1, r, clearAssetReadPending);
        }
        panelMenuState[1] = 3;
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        LIST_LEFT = 1;
    }
    tryInstallPreviewModel();
    ClearOTagR(VIEW_OT, 0x40);
    setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
    setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
    setPreviewPoseAndProjectionOffset(0);
    drawPreviewScene(1);
    if ((PAD_HIT & 0x20) && !(PAD_HELD & 0x5F)) {
        panelMenuState[1] = 3;
        setMenuRamp(8, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        LIST_LEFT = 2;
    }
}

void finishPreviewListExit(void)
{
    unsigned char t;

    if (getMenuRampState(2) == 0) {
        t = LIST_LEFT;
        if (t == 1) {
            panelMenuState[1] = 4;
            setActiveDrawSlotMask(2, 0x200000);
            return;
        }
        if (t == 2) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            setResidentArenaCursor((int)previewWorkBuffer);
        }
    } else {
        ClearOTagR(VIEW_OT, 0x40);
        setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
        setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
        setPreviewPoseAndProjectionOffset(0);
        drawPreviewScene(1);
    }
}

void installPreviewSelection(void)
{
    DisplayScene *state;
    int *rec;
    int *t;
    SecondaryStageTables *tables;
    s32 **list;
    int i;
    int a;
    Ovl2Obj **objects;

    if (previewEntries[LIST_SEL].selectionFile == 0) {
        panelMenuState[1] = 5;
        uploadScenePalette(0);
        return;
    }
    if (OVL2_CX->assetReadPending == 0) {
        a = displayScene->streamReadSlot;
        *(int *)(previewWorkBuffer + 0x4004) = a;
        rec = (int *)relocateOffsetList((void *)a);
        state = displayScene;
        i = 0;
        setResidentArenaCursor(rec[3]);
        uploadMenuTimBundleWithScratchSize(rec[2], 0x10000);
        setResidentArenaCursor(rec[2]);
        t = (int *)allocResidentBytes(0x10000);
        func_800AFD08(rec[0], (int)t);
        tables = &state->secondary;
        tables->records = relocateOffsetList(t);
        for (; i < *t; i++) {
            list = tables->records;
            relocateOffsets((int)list[i], list[i] + 1, 6);
        }
        objects = sceneObjectSlots;
        tables->effects = (Unk800BCE50_C *)rec[1];
        ((Ovl2Cam *)stageScene)->nearModels[3] = (int)displayScene->secondary.records;
        objects[0]->flags |= 0x1C000;
        objects[2]->flags = 0;
        panelMenuState[1] = 5;
    }
}

void updateInteractivePreview(void)
{
    ClearOTagR(VIEW_OT, 0x40);
    setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
    setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
    if ((PAD_HIT & 0x20) && !(PAD_HELD & 0x5F)) {
        panelMenuState[1] = 6;
    } else {
        setPreviewPoseAndProjectionOffset(1);
        drawPreviewScene(0);
    }
}

void restorePreviewList(void)
{
    char *q;
    Ovl2Obj **objects;

    setActiveDrawSlotMask(2, 0x100000);
    q = previewWorkBuffer;
    if (previewEntries[LIST_SEL].selectionFile != 0) {
        objects = sceneObjectSlots;
        objects[0]->flags = 0;
        objects[2]->flags |= 0x1C000;
        setResidentArenaCursor(*(int *)(q + 0x4004));
        OVL2_GS->fFC = -0x100000;
        OVL2_GS->f100.vx = 0xC00;
        OVL2_GS->f100.vy = 0x2800;
        OVL2_GS->f100.vz = 0;
        queuePreviewFileRead();
        panelMenuState[1] = 1;
    } else {
        setMenuRamp(2, 1, 0, 0x19);
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
        panelMenuState[1] = 2;
    }
}
#endif
