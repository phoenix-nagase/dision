#include "ovl1/title_display.h"

/* PROTO: uploadMenuTimList reloads the header into a1. The resident
 * routine reads the count from the list and overwrites a1. */

extern void drainCardEvents(void);
extern void drainCardClearEvents(void);
extern s32 pollCardClearEvent(s32, s32);

/* The card state with the per-port bytes that the shared layout keeps as single fields or padding. */
typedef struct {
    char pad0[0x318];
    s32 infoPollCountdown;
    char pad31C[0x30];
    u8 pollStep[2];
    u8 pollEventResult[2];
    u8 tries[2];
} TitleCardPollState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TitleCardPollState, infoPollCountdown) == 0x318, "card countdown");
_Static_assert(__builtin_offsetof(TitleCardPollState, pollStep[1]) == 0x34D, "card port 1 step");
_Static_assert(__builtin_offsetof(TitleCardPollState, pollEventResult[1]) == 0x34F, "card port 1 event");
#endif

#define CARD ((TitleCardPollState *)cardState)
#define CARD_STEP(n) (CARD->pollStep[n])
#define CARD_EVENT(n) (CARD->pollEventResult[n])
#define CARD_TRIES(n) (CARD->tries[n])
#define CARD_TIMER (CARD->infoPollCountdown)

void updateCardPortPolling(void)
{
    s32 n = cardState->pollingPort;

    switch (CARD_STEP(n)) {
    case 0:
        cardState->pollingPort = 1 - cardState->pollingPort;
        break;
    case 1:
        drainCardEvents();
        _card_info(n << 4);
        CARD_STEP(n) = 2;
        CARD_TIMER = 300;
        break;
    case 2:
        CARD_EVENT(n) = pollCardEvent(n, 3);
        if (CARD_TIMER < 0) {
            CARD_STEP(n) = 1;
        } else {
            CARD_TIMER--;
        }
        break;
    case 3:
        cardState->cardEvent[n] = CARD_EVENT(n);
        switch (cardState->cardEvent[n]) {
        case 0:
            if (cardState->statusReady[n] == 1) {
                if (cardState->pollingEnabled != 0) {
                    CARD_STEP(n) = 1;
                } else {
                    CARD_STEP(n) = 0;
                }
                cardState->pollingPort = 1 - cardState->pollingPort;
            } else {
                drainCardClearEvents();
                _card_clear(n << 4);
                CARD_STEP(n) = 4;
            }
            break;
        case 2:
            if (CARD_TRIES(n) > 0x10) {
                cardState->statusReady[n] = 1;
            } else {
                cardState->statusReady[n] = 0;
                CARD_TRIES(n)++;
            }
            if (cardState->pollingEnabled != 0) {
                CARD_STEP(n) = 1;
            } else {
                CARD_STEP(n) = 0;
            }
            cardState->pollingPort = 1 - cardState->pollingPort;
            cardState->saveFileFound[n] = 0;
            break;
        case 3:
            cardState->cardEvent[n] = 0;
            drainCardClearEvents();
            _card_clear(n << 4);
            CARD_STEP(n) = 4;
            cardState->statusReady[n] = 0;
            CARD_TRIES(n) = 0;
            break;
        case 1:
            if (CARD_TRIES(n) > 0x10) {
                cardState->statusReady[n] = 1;
            } else {
                cardState->statusReady[n] = 0;
                CARD_TRIES(n)++;
            }
            if (cardState->pollingEnabled == 1) {
                CARD_STEP(n) = 1;
            } else {
                CARD_STEP(n) = 0;
            }
            cardState->pollingPort = 1 - cardState->pollingPort;
            break;
        default:
            cardState->statusReady[n] = 1;
            CARD_STEP(n) = 1;
            cardState->pollingPort = 1 - cardState->pollingPort;
            break;
        }
        break;
    case 4:
        do {
            CARD_EVENT(n) = pollCardClearEvent(n, 5);
        } while (CARD_EVENT(n) == 0xFF);
        break;
    case 5:
        cardState->cardEvent[n] = CARD_EVENT(n);
        drainCardEvents();
        _card_load(n << 4);
        CARD_STEP(n) = 6;
        break;
    case 6:
        CARD_EVENT(n) = pollCardEvent(n, 7);
        break;
    case 7:
        cardState->loadEvent[n] = CARD_EVENT(n);
        cardState->statusReady[n] = 1;
        switch (cardState->loadEvent[n]) {
        case 0:
            CARD_STEP(n) = 8;
            break;
        case 1:
        case 2:
            if (CARD_TRIES(n) > 0x10) {
                cardState->statusReady[n] = 1;
            } else {
                cardState->statusReady[n] = 0;
                CARD_TRIES(n)++;
            }
            CARD_STEP(n) = 1;
            break;
        case 3:
            cardState->statusReady[n] = 1;
            CARD_STEP(n) = 1;
            cardState->pollingPort = 1 - cardState->pollingPort;
            break;
        }
        break;
    case 8:
        cardState->fileDescriptor = open(cardState->saveFilePaths[n], 0x8001);
        if (cardState->fileDescriptor != -1) {
            cardState->saveFileFound[n] = 1;
        }
        close(cardState->fileDescriptor);
        CARD_STEP(n) = 1;
        cardState->statusReady[n] = 1;
        cardState->pollingPort = 1 - cardState->pollingPort;
        break;
    }
}

s32 scanCardDirectory(s32 port)
{
    char name[16];
    struct DIRENTRY ent;
    s32 n;

    if (requestCardPollingStop() == 0) {
        return -1;
    }
    n = 0;
    cardState->freeBlocks[port] = 15;
    sprintf(name, "bu%1d0:*.*", port);
    if (firstfile(name, &ent) != 0) {
        do {
            strcpy(cardState->fileNames[port][n], ent.name);
            cardState->freeBlocks[port] -= (ent.size + 0x1FFF) / 0x2000;
            n++;
        } while (nextfile(&ent) != 0);
    }
    cardState->fileCount[port] = n;
    resetCardPorts();
    return cardState->freeBlocks[port];
}

s32 stepCardIndexRead(s32 port, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (cardState->retryCountInitialized == 0) {
        cardState->retryCountInitialized = 1;
        cardState->retryCount = 0;
    }
    if (cardState->transferPending == 0) {
        fd = open(cardState->saveFilePaths[port], 0x8001);
        cardState->fileDescriptor = fd;
        if (fd == -1) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            return -1;
        }
        lseek(fd, 0x280, 0);
        read(cardState->fileDescriptor, cardState->accountIndex, sizeof(McAccountIndex));
        cardState->transferPending = 1;
    }
    r = pollCardEvent(port, 0);
    if (r == -1) {
        return 0;
    }
    close(cardState->fileDescriptor);
    cardState->transferPending = 0;
    sum = 0x41434533;
    p = cardState->accountIndex->words;
    p++;
    for (i = 0x1E; i >= 0; i--) {
        sum ^= *p++;
    }
    if (cardState->accountIndex->fields.checksum != sum || cardState->accountIndex->fields.tag != 0x990426) {
        resetCardPorts();
        cardState->retryCountInitialized = 0;
        return 2;
    }
    if (r != 0) {
        if (cardState->retryCount < 3) {
            cardState->retryCount++;
            return 0;
        }
        cardState->retryCountInitialized = 0;
        resetCardPorts();
        return -1;
    }
    cardState->retryCountInitialized = 0;
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardAccountReads(s32 port, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if ((cardState->accountIndex->fields.occupied >> cardState->readSlot) & 1) {
        if (requestCardPollingStop() == 0) {
            return 0;
        }
        if (cardState->retryCountInitialized == 0) {
            cardState->retryCountInitialized = 1;
            cardState->retryCount = 0;
        }
        if (cardState->transferPending == 0) {
            fd = open(cardState->saveFilePaths[port], 0x8001);
            cardState->fileDescriptor = fd;
            if (fd == -1) {
                if (cardState->retryCount < 3) {
                    cardState->retryCount++;
                    return 0;
                }
                resetCardPorts();
                cardState->retryCountInitialized = 0;
                cardState->readSlot = 0;
                return -1;
            }
            lseek(fd, cardState->readSlot * 0x480 + 0x300, 0);
            read(cardState->fileDescriptor, cardState->accounts[cardState->readSlot], 0x480);
            cardState->transferPending = 1;
        }
        r = pollCardEvent(port, 0);
        if (r == -1) {
            return 0;
        }
        close(cardState->fileDescriptor);
        cardState->transferPending = 0;
        if (r != 0) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            cardState->readSlot = 0;
            return -1;
        }
        sum = 0x41434533;
        p = (s32 *)cardState->accounts[cardState->readSlot];
        p++;
        for (i = 0x11E; i >= 0; i--) {
            sum ^= *p++;
        }
        if (*(s32 *)cardState->accounts[cardState->readSlot] != sum) {
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            cardState->readSlot = 0;
            return 2;
        }
    }
    if (cardState->readSlot < 2) {
        cardState->readSlot++;
        return 0;
    }
    cardState->readSlot = 0;
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardSaveReads(s32 port, s32 accountSlot, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (((s16)((TitleSaveSlot *)cardState->accounts[accountSlot])->saveMask >> cardState->readSlot) & 1) {
        if (requestCardPollingStop() == 0) {
            return 0;
        }
        if (cardState->retryCountInitialized == 0) {
            cardState->retryCountInitialized = 1;
            cardState->retryCount = 0;
        }
        if (cardState->transferPending == 0) {
            fd = open(cardState->saveFilePaths[port], 0x8001);
            cardState->fileDescriptor = fd;
            if (fd == -1) {
                if (cardState->retryCount < 3) {
                    cardState->retryCount++;
                    return 0;
                }
                cardState->retryCountInitialized = 0;
                resetCardPorts();
                cardState->readSlot = 0;
                return -1;
            }
            lseek(fd, cardState->readSlot * 0x180 + 0x1080 + accountSlot * 0x900, 0);
            read(cardState->fileDescriptor, cardState->saveRecords[cardState->readSlot], 0x180);
            cardState->transferPending = 1;
        }
        r = pollCardEvent(port, 0);
        if (r == -1) {
            return 0;
        }
        close(cardState->fileDescriptor);
        cardState->transferPending = 0;
        if (r != 0) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            cardState->retryCountInitialized = 0;
            resetCardPorts();
            cardState->readSlot = 0;
            return -1;
        }
        sum = 0x41434533;
        p = (s32 *)cardState->saveRecords[cardState->readSlot];
        p++;
        for (i = 0x5E; i >= 0; i--) {
            sum ^= *p++;
        }
        if (*(s32 *)cardState->saveRecords[cardState->readSlot] != sum) {
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            cardState->readSlot = 0;
            return 2;
        }
    }
    if (cardState->readSlot < 6) {
        cardState->readSlot++;
        return 0;
    }
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    cardState->retryCountInitialized = 0;
    cardState->readSlot = 0;
    return 1;
}

s32 stepCardHeaderWrite(s32 port, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (cardState->retryCountInitialized == 0) {
        cardState->retryCountInitialized = 1;
        cardState->retryCount = 0;
    }
    if (cardState->transferPending == 0) {
        fd = open(cardState->saveFilePaths[port], 0x8002);
        cardState->fileDescriptor = fd;
        if (fd == -1) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            return -1;
        }
        write(fd, cardHeader, 0x280);
        cardState->transferPending = 1;
    }
    r = pollCardEvent(port, 0);
    if (r == -1) {
        return 0;
    }
    close(cardState->fileDescriptor);
    cardState->transferPending = 0;
    if (r != 0) {
        if (cardState->retryCount < 3) {
            cardState->retryCount++;
            return 0;
        }
        cardState->retryCountInitialized = 0;
        resetCardPorts();
        return -1;
    }
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

/* The index and account writes share the retry count across success.
 * Both return 0 while waiting or retrying, 1 on success and -1 on exhaustion. */
s32 stepCardIndexWrite(s32 port, s32 accountSlot, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (cardState->retryCountInitialized == 0) {
        cardState->retryCountInitialized = 1;
        cardState->retryCount = 0;
    }
    if (cardState->transferPending == 0) {
        if (accountSlot >= 0) {
            cardState->accountIndex->fields.occupied |= 1 << accountSlot;
            cardState->accountIndex->fields.writeCount++;
        } else {
            cardState->accountIndex->fields.occupied = 0;
            cardState->accountIndex->fields.writeCount = 0;
        }
        sum = 0x41434533;
        p = cardState->accountIndex->words;
        p++;
        for (i = 0x1E; i >= 0; i--) {
            sum ^= *p++;
        }
        fd = open(cardState->saveFilePaths[port], (cardState->accountIndex->fields.checksum = sum, 0x8002));
        cardState->fileDescriptor = fd;
        if (fd == -1) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            return -1;
        }
        lseek(fd, 0x280, 0);
        write(cardState->fileDescriptor, cardState->accountIndex, sizeof(McAccountIndex));
        cardState->transferPending = 1;
    }
    r = pollCardEvent(port, 0);
    if (r == -1) {
        return 0;
    }
    close(cardState->fileDescriptor);
    cardState->transferPending = 0;
    if (r != 0) {
        if (cardState->retryCount < 3) {
            cardState->retryCount++;
            return 0;
        }
        resetCardPorts();
        cardState->retryCountInitialized = 0;
        return -1;
    }
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardAccountWrite(s32 port, s32 accountSlot, u32 saveSlot, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (cardState->retryCountInitialized == 0) {
        cardState->retryCountInitialized = 1;
        cardState->retryCount = 0;
    }
    if (saveSlot < 6) {
        ((TitleSaveSlot *)cardState->workingAccount)->fileCursor = saveSlot;
        ((TitleSaveSlot *)cardState->workingAccount)->saveMask =
            ((TitleSaveSlot *)cardState->accounts[accountSlot])->saveMask;
        ((TitleSaveSlot *)cardState->workingAccount)->saveMask |= 1 << saveSlot;
    } else if (saveSlot == 6) {
        ((TitleSaveSlot *)cardState->workingAccount)->fileCursor = 0;
        ((TitleSaveSlot *)cardState->workingAccount)->saveMask = 0;
    }
    if (cardState->transferPending == 0) {
        sum = 0x41434533;
        p = (s32 *)cardState->workingAccount;
        p++;
        for (i = 0x11E; i >= 0; i--) {
            sum ^= *p++;
        }
        fd = open(cardState->saveFilePaths[port], (*(s32 *)cardState->workingAccount = sum, 0x8002));
        cardState->fileDescriptor = fd;
        if (fd == -1) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            return -1;
        }
        lseek(fd, accountSlot * 0x480 + 0x300, 0);
        write(cardState->fileDescriptor, cardState->workingAccount, 0x480);
        cardState->transferPending = 1;
    }
    r = pollCardEvent(port, 0);
    if (r == -1) {
        return 0;
    }
    close(cardState->fileDescriptor);
    cardState->transferPending = 0;
    if (r != 0) {
        if (cardState->retryCount < 3) {
            cardState->retryCount++;
            return 0;
        }
        cardState->retryCountInitialized = 0;
        resetCardPorts();
        return -1;
    }
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardSaveWrite(s32 port, s32 accountSlot, s32 saveSlot, s32 resetPortsOnSuccess)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (cardState->retryCountInitialized == 0) {
        cardState->retryCountInitialized = 1;
        cardState->retryCount = 0;
    }
    if (cardState->transferPending == 0) {
        sum = 0x41434533;
        p = (s32 *)cardState->workingSave;
        p++;
        for (i = 0x5E; i >= 0; i--) {
            sum ^= *p++;
        }
        fd = open(cardState->saveFilePaths[port], (*(s32 *)cardState->workingSave = sum, 0x8002));
        cardState->fileDescriptor = fd;
        if (fd == -1) {
            if (cardState->retryCount < 3) {
                cardState->retryCount++;
                return 0;
            }
            resetCardPorts();
            cardState->retryCountInitialized = 0;
            return -1;
        }
        lseek(fd, saveSlot * 0x180 + 0x1080 + accountSlot * 0x900, 0);
        write(cardState->fileDescriptor, cardState->workingSave, 0x180);
        cardState->transferPending = 1;
    }
    r = pollCardEvent(port, 0);
    if (r == -1) {
        return 0;
    }
    close(cardState->fileDescriptor);
    cardState->transferPending = 0;
    if (r != 0) {
        if (cardState->retryCount < 3) {
            cardState->retryCount++;
            return 0;
        }
        resetCardPorts();
        cardState->retryCountInitialized = 0;
        return -1;
    }
    if (resetPortsOnSuccess == 1) {
        resetCardPorts();
    }
    return 1;
}

void setWorkingAccountName(char *name) {
    strcpy(cardState->workingAccount + 8, name);
}

void beginMenuExit(void)
{
    TitleMenuState *p = titleMenuState;
    p->stepTimer = 0;
    p->f10 = 0;
    p->groupStep = 1;
}

void waitForMenuCardIdle(void)
{
    if (requestCardPollingStop()) {
        int *p;
        closeMenuCardEvents();
        p = (int *)titleMenuState;
        /* Stop the per-frame card update and signal the scene exit. */
        p[6] = 0;
        ((TitleMenuState *)p)->exitRequest = 1;
    }
}

void initMenuGlyphQuads(s32 x, s32 y)
{
    s16 i;
    s16 j;
    s16 pal[16];
    RECT rect;

    menuTileBuffers = (MenuTileBuffers *)allocResidentBytes(12);
    for (i = 0; i < 2; i++) {
        menuTileBuffers->glyphQuadCursor = menuTileBuffers->glyphQuadBuffers[i] = (void *)allocResidentBytes(4000);
        for (j = 0; j < 100; j++) {
            setPolyFT4(menuTileBuffers->glyphQuadCursor);
            setSemiTrans(menuTileBuffers->glyphQuadCursor, 0);
            menuTileBuffers->glyphQuadCursor->r0 = 0x80;
            menuTileBuffers->glyphQuadCursor->g0 = 0x80;
            menuTileBuffers->glyphQuadCursor->b0 = 0x80;
            menuTileBuffers->glyphQuadCursor->tpage = 0x1D;
            menuTileBuffers->glyphQuadCursor->clut = getClut(x, y);
            menuTileBuffers->glyphQuadCursor++;
        }
    }
    rect.x = x;
    rect.y = y;
    rect.w = 16;
    rect.h = 1;
    pal[0] = 0;
    pal[1] = 0x7FFF;
    for (j = 2; j < 16; j++) {
        pal[j] = -0x8000;
    }
    LoadImage2(&rect, (u_long *)pal);
}

int getMenuRomGlyphAddress(unsigned char *a)
{
    return Krom2RawAdd(a[1] | (a[0] << 8));
}

void uploadMenuGlyphs(u8 *str)
{
    u8 buf[0x80];
    RECT rect = { 0x340, 0x100, 4, 0x10 };
    u16 *g;
    u8 *out;
    s32 row;
    s32 b;

    while (*str != 0) {
        g = (u16 *)getMenuRomGlyphAddress(str);
        if ((s32)g != -1) {
            out = buf;
            for (row = 0; row < 15; row++, g++) {
                for (b = 7; b >= 0; b--) {
                    if (b % 2 == 1) {
                        *out = (*g >> b) & 1;
                    } else {
                        *out++ |= ((*g >> b) & 1) ? 0x10 : 0;
                    }
                }
                for (b = 15; b >= 8; b--) {
                    if (b % 2 == 1) {
                        *out = (*g >> b) & 1;
                    } else {
                        *out++ |= ((*g >> b) & 1) ? 0x10 : 0;
                    }
                }
            }
            for (row = 0x78; row < 0x80; row++) {
                buf[row] = 0;
            }
        } else {
            out = buf;
            for (row = 0x7F; row >= 0; row--) {
                *out++ = 0;
            }
        }
        LoadImage2(&rect, (u_long *)buf);
        rect.x += 4;
        str += 2;
        if ((rect.x % 64) == 0) {
            rect.x -= 0x40;
            rect.y += 0x10;
        }
    }
}

void appendMenuGlyphRun(s16 x, s16 y, s16 start, s16 count, u_long *ot)
{
    s32 i;

    for (i = start; i < start + count; i++) {
        setUV4(menuTileBuffers->glyphQuadCursor, (i % 16) * 16, (i / 16) * 16, (i % 16) * 16 + 15, (i / 16) * 16,
               (i % 16) * 16, (i / 16) * 16 + 15, (i % 16) * 16 + 15, (i / 16) * 16 + 15);
        setXY4(menuTileBuffers->glyphQuadCursor, x + (i - start) * 16, y, x + (i - start) * 16 + 16, y,
               x + (i - start) * 16, y + 0x20, x + (i - start) * 16 + 16, y + 0x20);
        addPrim(ot, menuTileBuffers->glyphQuadCursor);
        menuTileBuffers->glyphQuadCursor++;
    }
}

void resetMenuGlyphQuads(void)
{
    MenuTileBuffers *q;
    int i;

    i = gameDisplayState->displayBufferIndex;
    q = menuTileBuffers;
    q->glyphQuadCursor = *(POLY_FT4 **)((char *)q + (i << 2));
}

void setMenuTextOrigin(s32 x, s32 y)
{
    MenuTextState *p = menuTextState;
    p->cursorX = x;
    p->originX = x;
    p->cursorY = y;
    p->originY = y;
}

void setMenuTextColor(s32 a, s32 b, s32 c)
{
    menuTextState->red = a;
    menuTextState->green = b;
    menuTextState->blue = c;
}

void setMenuTextBlendMode(blendMode)
    s16 blendMode;
{
    if (blendMode == -1) {
        menuTextState->semiTransparent = 0;
        menuTextState->blendMode = 0;
    } else {
        menuTextState->semiTransparent = 1;
        menuTextState->blendMode = blendMode;
    }
}

void setMenuTextRevealTick(s32 tick)
{
    menuTextState->revealTick = (u16)tick;
}

void setMenuTextReveal(s32 a, s32 b, s32 c)
{
    menuTextState->revealMode = a;
    menuTextState->revealStartTick = b;
    menuTextState->revealEndTick = c;
}

s32 selectMenuFont(s32 fontId)
{
    switch (fontId) {
    case 1:
        menuTextState->cellWidth = 6;
        menuTextState->cellHeight = 6;
        {
            MenuTextState *q = menuTextState;
            q->glyphsPerRow = 0x10;
            q->verticalScale = 2;
            q->clutX = q->textureX = q->textureY = 0x140;
            q->clutY = 0x158;
            q->firstChar = 0x20;
            q->baseTexturePage = getTPage(0, 0, q->textureX, q->textureY);
            q->clut = getClut(q->clutX, q->clutY);
        }
        menuTextState->proportional = 0;
        break;
    case 2:
        menuTextState->cellWidth = 6;
        menuTextState->cellHeight = 6;
        {
            MenuTextState *q = menuTextState;
            q->verticalScale = 2;
            q->textureX = 0x188;
            q->textureY = 0x119;
            q->glyphsPerRow = 0x20;
            q->clutX = 0x180;
            q->clutY = 0x1FE;
            q->firstChar = 0x20;
            q->baseTexturePage = getTPage(0, 0, q->textureX, q->textureY);
            q->clut = getClut(q->clutX, q->clutY);
        }
        menuTextState->proportional = 0;
        break;
    case 3:
        menuTextState->cellWidth = 0x10;
        menuTextState->cellHeight = 0x15;
        {
            MenuTextState *q = menuTextState;
            q->glyphsPerRow = 0x10;
            q->textureX = 0x300;
            q->textureY = 0x17E;
            q->clutX = 0x190;
            q->clutY = 0x2D;
            q->verticalScale = 1;
            q->firstChar = 0x21;
            q->baseTexturePage = getTPage(0, 0, q->textureX, q->textureY);
            q->clut = getClut(q->clutX, q->clutY);
        }
        menuTextState->proportional = 1;
        menuTextState->glyphAdvances = menuGlyphWidths3;
        menuTextState->spaceAdvance = 4;
        break;
    case 4:
        menuTextState->cellWidth = 0x10;
        menuTextState->cellHeight = 0x15;
        {
            MenuTextState *q = menuTextState;
            q->glyphsPerRow = 0x10;
            q->textureX = 0x300;
            q->textureY = 0x100;
            q->clutX = 0x190;
            q->clutY = 0x2D;
            q->verticalScale = 1;
            q->firstChar = 0x21;
            q->baseTexturePage = getTPage(0, 0, q->textureX, q->textureY);
            q->clut = getClut(q->clutX, q->clutY);
        }
        menuTextState->proportional = 1;
        menuTextState->glyphAdvances = menuGlyphWidths4;
        menuTextState->spaceAdvance = 4;
        break;
    case 7:
        menuTextState->cellWidth = 6;
        menuTextState->cellHeight = 0xA;
        {
            MenuTextState *q = menuTextState;
            q->glyphsPerRow = 0x19;
            q->verticalScale = 1;
            q->textureX = q->textureY = 0x180;
            q->clutX = 0x190;
            q->clutY = 0x1FF;
            q->firstChar = 0x30;
            q->baseTexturePage = getTPage(0, 0, q->textureX, q->textureY);
            q->clut = getClut(q->clutX, q->clutY);
        }
        menuTextState->proportional = 0;
        menuTextState->spaceAdvance = 6;
        menuTextState->semiTransparent = 0;
        menuTextState->blendMode = 0;
        break;
    }
}
