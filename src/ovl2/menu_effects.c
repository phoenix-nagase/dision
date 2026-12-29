#include "ovl2/menu_effects.h"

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
        setResidentArenaCursor(q->listBundleBase);
        break;
    case 2:
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        setResidentArenaCursor(OVL2_GS->listBundleBase);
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

#else
const RECT paletteSampleRect = {0x3F0, 0xD1, 16, 1};
#endif

void initMenuRingTrail(void *arg)
{
    char *a = arg;
#ifdef REGION_INTERNATIONAL
    RECT *texture = menuTrailRects;
    /* FAKE(asm): the PSX keeps the two table slots in s1 and the
     * effect base in s2 across the two allocator calls. */
    register u_long **tables __asm__("$17");
#else
    RECT r;
#endif
    short *q;
    int i;

    *(int *)(a + 0x78) = 0xC8;
    ((MenuEffectState *)a)->pathIncrement = 0x100;
#ifndef REGION_INTERNATIONAL
    *(short *)(a + 0x108) = 0x200;
#endif
    ((MenuEffectState *)a)->pathWavePhase = 0;
    ((MenuEffectState *)a)->ringScrollPhase = 0;
    ((MenuEffectState *)a)->pathRemainder = 0;
#ifdef REGION_INTERNATIONAL
    *(short *)(a + 0x108) = 0x200;
#endif
    *(short *)(a + 0x10A) = 0;
    ((MenuEffectState *)a)->effectFrame = 0;
#ifdef REGION_INTERNATIONAL
    q = (short *)(a + 0xB0);
    q[0] = getTPage(0, 0, texture->x, texture->y);
    q[1] = getClut(menuTrailRects[1].x, menuTrailRects[1].y);
    q[2] = (short)(texture->x % 64) * 4;
    q[3] = texture->y % 256;
    q[4] = 32;
    q[5] = 32;
    i = 0;
    tables = arg;
    for (; i < 2; i++)
        *tables++ = (u_long *)allocResidentBytes(0x400);
#else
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
#endif
    for (i = 0; i < 0x40; i++) {
        *(int *)(i * 8 + *(char **)(a + 0x80)) = 0;
        *(int *)(i * 8 + *(char **)(a + 0x80) + 4) = 0;
        ((MenuEffectState *)a)->pathPositions[i].vx = 0;
        ((MenuEffectState *)a)->pathPositions[i].vy = 0;
        ((MenuEffectState *)a)->pathPositions[i].vz = 0x5DA8 - (i * 0xC35 * 8) / 64;
    }
}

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
void advanceMenuTrailPath(MenuEffectState *a, MenuTrailWork *w)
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
            func_800A79A8(psv + 1, &w->pathRotation);
            gte_SetRotMatrix(&w->pathRotation);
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
    w->viewAngles.vz = 0;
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
    w->viewTranslation.vx = a->cameraMatrix.t[0] = -x;
    w->viewTranslation.vy = a->cameraMatrix.t[1] = -y;
    w->viewTranslation.vz = a->cameraMatrix.t[2] = -z;
    {
        int ex, ey, ez;
        gte_mfc2(ex, 25);
        gte_mfc2(ey, 26);
        gte_mfc2(ez, 27);
        dx = ex - x;
        dz = ez - z;
        dy = ey - y;
    }
    ((SVECTOR *)&a->viewAnglesXY)->vx = w->viewAngles.vx = ratan2(dy, dz);
    ((SVECTOR *)&a->viewAnglesXY)->vy = w->viewAngles.vy = ratan2(dx, dz);
    RotMatrix(&w->viewAngles, &a->cameraMatrix);
    TransposeMatrix(&a->cameraMatrix, &a->viewMatrix);
    ApplyMatrixLV(&a->viewMatrix, &w->viewTranslation, &w->viewTranslation);
    {
        vc = w->viewTranslation.vx;
        va = w->viewTranslation.vy;
        r = w->viewTranslation.vz;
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
#endif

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
#ifndef REGION_INTERNATIONAL
    int uv0;
    int uv1;
    int uv2;
    int uv3;
#endif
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

#ifdef REGION_INTERNATIONAL
    RECT *image = menuTrailRects;
    RECT *palette = &menuTrailRects[1];

    idx = 0;
    tpage = getTPage(0, 0, image->x, image->y);
    clut = getClut(palette->x, palette->y);
    v = TRAIL_V + 32 - ((ACT->ringScrollPhase << 2) & 0x1F);
    ot = (int *)ACT->activeOrderingTable;
    ring = 0;
#else
    idx = 0;
    ring = 0;
    tpage = *(u16 *)((char *)ACT + 0xB0);
    clut = *(u16 *)((char *)ACT + 0xB2);
    v = 0xE0 - ((ACT->ringScrollPhase << 2) & 0x1F);
    ot = (int *)ACT->activeOrderingTable;
#endif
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
            /* Separate GTE stores keep the shared point counter in t1 through the final copy. */
            gte_swc2o(out, 12, 0);
            gte_swc2o(out, 13, 4);
            gte_swc2o(out, 14, 8);
            out = &PRJ->depth[i - 3];
            gte_mfc2(mac, 8);
            gte_swc2o(out, 17, 0);
            gte_swc2o(out, 18, 4);
            gte_swc2o(out, 19, 8);
            PRJ->cue[i - 3] = PRJ->cue[i - 2] = PRJ->cue[i - 1] = mac;
        } while (i < 16);
        if (ring != 0) {
            gte_ldfc123(0x800);
            pkt = (u_long *)cursor;
            i = 0;
#ifndef REGION_INTERNATIONAL
            uv0 = (v << 8) | (clut << 16);
            {
                int page = (tpage << 16) | 0x1F;
                uv1 = (v << 8) | page;
            }
            uv2 = (v + 0x1F) << 8;
            uv3 = uv2 | 0x1F;
#endif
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
#ifdef REGION_INTERNATIONAL
                if (prevP->vy > 512 && prevQ->vy > 512 && p->vy > 512 && q->vy > 512) {
#else
                if (prevP->vy > 480 && prevQ->vy > 480 && p->vy > 480 && q->vy > 480) {
#endif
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
#ifdef REGION_INTERNATIONAL
                pkt[3] = TRAIL_U | (v << 8) | (clut << 16);
                pkt[5] = (TRAIL_U + 31) | (v << 8) | (tpage << 16);
                pkt[7] = TRAIL_U | ((v + 31) << 8);
                pkt[9] = (TRAIL_U + 31) | ((v + 31) << 8);
#else
                pkt[3] = uv0;
                pkt[5] = uv1;
                pkt[7] = uv2;
                pkt[9] = uv3;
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
            load = (u_long *)cursor;
            cursor += 0x34;
            pkt[0] = 0x0C000000;
            pkt[1] = 0xA0000000;
#ifdef REGION_INTERNATIONAL
            pkt[2] = palette->x | (palette->y << 16);
            pkt[3] = 0x00010010;
            pkt[12] = 0x01000000;
#else
            pkt[12] = 0x01000000;
            pkt[2] = 0x00D103F0;
            pkt[3] = 0x00010010;
#endif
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
    advanceMenuTrailPath((MenuEffectState *)a0, (MenuTrailWork *)a1);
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

POLY_FT4 *advanceAndDrawMenuPathSprites(MenuEffectState *a, MenuPathSpriteView *w, POLY_FT4 *p)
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
        RotMatrix((SVECTOR *)&((MenuEffectState *)menuEffects)->viewAnglesXY, &w->spriteOffsetMatrix);
        func_800A6ED8(&w->spriteOffsetMatrix, &((MenuEffectState *)menuEffects)->spriteOffsets[i]);
        z = a->spritePathIndices[i];
        RotMatrix(&a->pathAngles[z], &w->pathMatrix);
        func_800A6ED8(&w->pathMatrix, &a->pathPositions[z]);
        func_800A6748(&w->pathMatrix, &w->spriteOffsetMatrix, &w->worldMatrix);
        func_800A6748(&a->viewMatrix, &w->worldMatrix, &w->spriteViewMatrix);
        gte_SetRotMatrix(&w->spriteViewMatrix);
        gte_SetTransMatrix(&w->spriteViewMatrix);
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
        z = w->screenX - (size >> 2);
        x1 = z + (size >> 1);
        y0 = w->screenY - (size >> 1);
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

void resetMenuTrailView(MenuEffectState *a, MenuTrailWork *b)
{
    a->viewAnglesXY = 0; a->viewAngleZAndPad = 0; a->eye.vx = 0; a->eye.vy = 0; a->eye.vz = 0;
    RotMatrix((SVECTOR *)&a->viewAnglesXY, &a->cameraMatrix);
    b->negativeEye.vx = -a->eye.vx;
    b->negativeEye.vy = -a->eye.vy;
    b->negativeEye.vz = -a->eye.vz;
    func_800A6ED8(&a->cameraMatrix, &b->negativeEye);
    a->viewMatrix = a->cameraMatrix;
    TransposeMatrix(&a->cameraMatrix, &a->viewMatrix);
    ApplyMatrixLV(&a->viewMatrix, &b->negativeEye, &a->viewTranslation);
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

void *advanceAndDrawMenuTrails(MenuEffectState *a, MenuTrailWork *w, void *prim)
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
        RotMatrix(a->trailAngles[i], &w->sectionMatrix);
        func_800A6ED8(&w->sectionMatrix, &a->trailPositions[i][1]);
        gte_SetRotMatrix(w);
        gte_SetTransMatrix(w);
        gte_ldv0(&a->trailStep);
        gte_rtv0tr();
        gte_stlvnl(a->trailPositions[i]);
        if (hasMenuTrailPointInView((int *)a->trailPositions[i]) == 0) {
            resetMenuTrailAtViewEdge(i, a);
        } else {
            for (j = 0; j < 15; j++) {
                RotMatrix(&a->trailAngles[i][j], &w->sectionMatrix);
                func_800A6ED8(&w->sectionMatrix, &a->trailPositions[i][j]);
                func_800A6748(&a->viewMatrix, &w->sectionMatrix, &w->sectionViewMatrix);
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

void *runMenuTrailFrame(MenuEffectState *a, MenuTrailWork *work, void *prim)
{
    void *cursor = prim;
    MenuTrailWork *w;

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
        prim = (int)advanceAndDrawMenuPathSprites((MenuEffectState *)s, (MenuPathSpriteView *)0x1F800000, (POLY_FT4 *)prim);
    }
    if (first == 0 && second == 0 && ((MenuEffectState *)s)->saveTrailState != 0) {
        prim = (int)runMenuTrailFrame((MenuEffectState *)s, (MenuTrailWork *)0x1F800000, (void *)prim);
    }
    (((MenuEffectState *)s)->effectFrame)++;
    return prim;
}

#ifdef REGION_INTERNATIONAL
/* Image and palette rectangles saved before the menu's trail effects. */
RECT menuTrailRects[2] = {{896, 0, 8, 64}, {432, 63, 16, 1}};
RECT menuSpriteRects[2] = {{904, 0, 4, 16}, {432, 62, 16, 1}};
#endif
