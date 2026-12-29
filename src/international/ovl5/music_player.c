#include "common.h"
#include "structs.h"
#include "ace3/scenes.h"
#include "psyq/libgpu.h"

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

/* The player waits for step 9 in the resident stage scene. */
extern int playerSceneStep;
extern PlayerState *player;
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
extern u_long *drawMusicPlayer(u_long *, u_long *);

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
    return gameDisplayState->f3A0 | 0x60000000;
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
    gameDisplayState->f14 = drawMusicPlayer(gameDisplayState->frameOrderingTable, gameDisplayState->f14);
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
