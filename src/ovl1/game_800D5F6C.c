#include "common.h"
#include "psyq/libapi.h"
#include "psyq/string.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "ovl1/menu_audio.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
#include "ovl1/menu_draw.h"

/* PROTO: uploadMenuTimList reloads the header into a1. The resident
 * routine reads the count from the list and overwrites a1. */
extern s32 **relocateOffsetList(void *list, ...);

extern MenuTextState *menuTextState;
extern RECT *menuScratchRect;
extern MenuTileBuffers *menuTileBuffers;
extern unsigned char *menuHistory;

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
} Unk800D5F6C;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Unk800D5F6C, infoPollCountdown) == 0x318, "card countdown");
_Static_assert(__builtin_offsetof(Unk800D5F6C, pollStep[1]) == 0x34D, "card port 1 step");
_Static_assert(__builtin_offsetof(Unk800D5F6C, pollEventResult[1]) == 0x34F, "card port 1 event");
#endif

#define CARD ((Unk800D5F6C *)cardState)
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
        cardState->f2C[n] = CARD_EVENT(n);
        switch (cardState->f2C[n]) {
        case 0:
            if (cardState->f348[n] == 1) {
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
                cardState->f348[n] = 1;
            } else {
                cardState->f348[n] = 0;
                CARD_TRIES(n)++;
            }
            if (cardState->pollingEnabled != 0) {
                CARD_STEP(n) = 1;
            } else {
                CARD_STEP(n) = 0;
            }
            cardState->pollingPort = 1 - cardState->pollingPort;
            cardState->f34A[n] = 0;
            break;
        case 3:
            cardState->f2C[n] = 0;
            drainCardClearEvents();
            _card_clear(n << 4);
            CARD_STEP(n) = 4;
            cardState->f348[n] = 0;
            CARD_TRIES(n) = 0;
            break;
        case 1:
            if (CARD_TRIES(n) > 0x10) {
                cardState->f348[n] = 1;
            } else {
                cardState->f348[n] = 0;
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
            cardState->f348[n] = 1;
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
        cardState->f2C[n] = CARD_EVENT(n);
        drainCardEvents();
        _card_load(n << 4);
        CARD_STEP(n) = 6;
        break;
    case 6:
        CARD_EVENT(n) = pollCardEvent(n, 7);
        break;
    case 7:
        cardState->f30[n] = CARD_EVENT(n);
        cardState->f348[n] = 1;
        switch (cardState->f30[n]) {
        case 0:
            CARD_STEP(n) = 8;
            break;
        case 1:
        case 2:
            if (CARD_TRIES(n) > 0x10) {
                cardState->f348[n] = 1;
            } else {
                cardState->f348[n] = 0;
                CARD_TRIES(n)++;
            }
            CARD_STEP(n) = 1;
            break;
        case 3:
            cardState->f348[n] = 1;
            CARD_STEP(n) = 1;
            cardState->pollingPort = 1 - cardState->pollingPort;
            break;
        }
        break;
    case 8:
        cardState->fileDescriptor = open(cardState->saveFilePaths[n], 0x8001);
        if (cardState->fileDescriptor != -1) {
            cardState->f34A[n] = 1;
        }
        close(cardState->fileDescriptor);
        CARD_STEP(n) = 1;
        cardState->f348[n] = 1;
        cardState->pollingPort = 1 - cardState->pollingPort;
        break;
    }
}

s32 scanCardDirectory(s32 arg0)
{
    char name[16];
    struct DIRENTRY ent;
    s32 n;

    if (requestCardPollingStop() == 0) {
        return -1;
    }
    n = 0;
    cardState->f54[arg0] = 15;
    sprintf(name, "bu%1d0:*.*", arg0);
    if (firstfile(name, &ent) != 0) {
        do {
            strcpy(cardState->f5C[arg0][n], ent.name);
            cardState->f54[arg0] -= (ent.size + 0x1FFF) / 0x2000;
            n++;
        } while (nextfile(&ent) != 0);
    }
    cardState->f58[arg0] = n;
    resetCardPorts();
    return cardState->f54[arg0];
}

s32 stepCardIndexRead(s32 arg0, s32 arg1)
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
        fd = open(cardState->saveFilePaths[arg0], 0x8001);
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
        func_800AF3E8(fd, 0x280, 0);
        read(cardState->fileDescriptor, cardState->accountIndex, sizeof(McAccountIndex));
        cardState->transferPending = 1;
    }
    r = pollCardEvent(arg0, 0);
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
    if (arg1 == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardAccountReads(s32 arg0, s32 arg1)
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
            fd = open(cardState->saveFilePaths[arg0], 0x8001);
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
            func_800AF3E8(fd, cardState->readSlot * 0x480 + 0x300, 0);
            read(cardState->fileDescriptor, cardState->accounts[cardState->readSlot], 0x480);
            cardState->transferPending = 1;
        }
        r = pollCardEvent(arg0, 0);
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
    if (arg1 == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardSaveReads(s32 arg0, s32 arg1, s32 arg2)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    if (((s16)((Unk800DDA48_Slot *)cardState->accounts[arg1])->saveMask >> cardState->readSlot) & 1) {
        if (requestCardPollingStop() == 0) {
            return 0;
        }
        if (cardState->retryCountInitialized == 0) {
            cardState->retryCountInitialized = 1;
            cardState->retryCount = 0;
        }
        if (cardState->transferPending == 0) {
            fd = open(cardState->saveFilePaths[arg0], 0x8001);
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
            func_800AF3E8(fd, cardState->readSlot * 0x180 + 0x1080 + arg1 * 0x900, 0);
            read(cardState->fileDescriptor, cardState->f2FC[cardState->readSlot], 0x180);
            cardState->transferPending = 1;
        }
        r = pollCardEvent(arg0, 0);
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
        p = (s32 *)cardState->f2FC[cardState->readSlot];
        p++;
        for (i = 0x5E; i >= 0; i--) {
            sum ^= *p++;
        }
        if (*(s32 *)cardState->f2FC[cardState->readSlot] != sum) {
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
    if (arg2 == 1) {
        resetCardPorts();
    }
    cardState->retryCountInitialized = 0;
    cardState->readSlot = 0;
    return 1;
}

s32 stepCardHeaderWrite(s32 arg0, s32 arg1)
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
        fd = open(cardState->saveFilePaths[arg0], 0x8002);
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
    r = pollCardEvent(arg0, 0);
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
    if (arg1 == 1) {
        resetCardPorts();
    }
    return 1;
}

/* The index and account writes share the retry count across success.
 * Both return 0 while waiting or retrying, 1 on success and -1 on exhaustion. */
s32 stepCardIndexWrite(s32 arg0, s32 arg1, s32 arg2)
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
        if (arg1 >= 0) {
            cardState->accountIndex->fields.occupied |= 1 << arg1;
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
        fd = open(cardState->saveFilePaths[arg0], (cardState->accountIndex->fields.checksum = sum, 0x8002));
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
        func_800AF3E8(fd, 0x280, 0);
        write(cardState->fileDescriptor, cardState->accountIndex, sizeof(McAccountIndex));
        cardState->transferPending = 1;
    }
    r = pollCardEvent(arg0, 0);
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
    if (arg2 == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardAccountWrite(s32 arg0, s32 arg1, u32 arg2, s32 arg3)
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
    if (arg2 < 6) {
        ((Unk800DDA48_Slot *)cardState->workingAccount)->fileCursor = arg2;
        ((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask = ((Unk800DDA48_Slot *)cardState->accounts[arg1])->saveMask;
        ((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask |= 1 << arg2;
    } else if (arg2 == 6) {
        ((Unk800DDA48_Slot *)cardState->workingAccount)->fileCursor = 0;
        ((Unk800DDA48_Slot *)cardState->workingAccount)->saveMask = 0;
    }
    if (cardState->transferPending == 0) {
        sum = 0x41434533;
        p = (s32 *)cardState->workingAccount;
        p++;
        for (i = 0x11E; i >= 0; i--) {
            sum ^= *p++;
        }
        fd = open(cardState->saveFilePaths[arg0], (*(s32 *)cardState->workingAccount = sum, 0x8002));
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
        func_800AF3E8(fd, arg1 * 0x480 + 0x300, 0);
        write(cardState->fileDescriptor, cardState->workingAccount, 0x480);
        cardState->transferPending = 1;
    }
    r = pollCardEvent(arg0, 0);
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
    if (arg3 == 1) {
        resetCardPorts();
    }
    return 1;
}

s32 stepCardSaveWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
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
        fd = open(cardState->saveFilePaths[arg0], (*(s32 *)cardState->workingSave = sum, 0x8002));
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
        func_800AF3E8(fd, arg2 * 0x180 + 0x1080 + arg1 * 0x900, 0);
        write(cardState->fileDescriptor, cardState->workingSave, 0x180);
        cardState->transferPending = 1;
    }
    r = pollCardEvent(arg0, 0);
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
    if (arg3 == 1) {
        resetCardPorts();
    }
    return 1;
}

void setWorkingAccountName(char *arg) {
    strcpy(cardState->workingAccount + 8, arg);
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

void setMenuTextBlendMode(arg)
    s16 arg;
{
    if (arg == -1) {
        menuTextState->semiTransparent = 0;
        menuTextState->blendMode = 0;
    } else {
        menuTextState->semiTransparent = 1;
        menuTextState->blendMode = arg;
    }
}

void setMenuTextRevealTick(s32 arg0)
{
    menuTextState->revealTick = (u16)arg0;
}

void setMenuTextReveal(s32 a, s32 b, s32 c)
{
    menuTextState->revealMode = a;
    menuTextState->revealStartTick = b;
    menuTextState->revealEndTick = c;
}

s32 selectMenuFont(s32 arg0)
{
    switch (arg0) {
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

void getMenuTextCursor(short *a0, short *a1)
{
    void **p = (void **)&menuTextState;

    *a0 = ((MenuTextState *)*p)->cursorX;
    *a1 = ((MenuTextState *)*p)->cursorY;
}

void initMenuText(void)
{
    s32 i;
    s32 j;

    menuTextState = (MenuTextState *)allocResidentBytes(0x4C);
    for (i = 0; i < 2; i++) {
        menuTextState->packetBuffers[i] = (POLY_FT4 *)allocResidentBytes(1000 * sizeof(POLY_FT4));
        menuTextState->orderingTables[i] = (void *)allocResidentBytes(4);
        menuTextState->packetCursor = menuTextState->packetBuffers[i];
        menuTextState->semiTransparent = 0;
        menuTextState->blendMode = 0;
        selectMenuFont(4);
        for (j = 0; j < 1000; j++) {
            setPolyFT4(menuTextState->packetCursor);
            menuTextState->packetCursor++;
        }
    }
    menuTextState->formattedByteCount = 0;
    menuTextState->revealMode = 0;
    setMenuTextOrigin(10, 0xC8);
    setMenuTextColor(0x80, 0x80, 0x80);
}

void beginMenuText(u_long *ot)
{
    menuTextState->packetCursor = menuTextState->packetBuffers[gameDisplayState->displayBufferIndex];
    menuTextState->activeOrderingTable = menuTextState->orderingTables[gameDisplayState->displayBufferIndex];
    ClearOTagR(menuTextState->activeOrderingTable, 1);
    addPrim(ot, menuTextState->activeOrderingTable);
}

s32 appendMenuTextGlyph(u8 ch)
{
    u8 idx;
    s32 row, col;
    s16 u;
    u8 v;

    idx = ch - menuTextState->firstChar;
    row = idx / menuTextState->glyphsPerRow;
    col = idx % menuTextState->glyphsPerRow;
    u = col * menuTextState->cellWidth + menuTextState->textureX % 64 * 4;
    v = row * menuTextState->cellHeight;
    v += menuTextState->textureY % 256;
    setUVWH(menuTextState->packetCursor, u, v, menuTextState->cellWidth - 1, menuTextState->cellHeight - 1);
    setSemiTrans(menuTextState->packetCursor, menuTextState->semiTransparent);
    menuTextState->packetCursor->r0 = menuTextState->red;
    menuTextState->packetCursor->g0 = menuTextState->green;
    menuTextState->packetCursor->b0 = menuTextState->blue;
    {
        MenuTextState *t = menuTextState;

        t->packetCursor->tpage = getTPage(0, t->blendMode, t->textureX, t->textureY);
        t->packetCursor->clut = t->clut;
        if (t->revealMode == 1) {
            if (t->revealTick < t->revealStartTick) {
                return 0;
            }
            if (t->revealTick < t->revealEndTick) {
                setXYWH(t->packetCursor, t->cursorX,
                        t->cursorY + t->cellHeight * t->verticalScale / 2 * (t->revealEndTick - t->revealTick) / (t->revealEndTick - t->revealStartTick),
                        t->cellWidth - 1,
                        (t->cellHeight - 1) * t->verticalScale * (t->revealTick - t->revealStartTick) / (t->revealEndTick - t->revealStartTick));
            } else {
                setXYWH(t->packetCursor, t->cursorX, t->cursorY, t->cellWidth - 1, (t->cellHeight - 1) * t->verticalScale);
            }
        } else {
            setXYWH(t->packetCursor, t->cursorX, t->cursorY, t->cellWidth - 1, (t->cellHeight - 1) * t->verticalScale);
        }
    }
    {
        MenuTextState *t = menuTextState;

        addPrim(t->activeOrderingTable, t->packetCursor);
        if (t->proportional) {
            t->cursorX += t->glyphAdvances[idx];
        } else {
            t->cursorX += t->cellWidth;
        }
    }
    menuTextState->packetCursor++;
    /* no value on this path: retail sets v0 only for the clipped glyph, and the caller reads neither */
}

void drawMenuTextBuffer(u8 *str)
{
    s32 i;

    for (i = 0; i < menuTextState->formattedByteCount; i++) {
        if (str[i] == 10) {
            menuTextState->cursorX = menuTextState->originX;
            menuTextState->cursorY += menuTextState->cellHeight * menuTextState->verticalScale;
        } else if (str[i] == 9) {
            menuTextState->cursorX = menuTextState->originX;
        } else if (str[i] == 32) {
            MenuTextState *t = menuTextState;
            s32 w;

            if (t->proportional) {
                w = t->spaceAdvance;
            } else {
                w = t->cellWidth;
            }
            w &= 0xFF; /* FAKE(expr): a mask that changes nothing puts the width in v1 and the state pointer in a0 */
            t->cursorX += w;
        } else {
            appendMenuTextGlyph(str[i]);
        }
    }
}

void printMenuText(__builtin_va_alist)
    char *__builtin_va_alist;
{
    char buf[512];

    menuTextState->formattedByteCount = formatTextBuffer(buf, __builtin_va_alist, (void *)(&__builtin_va_alist + 1));
    drawMenuTextBuffer(buf);
}

s32 readMenuFileIntoArena(char *arg0, char *arg1, s32 arg2, s32 *arg3)
{
    char buf[0x50];
    char *p;
    void *ret;
    s32 q;

    strcpy(buf, arg0);
    p = buf + strlen(arg0);
    strcpy(p, arg1);
    ret = allocResidentBytes(arg2);
    q = open(buf, 1);
    if (q != -1) {
        *arg3 = read(q, ret, arg2);
    } else {
        *arg3 = q;
        ret = 0;
    }
    close(q);
    return (s32)ret;
}

int uploadTitleMenuTimList(int *list)
{
    int *scratch = allocResidentBytes(0x30000);
    int count = *list;
    int *source;
    int **items;

    if (count == 0x1A7A6C55) {
        func_800AFD08(list, (int)scratch);
        source = scratch;
        count = *scratch;
    } else {
        source = list;
    }
    items = relocateOffsetList(source, count);
    {
        /* FAKE(asm): jpn1 relocateOffsetList leaves its final loop count in
         * a1. Capture it after the call, alongside the list returned in v0. */
        register s32 relocatedCount __asm__("$5");
        __asm__ volatile("" : "=r"(relocatedCount) : "r"(items));
        uploadTimList(items, relocatedCount);
    }
    DrawSync(0);
    setResidentArenaCursor((u32)scratch);
    return 1;
}

void uploadMenuTimList(int *list)
{
    int n;
    int scratch;
    int **items;
    int *e;
    int i;

    n = *list;
    scratch = (int)allocResidentBytes(0x10000);
    items = relocateOffsetList(list, *list);
    for (i = 0; i < n; i++) {
        e = items[i];
        if (*e == 0x1A7A6C55) {
            func_800AFD08(e, scratch);
            e = (int *)scratch;
        }
        uploadTim(e);
        DrawSync(0);
    }
    setResidentArenaCursor(scratch);
}

void uploadTitleMenuTim(s32 arg)
{
    s32 r;

    r = (s32)allocResidentBytes(0x10000);
    if (*(s32 *)arg == 0x1A7A6C55)
    {
        func_800AFD08((void *)arg, r);
        uploadTim((void *)r);
    }
    else
    {
        uploadTim((void *)arg);
    }
    DrawSync(0);
    setResidentArenaCursor(r);
}

void uploadTitleMenuTimAt(void *a0, short a1, short a2, short a3, short a4)
{
    int x;

    x = (s32)allocResidentBytes(0x10000);
    if (*(int *)a0 == 0x1A7A6C55)
    {
        func_800AFD08(a0, x);
        a0 = (void *)x;
        uploadTimAt(a0, a1, a2, a3, a4);
    }
    else
    {
        uploadTimAt(a0, a1, a2, a3, a4);
    }
    DrawSync(0);
    setResidentArenaCursor(x);
}

void uploadMenuTimPalette(s32 *src, s32 *saved, s32 *gray)
{
    RECT rect;
    s32 scratch;
    s32 *tim;
    int i;

    rect.x = 0x1B0;
    rect.y = 0x38;
    rect.w = 0x10;
    rect.h = 8;
    scratch = (int)allocResidentBytes(0x10000);
    if (*src == 0x1A7A6C55) {
        func_800AFD08(src, scratch);
        tim = (s32 *)scratch;
        uploadTim(tim);
    } else {
        uploadTim(src);
        tim = src;
    }
    for (i = 0; i < 8; i++) {
        saved[i] = tim[i + 5];
        gray[i] = 0xCE73CE73;
    }
    LoadImage(&rect, (u_long *)gray);
    DrawSync(0);
    setResidentArenaCursor(scratch);
}

void titleMenuCallbackNoOp(void) {
}

typedef struct {
    u8 dfe, dtd, tp, abr;
    u16 x, y;
} DrawModeArgs;

DR_MODE *appendMenuDrawMode(DrawModeArgs *src, DR_MODE *buf, u_long *ot)
{
    DR_MODE *p = buf++;

    SetDrawMode(p, src->dfe, src->dtd,
                  ((src->tp & 3) << 7) | ((src->abr & 3) << 5)
                  | (s16)((s16)(src->y & 0x100) >> 4)
                  | ((src->x & 0x3FF) >> 6)
                  | ((s16)(src->y & 0x200) << 2), 0);
    addPrim(ot, p);
    return buf;
}

void *emitTitleMenuLine(LineQ *q, void *p, u_long *ot)
{
    LINE_F2 *l;

    l = (LINE_F2 *)p;
    p = (char *)p + sizeof(LINE_F2);
    setLineF2(l);
    setSemiTrans(l, q->semi);
    l->r0 = q->r;
    l->g0 = q->g;
    l->b0 = q->b;
    l->x0 = q->x0;
    l->y0 = q->y0;
    l->x1 = q->x1;
    l->y1 = q->y1;
    addPrim(ot, l);
    return p;
}

void *emitTitleMenuLinePair(LineQ *q, void *p, u_long *ot)
{
    void *r;

    r = emitTitleMenuLine(q, p, ot);
    q->y0 = (u16)q->y0 + 1;
    q->y1 = (u16)q->y1 + 1;
    return emitTitleMenuLine(q, r, ot);
}

u8 *emitTitleMenuThreePointLine(u8 *src, u8 *dest, u32 *arg)
{
    u8 *p;
    u32 v;

    p = dest;
    dest += 0x18;
    p[3] = 5;
    p[7] = 0x48;
    *(u32 *)(p + 0x14) = 0x55555555;
    if (src[0xF])
    {
        p[7] |= 2;
    }
    else
    {
        p[7] &= 0xFD;
    }
    v = *(u32 *)p;
    p[4] = src[0xC];
    p[5] = src[0xD];
    p[6] = src[0xE];
    *(u16 *)(p + 0x8) = *(u16 *)(src + 0x0);
    *(u16 *)(p + 0xA) = *(u16 *)(src + 0x2);
    *(u16 *)(p + 0xC) = *(u16 *)(src + 0x4);
    *(u16 *)(p + 0xE) = *(u16 *)(src + 0x6);
    *(u16 *)(p + 0x10) = *(u16 *)(src + 0x8);
    *(u16 *)(p + 0x12) = *(u16 *)(src + 0xA);
    *(u32 *)p = (v & 0xFF000000) | (*arg & 0xFFFFFF);
    *arg = (*arg & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return dest;
}

u8 *emitTitleMenuThreePointLinePair(s16 *src, u8 *dest, u32 *ot)
{
    u8 *next;

    next = emitTitleMenuThreePointLine((u8 *)src, dest, ot);
    src[1]++;
    src[3]++;
    src[5]++;
    return emitTitleMenuThreePointLine((u8 *)src, next, ot);
}

LINE_F4 *emitTitleMenuFourPointLine(Quad *q, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *line = p;
    p++;
    setLineF4(line);
    setSemiTrans(line, q->semi);
    line->r0 = q->r;
    line->g0 = q->g;
    line->b0 = q->b;
    line->x0 = q->x0;
    line->y0 = q->y0;
    line->x1 = q->x1;
    line->y1 = q->y1;
    line->x2 = q->x2;
    line->y2 = q->y2;
    line->x3 = q->x3;
    line->y3 = q->y3;
    addPrim(ot, line);
    return p;
}

LINE_F4 *emitTitleMenuFourPointLinePair(Quad *q, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *next;

    next = emitTitleMenuFourPointLine(q, p, ot);
    q->y0++;
    q->y1++;
    q->y2++;
    return emitTitleMenuFourPointLine(q, next, ot);
}

TILE *drawMenuBox(MenuBox *q, TILE *p, u_long *ot)
{
    TILE *tile = p;
    p++;
    setTile(tile);
    setSemiTrans(tile, q->semi);
    tile->r0 = q->r;
    tile->g0 = q->g;
    tile->b0 = q->b;
    tile->x0 = q->x;
    tile->y0 = q->y;
    tile->w = q->w;
    tile->h = q->h;
    addPrim(ot, tile);
    return p;
}

POLY_G4 *emitTitleMenuGouraudQuad(GQuad *q, POLY_G4 *p, u_long *ot)
{
    POLY_G4 *poly = p;
    p++;
    setPolyG4(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r0;
    poly->g0 = q->g0;
    poly->b0 = q->b0;
    poly->r1 = q->r1;
    poly->g1 = q->g1;
    poly->b1 = q->b1;
    poly->r2 = q->r2;
    poly->g2 = q->g2;
    poly->b2 = q->b2;
    poly->r3 = q->r3;
    poly->g3 = q->g3;
    poly->b3 = q->b3;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    poly->x3 = q->x3;
    poly->y3 = q->y3;
    addPrim(ot, poly);
    return p;
}

POLY_G3 *emitTitleMenuGouraudTriangle(GQuad *q, POLY_G3 *p, u_long *ot)
{
    POLY_G3 *poly = p;
    p++;
    setPolyG3(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r0;
    poly->g0 = q->g0;
    poly->b0 = q->b0;
    poly->r1 = q->r1;
    poly->g1 = q->g1;
    poly->b1 = q->b1;
    poly->r2 = q->r2;
    poly->g2 = q->g2;
    poly->b2 = q->b2;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    addPrim(ot, poly);
    return p;
}

POLY_FT4 *emitTitleMenuTexturedQuad(UnkD9748 *q, POLY_FT4 *p, u_long *ot)
{
    POLY_FT4 *poly = p;
    p++;
    setPolyFT4(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r;
    poly->g0 = q->g;
    poly->b0 = q->b;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    poly->x3 = q->x3;
    poly->y3 = q->y3;
    poly->u0 = (q->u % 64) * 4;
    poly->v0 = q->v % 256;
    poly->u1 = q->w + ((q->u % 64) * 4);
    poly->v1 = q->v % 256;
    poly->u2 = (q->u % 64) * 4;
    poly->v2 = (q->v % 256) + q->h;
    poly->u3 = q->w + ((q->u % 64) * 4);
    poly->v3 = (q->v % 256) + q->h;
    poly->tpage = getTPage(0, q->abr, q->u, q->v);
    poly->clut = getClut(q->cx, q->cy);
    addPrim(ot, poly);
    return p;
}

/* The textured quad of emitTitleMenuTexturedQuad as this function fills it: the size as two halfwords. */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, semi;
    char pad14[3];
    u8 abr;
    char pad18[8];
    s16 u, v;
    s16 w, h;
    u16 cx, cy;
} Quad800D9A08;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Quad800D9A08, semi) == 0x13, "rotating quad blend flag");
_Static_assert(__builtin_offsetof(Quad800D9A08, cy) == 0x2A, "rotating quad palette row");
#endif

/* A point (px, py) turned by the angle a; x is halved for the screen's pixel shape. */
#define TURN_X(a, px, py) ((rcos(a) * (px) / 4096 + rsin(a) * (py) / 4096) / 2)
#define TURN_Y(a, px, py) (-rsin(a) * (px) / 4096 + rcos(a) * (py) / 4096)

POLY_FT4 *queueCounterRotatingTitleMenuQuads(s16 x, s16 y, s32 angle, POLY_FT4 *p)
{
    Quad800D9A08 q;
    u_long *ot;

    ot = getMenuOrderingTable();
    q.u = 0x2E3;
    q.v = 0x94;
    q.w = 7;
    q.h = 15;
    q.cx = 0x180;
    q.cy = 10;
    q.r = 0x80;
    q.g = 0x80;
    q.b = 0x80;
    q.semi = 0;
    q.abr = 0;
    q.x0 = x + TURN_X(angle, -7, -7);
    q.y0 = y + TURN_Y(angle, -7, -7);
    q.x1 = x + TURN_X(angle, 7, -7);
    q.y1 = y + TURN_Y(angle, 7, -7);
    q.x2 = x + TURN_X(angle, -7, 7);
    q.y2 = y + TURN_Y(angle, -7, 7);
    q.x3 = x + TURN_X(angle, 7, 7);
    q.y3 = y + TURN_Y(angle, 7, 7);
    p = emitTitleMenuTexturedQuad((UnkD9748 *)&q, p, ot);
    q.u = 0x2E2;
    q.v = 0xA4;
    q.w = 13;
    q.h = 27;
    q.x0 = x + TURN_X(-angle, -13, -13);
    q.y0 = y + TURN_Y(-angle, -13, -13);
    q.x1 = x + TURN_X(-angle, 13, -13);
    q.y1 = y + TURN_Y(-angle, 13, -13);
    q.x2 = x + TURN_X(-angle, -13, 13);
    q.y2 = y + TURN_Y(-angle, -13, 13);
    q.x3 = x + TURN_X(-angle, 13, 13);
    q.y3 = y + TURN_Y(-angle, 13, 13);
    return emitTitleMenuTexturedQuad((UnkD9748 *)&q, p, ot);
}

const RECT menuCaptureRect = {0, 0, 320, 480};

const char menuDumpNameFormat[] = "sim:\\usr\\src\\t_dp%4d.tim";


void writeTitleMenuTimCapture(void *a0)
{
    RECT buf;
    char buf2[0x50];
    int *p = (int *)0x80200000;
    int handle;

    buf = menuCaptureRect;
    p[0] = 0x10;
    p[1] = 2;
    p[2] = 0x2580C;
    p[3] = 0;
    p[4] = 0x1E00140;
    buf.y = 0;
    StoreImage2(&buf, (u_long *)0x80200014);
    formatTextBuffer(buf2, menuDumpNameFormat, a0);
    handle = open(buf2, 0x202);
    write(handle, (int *)0x80200000, 0x4B014);
    close(handle);
}

/* The card format packs all 80 entries at +0x3EC into 20 bytes. */
void resetMenuRecords(void)
{
    u8 *base = (u8 *)gameDisplayState + 0x95C;
    int i;
    u8 *p;

    for (i = 179, p = base + i; i >= 0; i--, p--)
        p[0x43C] = 0;
    for (i = 79, p = base + i; i >= 0; i--, p--)
        p[0x3EC] = 0;
    for (i = 0; i < 60; i++) {
        MenuRecordBlock *q = (MenuRecordBlock *)base;

        q->bestRank[3][i] = 0;
        q->bestRank[2][i] = 0;
        q->bestRank[1][i] = 0;
        q->bestRank[0][i] = 0;
        q->lastRank[i] = 0;
        q->bestFrames[3][i] = 0xD2F0;
        q->bestFrames[2][i] = 0xD2F0;
        q->bestFrames[1][i] = 0xD2F0;
        q->bestFrames[0][i] = 0xD2F0;
        q->lastFrames[i] = 0xD2F0;
        q->lastDebriefEventCount[i] = 0;
        q->missionCrashes[i] = 0;
    }
    ((MenuRecordBlock *)base)->totalMissionFrames = 0;
    ((MenuRecordBlock *)base)->totalDebriefEvents = 0;
    ((MenuRecordBlock *)base)->totalCrashes = 0;
}

void initMenuAudio(void)
{
    MenuAudio *p;

    menuAudio = allocResidentBytes(sizeof(MenuAudio));
    p = menuAudio;
    p->fields[3] = 0x3FFF;
    p->fields[1] = 0;
    p->fields[2] = 0;
    p->fields[0] = 0;
    p->fields[4] = 0xFF;
    p->fields[5] = 0;
}

short *menuChannelSamples(int channel)
{
    int half;
    short *left, *right;
    short *result;

    half = SpuReadDecodedData(&menuAudio->samples, 5);
    SpuIsTransferCompleted(1);
    if (half == 0) {
        left = menuAudio->samples.cd_left + 100;
        right = menuAudio->samples.cd_right + 100;
    } else {
        left = menuAudio->samples.cd_left;
        right = menuAudio->samples.cd_right;
    }

    if (channel == 0)
        result = left;
    else if (channel == 1)
        result = right;
    else
        return (short *)1;
    return result;
}

int measureTitleMenuCdLevel(void)
{
    int sum0;
    int sum1;
    int i;
    short *p0;
    short *p1;

    sum0 = 0;
    sum1 = 0;
    p0 = menuChannelSamples(0);
    p1 = menuChannelSamples(1);

    for (i = 0; i < 100; i++)
    {
        sum0 += abs(*p0++);
        sum1 += abs(*p1++);
    }
    sum0 /= 100;
    sum1 /= 100;
    return (short)((sum0 + sum1) / 2);
}

void initMenuHistory(s32 arg0)
{
    int i;

    menuHistory = (unsigned char *)allocResidentBytes(0xC);
    *(s32 *)(menuHistory + 8) = (s32)relocateOffsetList((char *)arg0);
    for (i = 0; i < 8; i++)
        menuHistory[i] = 0;
    menuHistoryNoOp(i);
}

void menuHistoryNoOp(int arg0)
{
    int i = 5;

    do {
        i--;
    } while (i >= 0);
}

void pushMenuHistoryCode(int c)
{
    unsigned char *p = menuHistory;
    int i = 7;

    do {
        p[i + 1] = p[i];
        i--;
    } while (i >= 0);

    p[0] = c;
    menuHistoryNoOp(c);
}

int getMenuDiscCheckResult(void)
{
    return menuDiscCheck->result;
}

void setMenuDiscCheckStage(s32 arg0)
{
    menuDiscCheck->stage = arg0;
}

int resetMenuDiscCheck(void)
{
    menuDiscCheck->retry = 0;
    menuDiscCheck->result = 0;
    return 1;
}

s32 checkMenuStageDisc(void)
{
    s32 r = getDiscStatus();
    s32 c;

    if (r == 0) {
        menuDiscCheck->result = 1;
        return 0;
    }
    c = menuStageDiscMask[menuDiscCheck->stage];
    if (c == 3 || r == 3) {
        menuDiscCheck->result = 0;
        return 2;
    }
    if (r == 4 || r == -1) {
        if (c == 1) {
            menuDiscCheck->result = menuDiscCheck->retry == 0 ? 2 : 4;
        }
        if (menuStageDiscMask[menuDiscCheck->stage] == 2) {
            menuDiscCheck->result = menuDiscCheck->retry == 0 ? 3 : 5;
        }
        beginCdStop();
        return 1;
    }
    if (r == 1) {
        if (c == 1) {
            menuDiscCheck->result = 6;
            return 2;
        }
        if (menuDiscCheck->retry == 0) {
            menuDiscCheck->result = 3;
        } else {
            menuDiscCheck->result = 5;
        }
        beginCdStop();
        return 1;
    }
    if (r == 2) {
        if (c == 2) {
            menuDiscCheck->result = 6;
            return 2;
        }
        if (menuDiscCheck->retry == 0) {
            menuDiscCheck->result = 2;
        } else {
            menuDiscCheck->result = 4;
        }
        beginCdStop();
        return 1;
    }
    return 0;
}

int waitForMenuDiscPhaseThree(void)
{
    return (getCdRecoveryPhase() ^ 3) == 0;
}

int resumeMenuDiscCheck(void)
{
    int a;

    a = getCdRecoveryPhase();
    if (a != 1)
        return 0;
    menuDiscCheck->result = a;
    menuDiscCheck->retry = a;
    return 4;
}

u_long *getMenuOrderingTable(void)
{
    return menuDrawContext->activeOrderingTable;
}

void setMenuSlot(int id, s16 a, s16 x, s16 y, s16 z)
{
    MenuDrawContext *p;
    if ((unsigned)id < 32) {
        p = menuDrawContext;
        p->pageSlots[id].mode = a;
        p->pageSlots[id].offsetX = x;
        p->pageSlots[id].offsetY = y;
        p->pageSlots[id].f8 = z;
    }
}

void resetMenuSlot(int a0)
{
    setMenuSlot(a0, 1, 0, 0, 0);
}

void reverseMenuSlot(int id)
{
    MenuDrawContext *d = menuDrawContext;
    int off = id * sizeof(*d->pageSlots);
    Unk800DD9DC_20 *p = (void *)(off + (unsigned)d->pageSlots);

    setMenuSlot(id, 2, p->offsetX, p->offsetY, (short)-p->f8);
}

s16 getMenuSlotMode(int idx)
{
    MenuDrawContext *d = menuDrawContext;
    return d->pageSlots[idx].mode;
}

void setMenuPageMask(s32 arg0) {
    menuDrawContext->pageMask = arg0;
}

void setMenuTransition(s32 idx, s32 a1, s32 a2, s32 a3)
{
    if ((u32)idx < 0x10) {
        menuDrawContext->transitionPhases[idx] = a1;
        if (a3 >= 0) {
            menuDrawContext->transitionLimits[idx] = a3;
        }
        if (a2 >= 0) {
            menuDrawContext->transitionTicks[idx] = a2;
        }
    }
}

s32 getMenuTransitionPhase(int idx)
{
    return menuDrawContext->transitionPhases[idx];
}

int getMenuTransitionTick(int i)
{
    return menuDrawContext->transitionTicks[i];
}

void stepMenuTransitions(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (menuDrawContext->transitionPhases[i] == 1) {
            if (menuDrawContext->transitionTicks[i] < menuDrawContext->transitionLimits[i])
                menuDrawContext->transitionTicks[i]++;
            else
                menuDrawContext->transitionPhases[i] = 2;
        }
        if (menuDrawContext->transitionPhases[i] == 3) {
            if (menuDrawContext->transitionTicks[i] > 0)
                menuDrawContext->transitionTicks[i]--;
            else
                menuDrawContext->transitionPhases[i] = 0;
        }
    }
}

void setMenuScriptCondition(s32 index, s32 value)
{
    if ((u32)index < 0x40)
    {
        menuDrawContext->scriptConditions[index] = value;
    }
}

int allowMenuDraw(void)
{
    return 1;
}

s32 expandMenuRectInTwoStages(void)
{
    RECT r; /* x, y and w are three points of a range; h is never read */
    s32 t;
    RECT *d;
    s32 mode;

    t = menuDrawContext->transitionTicks[menuDrawContext->drawState->transitionIndex];
    ((RectWords *)&r)->xy = menuDrawContext->drawState->horizontalStartTick | (menuDrawContext->drawState->horizontalEndTick << 16);
    ((RectWords *)&r)->wh = menuDrawContext->drawState->verticalEndTick;
    d = menuScratchRect;
    mode = menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex];
    if (mode == 0) {
        return 0;
    }
    if (mode == 2) {
        return 1;
    }
    if (t < r.x) {
        return 0;
    }
    if (t < r.y) {
        d->x = menuDrawContext->drawState->originX + (d->x - menuDrawContext->drawState->originX) * (t - r.x) / (r.y - r.x);
        d->y = menuDrawContext->drawState->originY + (d->y - menuDrawContext->drawState->originY) / abs(d->y - menuDrawContext->drawState->originY);
        d->w = d->w * (t - r.x) / (r.y - r.x);
        d->h = 2;
        return 1;
    }
    if (t >= r.w) {
        return 1;
    }
    d->y = menuDrawContext->drawState->originY + (d->y - menuDrawContext->drawState->originY) * (t - r.y) / (r.w - r.y);
    d->h = d->h * (t - r.y) / (r.w - r.y);
    return 1;
}

int isMenuTransitionFullyOpen(void)
{
    return menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex] == 2;
}

s32 expandMenuRectHorizontally(void)
{
    RECT r; /* x and y are the ends of a range; w is never read */
    s32 t;
    RECT *d;
    s32 mode;

    t = menuDrawContext->transitionTicks[menuDrawContext->drawState->transitionIndex];
    ((RectWords *)&r)->xy = menuDrawContext->drawState->horizontalStartTick | (menuDrawContext->drawState->horizontalEndTick << 16);
    ((RectWords *)&r)->wh = menuDrawContext->drawState->verticalEndTick;
    d = menuScratchRect;
    mode = menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex];
    if (mode == 0) {
        return 0;
    }
    if (mode == 2) {
        return 1;
    }
    if (t < r.x) {
        return 0;
    }
    if (t >= r.y) {
        return 1;
    }
    d->x = menuDrawContext->drawState->originX + (d->x - menuDrawContext->drawState->originX) * (t - r.x) / (r.y - r.x);
    d->w = d->w * (t - r.x) / (r.y - r.x);
    return 1;
}

void *appendMenuTile(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    MenuRectCommand *r = command;
    TILE *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (TILE *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    ((RectWords *)menuScratchRect)->xy = (u16)r->rect.x | (r->rect.y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->rect.w | (r->rect.h << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    ((RectWords *)&p->x0)->xy = ((menuScratchRect->x + o->offsetX) & 0xFFFF) | ((menuScratchRect->y + o->offsetY) << 16);
    ((RectWords *)&p->x0)->wh = (u16)menuScratchRect->w | (menuScratchRect->h << 16);
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setTile(p);
    setSemiTrans(p, r->semi);
    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x03000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

void *appendMenuSprite(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    UnkDB024 *r = command;
    SPRT *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (SPRT *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    ((RectWords *)&p->x0)->xy = ((r->x + o->offsetX) & 0xFFFF) | ((r->y + o->offsetY) << 16);
    *(s32 *)&p->w = ((r->w << 2) & 0xFFFF) | (r->h << 16);
    ((RectWords *)&p->x0)->wh = ((s16)(r->u % 64) << 2) | ((s16)(r->v % 256) << 8) | (getClut(r->cx, r->cy) << 16);
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setSprt(p);
    setSemiTrans(p, r->semi);
    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x04000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

void *appendMenuTexturePageMode(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    DR_MODE *p = menuDrawContext->packetCursor;
    UnkDB254 *r;

    menuDrawContext->packetCursor = p + 1;
    r = command;
    command = r + 1;
    SetDrawMode(p, 0, 0, getTPage(0, r->abr, r->x, r->y), 0);
    addPrim(&ot[menuDrawContext->drawState->orderingTableIndex], p);
    return command;
}

typedef struct {
    s16 x, y;
    u8 r, g, b, abr;
    u16 cx;
    s16 cy, u, v, w, h;
    s16 width, height, flag, value;
    u8 pad[2], depth, pad1F;
} MenuQuad;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuQuad) == 32, "menu quad stride");
_Static_assert(__builtin_offsetof(MenuQuad, depth) == 30, "menu quad depth");
#endif

void *appendMenuTexturedQuad(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    MenuQuad *r = command;
    POLY_FT4 *p;
    s16 abr;
    s16 semi;
    int scale;
    s16 u, v, w, h;

    command = r + 1;
    if (r->flag != 0 && r->value != menuDrawContext->scriptConditions[r->flag])
        return command;
    p = (POLY_FT4 *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    /* Retail tests the opaque sentinel separately for both fields. */
    abr = 0;
    semi = 0;
    if (r->abr != 0xFF)
        semi = 1;
    if (r->abr != 0xFF)
        abr = r->abr;
    ((RectWords *)menuScratchRect)->xy = (u16)r->x | ((u32)r->y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->width | ((u32)r->height << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0)
        return command;
    scale = r->depth == 0 ? 4 : 2;
    if (r->width < 0)
        u = (s16)(r->u % 64) * scale - 1;
    else
        u = (s16)(r->u % 64) * scale;
    if (r->height < 0)
        v = r->v % 256 - 1;
    else
        v = r->v % 256;
    if (r->width != r->w * scale)
        w = r->w * scale - 1;
    else
        w = r->w * scale;
    if (r->height == r->h)
        h = r->h;
    else
        h = r->h - 1;
    if (u + w == 256)
        w--;
    if (v + h == 256)
        h--;
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setPolyFT4(p);
    setSemiTrans(p, semi);
    *(s32 *)&p->u0 = u | ((u32)v << 8) | ((u32)getClut(r->cx, r->cy) << 16);
    *(s32 *)&p->u1 = (u + w) | ((u32)v << 8) | ((u32)getTPage(r->depth, abr, r->u, r->v) << 16);
    *(s32 *)&p->u2 = u | ((u32)(v + h) << 8);
    *(s32 *)&p->u3 = (u + w) | ((u32)(v + h) << 8);
    *(s32 *)&p->x0 = ((u32)(menuScratchRect->y + o->offsetY) << 16) | ((menuScratchRect->x + o->offsetX) & 0xFFFF);
    *(s32 *)&p->x1 = ((u32)(menuScratchRect->y + o->offsetY) << 16) | ((menuScratchRect->x + o->offsetX + menuScratchRect->w) & 0xFFFF);
    *(s32 *)&p->x2 = ((u32)(menuScratchRect->y + o->offsetY + menuScratchRect->h) << 16) | ((menuScratchRect->x + o->offsetX) & 0xFFFF);
    *(s32 *)&p->x3 = ((u32)(menuScratchRect->y + o->offsetY + menuScratchRect->h) << 16) | ((menuScratchRect->x + o->offsetX + menuScratchRect->w) & 0xFFFF);

    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x09000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

typedef struct {
    RECT rect;
    int f8;
    int depth;
} AreaCommand;

void *appendMenuDrawArea(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    RECT r;
    DR_AREA *p = (DR_AREA *)menuDrawContext->packetCursor;
    AreaCommand *a = (AreaCommand *)((char *)command + 4);
    menuDrawContext->packetCursor++;
    command = a + 1;
    r.x = a->rect.x;
    r.y = a->rect.y;
    r.w = a->rect.w;
    r.h = a->rect.h;
    SetDrawArea(p, &r);
    addPrim(&ot[a->depth], p);
    return command;
}

void *setMenuDrawState(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    menuDrawContext->drawState = command;
    return (char *)command + 0x10;
}

void *appendMenuLine(void *command, u_long *ot, Unk800DD9DC_20 *o)
{
    MenuRectCommand *r = command;
    LINE_F2 *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (LINE_F2 *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    ((RectWords *)menuScratchRect)->xy = (u16)r->rect.x | (r->rect.y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->rect.w | (r->rect.h << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    p->x0 = menuScratchRect->x + o->offsetX;
    p->y0 = menuScratchRect->y + o->offsetY;
    p->x1 = menuScratchRect->w + o->offsetX;
    p->y1 = menuScratchRect->h + o->offsetY;
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setLineF2(p);
    setSemiTrans(p, r->semi);
    addPrim(&ot[menuDrawContext->drawState->orderingTableIndex], p);
    return command;
}

void drawScreenPositionGradients(void)
{
    MenuGradient gradient;

    gradient.quad.semi = 0;
    gradient.quad.x0 = 0x5A; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x5F; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x5A; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x5F; gradient.quad.y3 = 0x17D;
    gradient.quad.r0 = 0; gradient.quad.g0 = 0; gradient.quad.b0 = 0;
    gradient.quad.r1 = 0; gradient.quad.g1 = 0; gradient.quad.b1 = 0;
    gradient.quad.r2 = 0xFF; gradient.quad.g2 = 0; gradient.quad.b2 = 0;
    gradient.quad.r3 = 0xFF; gradient.quad.g3 = 0; gradient.quad.b3 = 0;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x66; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x6B; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x66; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x6B; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0; gradient.quad.g2 = 0xFF; gradient.quad.b2 = 0;
    gradient.quad.r3 = 0; gradient.quad.g3 = 0xFF; gradient.quad.b3 = 0;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x71; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x76; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x71; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x76; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0; gradient.quad.g2 = 0; gradient.quad.b2 = 0xFF;
    gradient.quad.r3 = 0; gradient.quad.g3 = 0; gradient.quad.b3 = 0xFF;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x81; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x86; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x81; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x86; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0xFF; gradient.quad.g2 = 0xFF; gradient.quad.b2 = 0xFF;
    gradient.quad.r3 = 0xFF; gradient.quad.g3 = 0xFF; gradient.quad.b3 = 0xFF;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
}

void drawAccountName(s16 x, s16 y, s32 arg2)
{
    LineQ q;
    s16 sx;
    s16 sy;

    selectMenuFont(4);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(0xF));
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextOrigin(x, y);
    printMenuText(getAccountDisplayName(arg2));
    if (menuDrawContext->accountDrawFlags & 4) {
        q.semi = 0;
        q.r = 0x28;
        q.g = 0x28;
        q.b = 0x28;
        getMenuTextCursor(&sx, &sy);
        q.x0 = sx;
        q.y0 = sy;
        q.x1 = sx + 8;
        q.y1 = sy;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy + 9;
        q.x1 = sx + 8;
        q.y1 = sy + 9;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy + 0x12;
        q.x1 = sx + 8;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy;
        q.x1 = sx;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx + 4;
        q.y0 = sy;
        q.x1 = sx + 4;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx + 8;
        q.y0 = sy;
        q.x1 = sx + 8;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    }
}

void setAccountNameDisplay(s32 a0, s32 a1, s32 a2, s32 a3)
{
    MenuDrawContext *p;

    p = menuDrawContext;
    p->accountNameX = a0;
    p->accountNameY = a1;
    if (a2 == 1) {
        p->accountDrawFlags |= 1;
    } else {
        p->accountDrawFlags &= ~1;
    }
    if (a3 == 1) {
        MenuDrawContext *q;
        q = menuDrawContext;
        q->accountDrawFlags |= 4;
    } else {
        MenuDrawContext *r;
        r = menuDrawContext;
        r->accountDrawFlags &= ~4;
    }
}

void drawWorkingAccountNameIfVisible(void)
{
    MenuDrawContext *d = menuDrawContext;
    if (d->accountDrawFlags & 1) {
        drawAccountName(d->accountNameX, d->accountNameY, 0);
    }
}

void setAccountListMode(s32 mode)
{
    if (mode == 2) {
        menuDrawContext->accountDrawFlags |= 0xA;
    } else if (mode == 1) {
        menuDrawContext->accountDrawFlags = (menuDrawContext->accountDrawFlags | 2) & -9;
    } else {
        menuDrawContext->accountDrawFlags &= -11;
    }
}

extern char emptyAccountLabel[];
extern char newAccountLabel[];
extern char downloadAccountLabel[];
extern char reopenAccountLabel[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D5F6C", emptyAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D5F6C", newAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D5F6C", downloadAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/game_800D5F6C", reopenAccountLabel);

/* Draw the three entries of the card list, greyed "empty" where the mask
 * has no bit; arg1 == 1 hides the selected one. */
void drawAccountList(s32 arg0, s32 arg1)
{
    s32 mask;

    mask = occupiedAccountMask();
    if (arg1 == 1) {
        mask &= ~(1 << titleMenuState->accountSlot);
    }
    if (menuDrawContext->accountDrawFlags & 2) {
        if (arg0 == 0) {
            selectMenuFont(4);
            setMenuTextReveal(1, 1, 1);
            setMenuTextBlendMode(2);
            setMenuTextRevealTick(1);
            setMenuTextOrigin(0x6A, 0x96);
            if (mask & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(1));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            setMenuTextOrigin(0x6A, 0xCC);
            if ((mask >> 1) & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(2));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            setMenuTextOrigin(0x6A, 0x101);
            if ((mask >> 2) & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(3));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
        }
        if (arg0 == 1) {
            selectMenuFont(4);
            setMenuTextBlendMode(2);
            setMenuTextReveal(1, 1, 1);
            setMenuTextRevealTick(1);
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0xBD);
            } else {
                setMenuTextOrigin(0x6A, 0xBD);
            }
            arg0 = mask & 1;
            if (arg0) {
                setMenuTextColor(0x80, 0x80, 0x80);
                setMenuScriptCondition(2, 0);
                printMenuText(getAccountDisplayName(1));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                setMenuScriptCondition(2, 1);
                printMenuText(emptyAccountLabel);
            }
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0xF2);
            } else {
                setMenuTextOrigin(0x6A, 0xF2);
            }
            arg0 = (mask >> 1) & 1;
            if (arg0) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(2));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0x125);
            } else {
                setMenuTextOrigin(0x6A, 0x125);
            }
            arg0 = (mask >> 2) & 1;
            if (arg0) {
                setMenuTextColor(0x80, 0x80, 0x80);
                setMenuScriptCondition(4, 0);
                printMenuText(getAccountDisplayName(3));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                setMenuScriptCondition(4, 1);
                printMenuText(emptyAccountLabel);
            }
        }
    }
}

void func_800DC424(void) {
}

void menuPageNoOp(void) {
}

void drawIntroMenuOptions(void)
{
    s32 b;
    s32 a;

    a = 1;
    if (getCardPortStatus(0) == 5) {
        goto set; /* FAKE(goto): keeps the 5 in a register and the two tests as branches, not a setcc */
    }
    if (getCardPortStatus(1) != 5) {
        a = 0;
        goto done;
    }
set:
    a = 1;
done:
    b = gameDisplayState->menuRecordBlock.reopenFlags & 1;
    selectMenuFont(4);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(3));
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextOrigin(0x6A, 0x96);
    printMenuText(newAccountLabel);
    setMenuTextOrigin(0x6A, 0xCC);
    if (a) {
        printMenuText(downloadAccountLabel);
    } else {
        setMenuTextBlendMode(1);
        setMenuTextColor(8, 0x30, 0x28);
        printMenuText(downloadAccountLabel);
        setMenuTextBlendMode(2);
        setMenuTextColor(0x80, 0x80, 0x80);
    }
    setMenuTextOrigin(0x6A, 0x101);
    if (b) {
        printMenuText(reopenAccountLabel);
    } else {
        setMenuTextBlendMode(1);
        setMenuTextColor(8, 0x30, 0x28);
        printMenuText(reopenAccountLabel);
        setMenuTextBlendMode(2);
        setMenuTextColor(0x80, 0x80, 0x80);
    }
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(4));
    setMenuTextColor(0x80, 0x80, 0x80);
}

void menuPage10NoOp(void) {
}

void drawKeyboardPage(void)
{
    MenuKey *key = titleMenuState->pages[titleMenuState->keyboardPage];
    int i;

    selectMenuFont(3);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(0xF));
    setMenuTextColor(0x80, 0x80, 0x80);
    for (i = 0; i < 50; i++) {
        setMenuTextOrigin(key[i].x, key[i].y);
        printMenuText(key[i].label);
    }
}

void menuPage12NoOp(void) {
}

void menuPage13NoOp(void) {
}

void menuPage14NoOp(void) {
}

void menuPage17NoOp(void) {
}

void menuPage18NoOp(void) {
}

void menuPage19NoOp(void) {
}

void drawMenuPage(int idx)
{
    s32 *p;
    u_long *s2;

    p = menuDrawContext->pageScripts[idx];
    s2 = menuDrawContext->activeOrderingTable;
    while (*p != -1) {
        if ((u32)*p < 7) {
            p = menuCommandHandlers[*p](p + 1, s2, &menuDrawContext->pageSlots[idx]);
        }
    }
    menuPageCallbacks[idx]();
}

void drawActiveMenuPages(void)
{
    unsigned int bits;
    int i;

    bits = menuDrawContext->pageMask;
    for (i = 0; i < 0x20; i++) {
        if (bits == 0)
            break;
        /* FAKE(asm): keep the bit test out of the empty-mask branch delay slot. */
        __asm__ volatile("" : : : "memory");
        if (bits & 1)
            drawMenuPage(i);
        bits >>= 1;
    }
}

void initMenuDrawContext(void)
{
    s32 i;

    menuDrawContext = (MenuDrawContext *)allocResidentBytes(sizeof(MenuDrawContext));
    menuDrawContext->pageSlots = (Unk800DD9DC_20 *)allocResidentBytes(0x20 * sizeof(Unk800DD9DC_20));
    menuDrawContext->pageScripts = allocResidentBytes(0x80);
    for (i = 0; i < 0x20; i++) {
        menuDrawContext->pageSlots[i].f0 = 0;
        menuDrawContext->pageSlots[i].f2 = 0;
    }
    for (i = 0; i < 2; i++) {
        menuDrawContext->orderingTables[i] = (void *)allocResidentBytes(0x40);
        menuDrawContext->packetBuffers[i] = (void *)allocResidentBytes(0x8000);
    }
    menuDrawContext->initialDrawState.originX = 0;
    menuDrawContext->initialDrawState.originY = 0;
    menuDrawContext->initialDrawState.horizontalStartTick = 0;
    menuDrawContext->initialDrawState.horizontalEndTick = 0;
    menuDrawContext->initialDrawState.verticalEndTick = 0;
    menuDrawContext->initialDrawState.filterIndex = 0;
    menuDrawContext->initialDrawState.transitionIndex = 0;
    menuDrawContext->initialDrawState.orderingTableIndex = 1;
    menuDrawContext->drawState = &menuDrawContext->initialDrawState;
    menuDrawContext->transitionTicks = (s16 *)allocResidentBytes(0x20);
    menuDrawContext->transitionPhases = (s16 *)allocResidentBytes(0x20);
    menuDrawContext->transitionLimits = (s16 *)allocResidentBytes(0x20);
    for (i = 0; i < 0x10; i++) {
        menuDrawContext->transitionTicks[i] = 0;
        menuDrawContext->transitionPhases[i] = 0;
        menuDrawContext->transitionLimits[i] = 0;
    }
    menuDrawContext->scriptConditions = (u8 *)allocResidentBytes(0x40);
    for (i = 0; i < 0x40; i++) {
        menuDrawContext->scriptConditions[i] = 0;
    }
    menuDrawContext->pageMask = 0;
    menuDrawContext->accountDrawFlags = 0;
    for (i = 0; i < 0x20; i++) {
        resetMenuSlot(i);
    }
}

void beginMenuOrderingTable(u_long *ot)
{
    menuDrawContext->activeOrderingTable = menuDrawContext->orderingTables[gameDisplayState->displayBufferIndex];
    menuDrawContext->packetCursor = menuDrawContext->packetBuffers[gameDisplayState->displayBufferIndex];
    ClearOTagR(menuDrawContext->activeOrderingTable, 16);
    addPrims(ot, &menuDrawContext->activeOrderingTable[15], menuDrawContext->activeOrderingTable);
}

void drawMenuPagesAndStepTransitions(void)
{
    VSync((menuScratchRect = (RECT *)0x1F800000, 1));
    menuDrawContext->packetCursor = menuDrawContext->packetBuffers[gameDisplayState->displayBufferIndex];
    drawActiveMenuPages();
    stepMenuTransitions();
}

Ovl1Handler menuGroup6Steps[] = {beginMenuExit, waitForMenuCardIdle};
