#include "common.h"
#include "psyq/string.h"
#include "psyq/libapi.h"
#include "ace3/offset_list.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_card.h"

extern const char menuCardMagic[3] __attribute__((aligned(4)));
extern const char menuCardTitle[49] __attribute__((aligned(4)));
const char menuCardMarker[] __attribute__((aligned(4))) = "CRD0";

void copyMenuCardIcons(s32 *icons, s32 *extra)
{
    CardHeader *p = &menuSaveState->header;
    s32 **tab;
    s32 *src;
    int n;
    int i;
    int j;

    if ((u32)icons >= 0x80000000 && (u32)icons <= 0x801FFFFF) {
        n = *icons;
        tab = relocateOffsetList(icons);
        p->iconMode = n + 0x10;
        src = tab[0];
        for (j = 0; j < 8; j++)
            p->palette[j] = src[j + 5];
        for (i = 0; i < n; i++) {
            src = tab[i];
            for (j = 0; j < 32; j++)
                *(s32 *)((u8 *)p + (i + 1) * 0x80 + j * 4) = src[j + 16];
        }
    }
    if ((u32)extra >= 0x80000000 && (u32)extra <= 0x801FFFFF) {
        for (i = 0; i < 32; i++)
            p->extra[i] = extra[i];
    }
}

void initMenuCardHeader(CardHeader *p, s32 *icons, s32 *extra)
{
    int i;

    /* The three-byte magic includes the byte replaced by iconMode. */
    memcpy((char *)p, menuCardMagic, sizeof(menuCardMagic));
    p->iconMode = 0x10 + sizeof(p->frames) / sizeof(p->frames[0]);
    p->blocks = 1;
    memcpy(p->title, menuCardTitle, sizeof(menuCardTitle));
    for (i = 2; i >= 0; i--)
        p->f44[i] = 0;
    p->f50 = 1;
    memcpy(p->marker, menuCardMarker, sizeof(menuCardMarker));
    p->marker[4] = 0;
    p->f57 = 0;
    p->f58 = 0;
    p->f5C = 0;
    copyMenuCardIcons(icons, extra);
}

#define DISPLAY ((GameDisplayState *)gameDisplayState)

void initMenuSaveAccount(MenuSaveAccount *m)
{
    MenuSavedProfile *d;
    int i, j;

    m->selectedSaveSlot = 0;
    for (i = 0; i < 60; i++) {
        m->bestFrames[3][i] = 0;
        m->bestFrames[2][i] = 0;
        m->bestFrames[1][i] = 0;
        m->bestFrames[0][i] = 0;
        /* Retail clears 60 bytes per 30-byte packed row. The writes
         * overlap and reach into the profile space initialized below. */
        ((u8 *)m + i)[0x1FC] = 0;
        ((u8 *)m + i)[0x21A] = 0;
        ((u8 *)m + i)[0x238] = 0;
        ((u8 *)m + i)[0x256] = 0;
    }
    m->totalDebriefEvents = 0;
    m->menuCrashTotal = 0;
    for (i = 0; i < 6; i++) {
        d = &m->profiles[i];
        for (j = 0; j < 20; j++)
            d->buttons[j] = DISPLAY->profiles[i].buttons[j + 11];
        d->options = DISPLAY->profiles[i].options;
        d->flags = DISPLAY->profiles[i].flags;
    }
    m->audioFlags = 0;
    m->voiceVolume = 0xCC;
    m->cdVolume = 0xCC;
    m->screenY = 0;
    m->screenX = 0;
    m->optionBits = 0;
    if (DISPLAY->input.flags & 4)
        m->optionBits = 0x10;
    if (DISPLAY->inputPanelEnabled & 1)
        m->optionBits |= 1;
    if (DISPLAY->input.flags & 1)
        m->optionBits |= 2;
    if (DISPLAY->input.flags & 2)
        m->optionBits |= 4;
    if (DISPLAY->radarMapDisabled == 1)
        m->optionBits |= 8;
}

void clearMenuSaveSlot(MenuSaveSlot *slot)
{
    slot->flags = 0;
}

void initMenuCardPaths(void)
{
    int i;

    menuSaveState->transferRetries = 0;
    menuSaveState->f2C6 = 0;
    menuSaveState->f2C8 = 0;
#ifdef REGION_EUR
    strcpy(menuSaveState->saveFilePaths[0], "bu00:BESCESP02066AC3PAL");
    strcpy(menuSaveState->saveFilePaths[1], "bu10:BESCESP02066AC3PAL");
#else
    strcpy(menuSaveState->saveFilePaths[0], "bu00:BASLUS-00972AC3NA");
    strcpy(menuSaveState->saveFilePaths[1], "bu10:BASLUS-00972AC3NA");
#endif
    for (i = 0; i < 2; i++) {
        menuSaveState->portState[i] = 0;
        menuSaveState->infoOrClearResult[i] = 2;
        menuSaveState->loadResult[i] = 2;
    }
}

void initMenuSaveState(s32 *icons, s32 *extra)
{
    int i;

    initMenuCardPaths();
    initMenuCardHeader(&menuSaveState->header, icons, extra);
    initMenuSaveAccount(&menuSaveState->account);
    for (i = 0; i < 6; i++)
        clearMenuSaveSlot(&menuSaveState->slots[i]);
    openMenuCardEvents();
    resetMenuCardPorts();
}

#ifdef REGION_USA
void resetMenuSaveAccount(void)
{
    int i;

    initMenuSaveAccount(&menuSaveState->account);
    for (i = 0; i < 6; i++)
        clearMenuSaveSlot(&menuSaveState->slots[i]);
}
#endif

int getMenuSaveSlot(void)
{
    return menuSaveState->account.selectedSaveSlot;
}

void restoreMenuSaveLanguage(void)
{
    if (!(DISPLAY->menuModeFlags & 1))
        DISPLAY->languageId = menuSaveState->account.languageId;
}

void setStreamMono(s32 mono);
void applyStreamMix(void);
int _card_format(int channel);

void unpackMenuSaveAccount(void)
{
    MenuSaveAccount *m = &menuSaveState->account;
    MenuRecords *r = MENU_RECORDS;
    MenuSavedProfile *d;
    int i, j;

    r->flags = m->flags;
    r->selectedSaveSlot = m->selectedSaveSlot;
    r->saveId = m->saveId;
    r->savedMissionFrames = m->savedMissionFrames;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            r->stageEntryFlags[i * 8 + j] = (m->stageEntryBits[i] >> j) & 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++)
            r->stageOptionFlags[i * 8 + j] = (m->stageOptionBits[i] >> j) & 1;
    }
    for (i = 0; i < 60; i++) {
        r->bestFrames[0][i] = m->bestFrames[0][i];
        r->bestFrames[1][i] = m->bestFrames[1][i];
        r->bestFrames[2][i] = m->bestFrames[2][i];
        r->bestFrames[3][i] = m->bestFrames[3][i];
    }
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 2; j++) {
            r->bestRank[0][i * 2 + j] = (m->packedRanks[0][i] >> (j * 4)) & 15;
            r->bestRank[1][i * 2 + j] = (m->packedRanks[1][i] >> (j * 4)) & 15;
            r->bestRank[2][i * 2 + j] = (m->packedRanks[2][i] >> (j * 4)) & 15;
            r->bestRank[3][i * 2 + j] = (m->packedRanks[3][i] >> (j * 4)) & 15;
        }
    }
    r->totalDebriefEvents = m->totalDebriefEvents;
    r->menuCrashTotal = m->menuCrashTotal;
    for (j = 0; j < 6; j++) {
        d = &m->profiles[j];
        for (i = 11; i < 31; i++)
            DISPLAY->profiles[j].buttons[i] = d->buttons[i - 11];
        DISPLAY->profiles[j].options = d->options;
        DISPLAY->profiles[j].flags = d->flags;
    }
    if (m->optionBits & 0x10)
        DISPLAY->input.flags |= 4;
    else
        DISPLAY->input.flags &= ~4;
    displayControl->screenX = m->screenX;
    displayControl->screenY = m->screenY;
    DISPLAY->voiceVolume = m->voiceVolume;
    DISPLAY->cdVolume = m->cdVolume;
    DISPLAY->audioFlags = m->audioFlags;
    if (DISPLAY->audioFlags & 1)
        setStreamMono(1);
    else
        setStreamMono(0);
    applyStreamMix();
    if (m->optionBits & 1)
        DISPLAY->inputPanelEnabled |= 1;
    else
        DISPLAY->inputPanelEnabled &= ~1;
    if (m->optionBits & 2)
        DISPLAY->input.flags |= 1;
    else
        DISPLAY->input.flags &= ~1;
    if (m->optionBits & 4)
        DISPLAY->input.flags |= 2;
    else
        DISPLAY->input.flags &= ~2;
    if (m->optionBits & 8)
        DISPLAY->radarMapDisabled = 1;
    else
        DISPLAY->radarMapDisabled = 0;
    displayControl->requestFlags |= 2;
}

void unpackMenuSaveSlot(int slot)
{
    MenuSaveSlot *src = &menuSaveState->slots[slot];
    MenuRecords *q = MENU_RECORDS;
    int i, j, odd;

    q->totalMissionFrames = src->frames;
    DISPLAY->missionSlot = src->missionSlot;
    DISPLAY->difficulty = src->difficulty;
    for (i = 0; i < 60; i++) {
        q->lastFrames[i] = src->lastFrames[i];
        q->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        q->missionCrashes[i] = src->missionCrashes[i];
    }
    DISPLAY->stageEntryId = src->stageEntryId;
    DISPLAY->gunId = src->gunId;
    DISPLAY->primaryWeaponId = src->primaryWeaponId;
    DISPLAY->alternateWeaponId = src->alternateWeaponId;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            q->slotEntryFlags[i * 8 + j] = (src->stageEntryBits[i] >> j) & 1;
    }
    for (i = 0, odd = 1; i < 30; i++) {
        q->lastRank[i * 2] = src->packedLastRank[i] & 15;
        q->lastRank[odd] = src->packedLastRank[i] >> 4;
        odd += 2;
    }
}

void packMenuSaveAccount(int slot)
{
    MenuSaveAccount *m = &menuSaveState->account;
    MenuRecords *r = MENU_RECORDS;
    MenuSavedProfile *d;
    int i, j;

    m->flags = r->flags;
    m->selectedSaveSlot = r->selectedSaveSlot;
    m->languageId = DISPLAY->languageId;
    m->optionBits = 0;
    m->saveId = MENU_RECORDS->saveId;
    m->savedMissionFrames = MENU_RECORDS->savedMissionFrames;
    for (j = 0; j < 6; j++) {
        d = &m->profiles[j];
        for (i = 11; i < 31; i++)
            d->buttons[i - 11] = DISPLAY->profiles[j].buttons[i];
        d->options = DISPLAY->profiles[j].options;
        d->flags = DISPLAY->profiles[j].flags;
        if (DISPLAY->input.flags & 4)
            m->optionBits |= 0x10;
        else
            m->optionBits &= ~0x10;
    }
    for (i = 0; i < 8; i++) {
        m->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++)
            m->stageEntryBits[i] |= (r->stageEntryFlags[i * 8 + j] & 1) << j;
    }
    for (i = 0; i < 2; i++) {
        m->stageOptionBits[i] = 0;
        for (j = 0; j < 8; j++)
            m->stageOptionBits[i] |= (r->stageOptionFlags[i * 8 + j] & 1) << j;
    }
    for (i = 0; i < 60; i++) {
        m->bestFrames[0][i] = r->bestFrames[0][i];
        m->bestFrames[1][i] = r->bestFrames[1][i];
        m->bestFrames[2][i] = r->bestFrames[2][i];
        m->bestFrames[3][i] = r->bestFrames[3][i];
    }
    for (i = 0, j = 1; i < 30; i++) {
        m->packedRanks[0][i] = (r->bestRank[0][2 * i] & 15) | ((r->bestRank[0][j] & 15) << 4);
        m->packedRanks[1][i] = (r->bestRank[1][2 * i] & 15) | ((r->bestRank[1][j] & 15) << 4);
        m->packedRanks[2][i] = (r->bestRank[2][2 * i] & 15) | ((r->bestRank[2][j] & 15) << 4);
        m->packedRanks[3][i] = (r->bestRank[3][2 * i] & 15) | ((r->bestRank[3][j] & 15) << 4);
        j += 2;
    }
    m->screenX = displayControl->screenX;
    m->screenY = displayControl->screenY;
    m->voiceVolume = DISPLAY->voiceVolume;
    m->cdVolume = DISPLAY->cdVolume;
    m->audioFlags = DISPLAY->audioFlags;
    m->totalDebriefEvents = r->totalDebriefEvents;
    m->menuCrashTotal = r->menuCrashTotal;
    m->selectedSaveSlot = slot;
    if (DISPLAY->inputPanelEnabled & 1)
        m->optionBits |= 1;
    if (DISPLAY->input.flags & 1)
        m->optionBits |= 2;
    if (DISPLAY->input.flags & 2)
        m->optionBits |= 4;
    if (DISPLAY->radarMapDisabled == 1)
        m->optionBits |= 8;
}

void packMenuSaveSlot(int slot)
{
    MenuSaveSlot *dst = &menuSaveState->slots[slot];
    MenuRecords *src = MENU_RECORDS;
    int i, j, odd;

    dst->flags |= 1;
    dst->frames = src->totalMissionFrames;
    dst->missionSlot = *(u8 *)&DISPLAY->missionSlot;
    dst->difficulty = *(u8 *)&DISPLAY->difficulty;
    for (i = 0; i < 60; i++) {
        dst->lastFrames[i] = src->lastFrames[i];
        dst->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        dst->missionCrashes[i] = src->missionCrashes[i];
    }
    dst->stageEntryId = *(u8 *)&DISPLAY->stageEntryId;
    dst->gunId = DISPLAY->gunId;
    dst->primaryWeaponId = DISPLAY->primaryWeaponId;
    dst->alternateWeaponId = DISPLAY->alternateWeaponId;
    for (i = 0; i < 8; i++) {
        dst->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++)
            dst->stageEntryBits[i] |= (src->slotEntryFlags[i * 8 + j] & 1) << j;
    }
    for (i = 0, odd = 1; i < 30; i++) {
        dst->packedLastRank[i] = (src->lastRank[2 * i] & 15) | ((src->lastRank[odd] & 15) << 4);
        odd += 2;
    }
}

int stepCardFormat(int port)
{
    int result;

    if (!stopMenuCardPollingAndCheckIdle())
        return 0;
    result = _card_format(port << 4);
#ifdef REGION_USA
    /* The US release uses a fresh info event as the format result. */
    drainMenuCardEvents();
    _card_info(port << 4);
    do {
        menuSaveState->pollEventResult[port] = pollMenuCardEvent(port, 3);
    } while (menuSaveState->pollEventResult[port] == 0xFF);
    result = menuSaveState->pollEventResult[port] == 0 ? 1 : -1;
    stopMenuCardPollingAndCheckIdle();
#endif
    resetMenuCardPorts();
    if (result == 1)
        return 1;
    return -1;
}
