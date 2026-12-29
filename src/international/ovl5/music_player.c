#include "common.h"
#include "structs.h"
#include "ace3/scenes.h"
#include "psyq/libgpu.h"
#include "psyq/string.h"

typedef struct {
    int flags;
    int playing;
    int selected;
    int mode;
    int ticks;
    int exitTicks;
    int buttons;
    int delay;
} PlayerState;

extern GameDisplayState *gameDisplayState;
extern u32 playerTim[];
extern void uploadTim(void *);
extern void *allocResidentBytes(int);
extern void requestStreamReset(void *, void (*)(s32));
void initMusicPlayer(void);
int stepMusicPlayer(void);

extern int getDiscStatus(void);
extern int getCdRequestFlags(void);
extern int getCdStreamTicks(void);
extern int getActiveStreamId(void);
extern int syncStreamQueue(int);
extern void requestStreamMode(s32);
extern void enqueueStreamTrackList(void *, int, void (*)(s32));
u_long *drawMusicPlayer(u_long *, u_long *);

extern int queueText(int, int, char *);
extern int queueDecimal(int, int, int, int);
extern int playGameSample(int);
extern u_long *drawLocalizedGlyphs(u_long *, u_long *, int, int, int, const u8 *);
extern int measureLocalizedPrompt(const u8 *);
extern char *const playerStatus[4];
extern char playerNoNumber[], playerNoTime[], playerSeparator[];

#ifdef REGION_EUR
#define TRACK(id) {(id) - 7, 0, 0}
#else
#define TRACK(id) {id, 0, 0}
#endif

int playerRequests[39][3] = {
    TRACK(0x830), TRACK(0x82E), TRACK(0x823), TRACK(0x824),
    TRACK(0x81E), TRACK(0x81C), TRACK(0x81B), TRACK(0x82A),
    TRACK(0x821), TRACK(0x80C), TRACK(0x827), TRACK(0x817),
    TRACK(0x81F), TRACK(0x80F), TRACK(0x81A), TRACK(0x813),
    TRACK(0x80D), TRACK(0x819), TRACK(0x818), TRACK(0x814),
    TRACK(0x81D), TRACK(0x811), TRACK(0x822), TRACK(0x82B),
    TRACK(0x815), TRACK(0x825), TRACK(0x812), TRACK(0x829),
    TRACK(0x820), TRACK(0x828), TRACK(0x80B), TRACK(0x810),
    TRACK(0x80A), TRACK(0x816), TRACK(0x826), TRACK(0x82C),
    TRACK(0x80E), TRACK(0x82F), TRACK(0x82D),
};
#undef TRACK

/* Slot zero is the idle label. Track names use one-based display numbers. */
extern const u8 playerTitleText[];
const u8 *playerNames[40] = {
    playerTitleText + 0x1D0, playerTitleText + 0x1C8, playerTitleText + 0x1C0,
    playerTitleText + 0x1B8, playerTitleText + 0x1B0, playerTitleText + 0x19C,
    playerTitleText + 0x188, playerTitleText + 0x178, playerTitleText + 0x168,
    playerTitleText + 0x160, playerTitleText + 0x158, playerTitleText + 0x148,
    playerTitleText + 0x13C, playerTitleText + 0x130, playerTitleText + 0x124,
    playerTitleText + 0x11C, playerTitleText + 0x110, playerTitleText + 0x104,
    playerTitleText + 0x0FC, playerTitleText + 0x0EC, playerTitleText + 0x0D8,
    playerTitleText + 0x0CC, playerTitleText + 0x0C0, playerTitleText + 0x0B8,
    playerTitleText + 0x0A8, playerTitleText + 0x0A0, playerTitleText + 0x098,
    playerTitleText + 0x08C, playerTitleText + 0x084, playerTitleText + 0x078,
    playerTitleText + 0x068, playerTitleText + 0x05C, playerTitleText + 0x054,
    playerTitleText + 0x048, playerTitleText + 0x03C, playerTitleText + 0x02C,
    playerTitleText + 0x020, playerTitleText + 0x014, playerTitleText + 0x00C,
    playerTitleText + 0x000,
};

/* The player waits for step 9 in the resident stage scene. */
int playerSceneStep = 0;
PlayerState *player = 0;

void resetPlayerStage(void)
{
    playerSceneStep = 0;
}

int stepPlayerStage(void)
{
    int result = stageSceneHandlers[playerSceneStep]();

    if (result != 0) {
        if (result & 0x10000000)
            playerSceneStep = result & 255;
        else if (result & 0x4000000)
            playerSceneStep++;
        if (result & 0x40000000)
            gameDisplayState->flags |= 8;
    }
    return playerSceneStep == 9;
}

int initPlayerScene(void)
{
    gameDisplayState->flags |= 0x10000000;
    initMusicPlayer();
    resetPlayerStage();
    return 0x04000000;
}

int stepPlayerScene(void)
{
    gameDisplayState->replayCycleMode = 3;
    gameDisplayState->stageCycleIndex = 0;
    if (stepPlayerStage()) {
        gameDisplayState->replayCycleMode = 0;
        if (stepMusicPlayer() == 0)
            return 0;
    } else {
        return 0;
    }
    requestStreamReset(0, 0);
    return gameDisplayState->returnSceneIndex | 0x60000000;
}

void initMusicPlayer(void)
{
    player = allocResidentBytes(sizeof(PlayerState));
    player->playing = 0;
    player->selected = 0;
    player->flags = 0;
    player->mode = 0;
    player->ticks = 0;
    player->exitTicks = 0;
    player->buttons = 0;
    player->delay = 0;
    uploadTim(playerTim);
}

int stepMusicPlayer(void)
{
    int action = 0;
    int status = syncStreamQueue(1);
    int stream = getActiveStreamId();
    int ready = 1;
    int time = getCdStreamTicks();
    int mode;

    if (player->delay)
        player->delay--;
    if (getCdRequestFlags() & 0x40000000)
        player->flags |= 2;
    else
        player->flags &= ~2;
    if ((unsigned)(getDiscStatus() - 1) >= 3)
        ready = 0;
    if (!status && (player->flags & 1)) {
        action = 1;
        player->selected++;
    }
    if (status < 6 && !action && !player->exitTicks && ready) {
        int buttons = 0;

        /* GCC 2.8.1 schedules the stopped cases differently with !(flags & 1). */
        if (gameDisplayState->input.pressedOrRepeat & 8) {
            action = 1;
            buttons |= 8;
            player->selected++;
            if (~player->flags & 1)
                player->selected = 0;
        }
        if (gameDisplayState->input.pressedOrRepeat & 4) {
            /* Previous restarts the current track after its first 30 ticks. */
            if (status >= 2 || time < 30 || stream == -1)
                player->selected--;
            action = 1;
            buttons |= 4;
            if (~player->flags & 1)
                player->selected = 38;
        }
        if (!action && (gameDisplayState->input.pressed & 16)) {
            if (player->flags & 1) {
                if (stream >= 0 && time) {
                    action = 2;
                    buttons |= 1;
                }
            } else {
                action = 1;
                player->delay = 4;
                buttons |= 1;
            }
        }
        if (gameDisplayState->input.pressed & 160) {
            if (player->flags & 1) {
                action = 3;
                player->delay = 4;
            } else {
                action = 4;
            }
            buttons |= 2;
        }
        player->buttons = buttons;
    }
    if (player->selected < 0)
        player->selected = 38;
    if (player->selected >= 39)
        player->selected = 0;
    mode = 0;
    if (status) {
        mode = 4;
        if (player->flags & 1)
            mode = 2;
        if (player->flags & 2)
            mode = 3;
        if (status >= 2 || stream < 0 || !time || player->playing != player->selected)
            mode = 1;
    }
    if (player->exitTicks)
        mode |= 5;
    player->mode = mode;
    switch (action) {
    case 1:
        if (status)
            requestStreamReset(0, 0);
        enqueueStreamTrackList(playerRequests[player->selected], 1, 0);
        time = 0;
        player->playing = player->selected;
        player->flags |= 1;
        player->flags &= ~2;
        break;
    case 2:
        if (player->flags & 2)
            requestStreamMode(0);
        else
            requestStreamMode(1);
        break;
    case 3:
        requestStreamReset(0, 0);
        player->flags &= ~1;
        player->flags &= ~2;
        break;
    case 4:
        if (!player->exitTicks)
            player->exitTicks = 20;
        break;
    }
    player->ticks = time;
    gameDisplayState->framePacketCursor = drawMusicPlayer(
        gameDisplayState->frameOrderingTable,
        gameDisplayState->framePacketCursor);
    if (player->exitTicks && --player->exitTicks <= 0)
        return 1;
    return 0;
}

u_long *setPlayerPage(u_long *ot, u_long *p, int page)
{
    setlen(p, 1);
    p[1] = (page & 0x9FF) | 0xE1000000;
    addPrim(ot, p);
    return p + 2;
}

#ifdef REGION_EUR
#define PLAYER_Y 24
#else
#define PLAYER_Y 0
#endif

/* The packet takes the full previous head. Only its own address is masked. */
#define LINK_PLAYER(p, n) \
    (p)->tag = *ot | ((n) << 24); \
    *ot = (u_long)(p) << 8 >> 8

#define PLAYER_ICON(bits, uv) { \
    *(u_long *)&spr->r0 = 0x64000000 | ((flags & (bits)) ? light : dark); \
    *(u_long *)&spr->u0 = 0x4C3C0000 | (uv); \
    *(u_long *)&spr->w = (8 << 16) | 12; \
    spr->x0 = x; \
    spr->y0 = y; \
    x += gap; \
    LINK_PLAYER(spr, 4); \
    spr++; \
}

u_long *drawMusicPlayer(u_long *ot, u_long *p)
{
    int flags = 0;
    int track = player->selected + 1;
    int mode = 0;
    int baseX, baseY;
    int ticks = player->ticks;

    switch (player->mode) {
    case 0:
    case 4:
        track = 0;
        mode = 1;
        break;
    case 1:
        if (!(gameDisplayState->presentationCount & 2))
            break;
        /* fall through */
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        if (gameDisplayState->presentationCount & 8)
            flags |= 0x40;
        break;
    default:
        track = 0;
        mode = 0;
        flags = 0x88;
        break;
    }

    if (player->buttons & 8)
        flags |= 1;
    if (player->buttons & 4)
        flags |= 2;
    if (player->flags & 1) {
        flags |= 0x800;
        if (player->buttons & 1)
            flags |= 0x20;
        if (player->buttons & 2)
            flags |= 0x10;
    } else {
        if (player->buttons & 1)
            flags |= 4;
        if (player->buttons & 2)
            flags |= 0x18;
    }
    if (player->delay)
        flags ^= 0x800;
    if ((flags & 0x37) && !player->exitTicks)
        playGameSample(46);
    if ((flags & 8) && player->exitTicks == 20)
        playGameSample(48);

    baseX = 32;
    baseY = 196 + PLAYER_Y;
    {
        int left = baseX + 4;
        int top = baseY + 16;
        int x, y = top + 1;
        char *names[4];
        SPRT *spr = (SPRT *)p;

        memcpy(names, playerStatus, sizeof(names));
        p[1] = 0x66081020;
        p[3] = 0x4C3C1800;
        p[4] = (8 << 16) | 64;
        spr->x0 = left;
        spr->y0 = top;
        LINK_PLAYER(spr, 4);
        p += 5;

        x = queueText(left + 3, y, names[mode]) + 1;
        if (track)
            x = queueDecimal(x, y, track, 0x102);
        else
            x = queueText(x, y, playerNoNumber);
        x += 6;
        if (~flags & 0x40) {
#ifdef REGION_EUR
            int total = ticks / 50;
#else
            int total = ticks / 60;
#endif
            /* PSX GCC reuses s1 for the remainder after copying the quotient to a1. */
            int seconds = total / 60;
            int totalMinutes = seconds;
            int minutes;

            seconds = total % 60;
            minutes = totalMinutes % 60;
            if (flags & 0x80)
                queueText(x, y, playerNoTime);
            else {
                x = queueDecimal(x, y, minutes, 0x102);
                x = queueText(x, y, playerSeparator);
                queueDecimal(x, y, seconds, 0x102);
            }
        }

        x = left + 80;
        y = top - 8;
        if (~flags & 0x100) {
            const u8 *name = playerNames[track];
            int width;
            TILE *tile;
            int color = 0x7F7F7F;

            p = setPlayerPage(ot, p, 31);
            p = drawLocalizedGlyphs(ot, p, x, y, color, playerNames[track]);
            color = 0x7F0000;
            p = drawLocalizedGlyphs(ot, p, x + 1, y + 1, color, name);
            width = measureLocalizedPrompt(name);

            tile = (TILE *)p;
            *(u_long *)&tile->r0 = 0x62FFFFFF;
            tile->x0 = x;
            tile->y0 = y + 14;
            tile->w = width;
            tile->h = 1;
            LINK_PLAYER(tile, 3);
            tile++;
            *(u_long *)&tile->r0 = 0x62FF0000;
            tile->x0 = x + 1;
            tile->y0 = y + 15;
            tile->w = width;
            tile->h = 1;
            LINK_PLAYER(tile, 3);
            p = (u_long *)(tile + 1);
            p = setPlayerPage(ot, p, 53);
        }
    }
    {
        /* Advance the SPRT cursor in t1 before returning to the word cursor in s2. */
        SPRT *spr = (SPRT *)p;
        int dark = 0x383838;
        int light = 0x808080;
        int x = baseX + 6;
        int gap = 15;
        int y = baseY + 2;
        int r = 64, g = 32, b = 16;

        PLAYER_ICON(2, 0);
        PLAYER_ICON(0x24, flags & 0x800 ? 80 : 48);
        PLAYER_ICON(1, 16);
        PLAYER_ICON(0x18, flags & 0x800 ? 64 : 32);

        p = (u_long *)spr;
        p[1] = ((r >> 1) | ((g >> 1) << 8) | ((b >> 1) << 16)) | 0x66000000;
        p[3] = 0x4C3C0800;
        p[4] = (13 << 16) | 68;
        spr->x0 = baseX;
        spr->y0 = baseY;
        LINK_PLAYER(spr, 4);
        p += 5;
        p = setPlayerPage(ot, p, 31);
        return setPlayerPage(ot, p, 95);
    }
}

#undef PLAYER_ICON
#undef LINK_PLAYER
#undef PLAYER_Y
