"""Run matched boot, camera and mission code on the host with Clang and synthetic state."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


def definition(source, signature):
    # These functions and tables close with a brace at the start of a line.
    start = source.index(signature)
    end = source.index("\n}", start) + 2
    return source[start:end] + (";" if source.startswith(";", end) else "")


def run_c(*parts, flags=(), display=True):
    headers = """
#include <assert.h>
#include "types.h"
"""
    if display:
        headers += """
#include "ace3/structs.h"
static GameDisplayState context, *gameDisplayState = &context;
"""
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "check"
        subprocess.run(
            ["clang", "-std=c99", "-O2", "-Wall", "-Werror", *flags,
             "-fsanitize=undefined", "-fno-sanitize-recover=undefined",
             "-I", ROOT / "include", "-x", "c", "-", "-o", exe],
            input="\n".join((headers, *parts)), text=True, check=True,
        )
        subprocess.run([exe], cwd=tmp, check=True, timeout=10)


class RuntimeTests(unittest.TestCase):
    def test_replay_pose_slots(self):
        src = (ROOT / "src/ace3/replay_camera.c").read_text()
        run_c("""
#include "ace3/structs.h"
static StageScene scene, *stageScene = &scene;
""", definition(src, "void setReplayPlayerPoseAndDelta("),
              definition(src, "void setReplayTarget("), """
int main(void) {
    StageCamera camera = {0};
    T_796B8 player = {.positionX = 1, .positionY = 2, .positionZ = 3,
                      .angleX = 0xffff, .angleY = 4, .angleZ = 5};
    T_796B8 target = {.positionX = -1, .positionY = -2, .positionZ = -3,
                      .angleX = 6, .angleY = 0x8000, .angleZ = 7};
    T2_796B8 motion = {8, 9, 10};
    T2_796B8 other = {11, 12, 13};
    scene.activeCamera = &camera;
    setReplayPlayerPoseAndDelta(&player, &motion);
    setReplayTarget(&target, &other, 2);
    assert(camera.replayPlayerX == 1 && camera.replayPlayerY == 2 && camera.replayPlayerZ == 3);
    assert(camera.replayPlayerAngleX == -1 && camera.replayPlayerAngleY == 4 && camera.replayPlayerAngleZ == 5);
    assert(camera.replayPlayerDeltaX == 8 && camera.replayPlayerDeltaY == 9 && camera.replayPlayerDeltaZ == 10);
    assert(camera.replayTargetX == -1 && camera.replayTargetY == -2 && camera.replayTargetZ == -3);
    assert(camera.replayTargetAngleX == 6 && camera.replayTargetAngleY == -32768 && camera.replayTargetAngleZ == 7);
    assert(camera.replayTargetDeltaX == 11 && camera.replayTargetDeltaY == 12 && camera.replayTargetDeltaZ == 13);
    assert(camera.replayTargetMode == 2 && camera.restartReplayShot == 1);
    camera.restartReplayShot = 0;
    setReplayTarget(&player, &motion, 1);
    assert(camera.replayTargetMode == 1 && !camera.restartReplayShot);
    setReplayTarget(0, 0, 0);
    assert(!camera.replayTargetMode && camera.replayTargetDeltaY == 9);
    return 0;
}
""", display=False)

    def test_target_range_selection(self):
        src = (ROOT / "src/ace3/target_selection.c").read_text()
        # Supply explicit limits. The PSX guidance and radio callers leave
        # those words untouched and a host cannot assume their contents.
        for region in ("JPN1", "JPN", "USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#include "ace3/structs.h"
static ObjectViewState objectViewState;
static SharedHudState sharedHudState;
static SceneObject target, *sceneObjectSlots[] = {&target};
static u32 objectSlotFlags[1];
static void updatePlayerTargetSelection(void) {}
static void updateApproachWarning(void) {}
static s32 updateCameraTargetSlot(void) { return 3; }
static s32 getLockedTargetSlot(void) { return 5; }
""", definition(src, "s32 shouldUseAlternateWeapon(void)"),
                      definition(src, "void updatePlayerTargeting("), """
static void check(s32 expected) {
    TargetingFrame io = {7, 12, (s32)0x800A9F58, 0x1010, -1, -1};

    updatePlayerTargeting(&io);
    assert(objectViewState.targetAngleLimit == 12);
    assert(objectViewState.targetRangeLimit == expected);
    assert(io.cameraTargetSlot == 3 && io.lockedTargetSlot == 5);
}

int main(void) {
    const s32 primary = (s32)0x800A9F58;
    sharedHudState.targetSlot = 0xFF;
    check(primary);
    sharedHudState.targetSlot = 0;
    target.objectTypeId = HUD_EXCLUDED_TYPE;
    check(primary);
    target.objectTypeId = 0;
    objectSlotFlags[0] = 0x400;
    check(primary);
    objectSlotFlags[0] = 0;
    check(0x1010);
}
""", flags=("-DREGION_" + region,), display=False)

    def test_menu_trail_speed_and_edges(self):
        src = (ROOT / "src/ovl2/menu_effects.c").read_text()
        path = definition(src, "void advanceMenuTrailPath(")
        speed = path[path.index("#ifdef REGION_INTERNATIONAL"):path.index("    if (a->pathSteps != 0)")]
        reset = definition(src, "void resetMenuTrailAtViewEdge(")
        for region in ("USA", "EUR", "JPN1"):
            with self.subTest(region=region):
                run_c("""
#include <stdlib.h>
#include "region.h"
typedef struct { int vx, vy, vz; } Point;
typedef struct {
    int effectFrame, ringState, spriteState;
    short pathIncrement, pathRemainder, pathSteps;
    Point **trailPositions, **trailAngles;
} MenuEffectState;
#define TRAIL_A ((MenuEffectState *)arg)
static int side, draws;
#define rand nextTrailRandom
static int nextTrailRandom(void) {
    int values[] = {2500, side, 511, 0, 0};
    assert(draws < 5);
    return values[draws++];
}
static void step(MenuEffectState *a) {
#ifndef REGION_INTERNATIONAL
    int t;
#endif
""", speed, "}", reset, """
int main(void) {
    Point points[15], angles[15], *pos[] = {points}, *rot[] = {angles};
    MenuEffectState a = {.effectFrame = 256, .trailPositions = pos, .trailAngles = rot};
    for (int r = 0; r < 4; r++) {
        for (int s = 0; s < 4; s++) {
            int increment = 128;
#ifdef REGION_INTERNATIONAL
            if (r == 1 || r == 3) increment = 512;
#endif
#ifdef REGION_USA
            if (s == 3) increment = 512;
#endif
            a.ringState = r;
            a.spriteState = s;
            a.pathRemainder = 389;
            step(&a);
            assert(a.pathIncrement == increment);
            assert(a.pathSteps == (389 + increment) / 390);
            assert(a.pathRemainder == (389 + increment) % 390);
        }
    }
    for (side = 0; side < 2; side++) {
        draws = 0;
        resetMenuTrailAtViewEdge(0, &a);
        assert(draws == 5);
        for (int i = 0; i < 15; i++) {
            assert(points[i].vx == (side ? -1600 : 1600));
#ifdef REGION_INTERNATIONAL
            assert(points[i].vy == 2550);
#else
            assert(points[i].vy == -2090);
#endif
            assert(points[i].vz == 2500);
        }
    }
    return 0;
}
""", flags=("-DREGION_" + region,), display=False)

    def test_international_boot_transfer(self):
        src = (ROOT / "src/boot_menu.c").read_text()
        layouts = src[src.index("typedef struct"):src.index("/* Check target offsets")]
        entry = definition(src, "int main(void)").replace("int main(void)", "int boot(void)")
        run_c("""
#include "region.h"
#include "boot.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
""", layouts, """
static BootState bootState;
static CdlFILE bootFile;
static unsigned bootReadState;
static u_long bootHeaderBuffer[512];
const BootPath bootExecutablePath = {"test"};
static int seeks, reads, polls, updates, displays, stopped, phase;
#define ResetCallback() ((void)0)
#define CdInit() 1
#define VSync(n) ((void)0)
#define initBootDisplayAndAudio(buffers, state) assert(reads == 3)
#define clearBootTasks() ((void)0)
#define initBootItem(p, i) ((p)->sprite.w = 10)
#define initBootBanner(p) ((void)0)
#define initBootPalette(p) ((void)0)
#define initBootBar(p) ((void)0)
#define initBootFade(p) ((void)0)
#define addBootTask(...) ((void)0)
#define advanceBootStripeState() 0
#define SsUtKeyOnV(i, ...) (i)
#define SsUtKeyOffV(i) assert((i) == stopped++)
#define ClearOTagR(p, n) ((void)0)
#define runBootDraws() ((void)0)
#define DrawSync(n) ((void)0)
#define PutDispEnv(p) ((void)0)
#define PutDrawEnv(p) ((void)0)
#define DrawOTag(p) do { assert(bootState.frame % 5 != 4); displays++; } while (0)
#define finishBootDisplay() assert(phase++ == 0 && stopped == 3)
#define shutdownBootDevices(s) assert(phase++ == 1)
#define startPsyExecutable(p) assert(phase++ == 2 && (p) == (u32 *)0x80010000)
#define runBootFallback(path) (phase == 3 ? 42 : 0)
CdlFILE *CdSearchFile(CdlFILE *file, char *path) {
    assert(*path == 't');
    file->pos.sector = 7;
    file->size = 4097;
    return file;
}
int CdControlB(u_char command, u_char *arg, u_char *out) {
    if (command == 14) {
        assert(*arg == 128);
    } else {
        assert(command == 2 && ((CdlLOC *)arg)->sector == 7);
        seeks++;
    }
    return 1;
}
int CdRead(int n, u_long *dest, int mode) {
    assert(mode == 128 && ++reads == seeks);
    if (reads <= 2) {
        assert(n == 1 && dest == bootHeaderBuffer);
        bootHeaderBuffer[2] = 0x80010000;
    } else {
        assert(n == 3 && dest == (u_long *)0x80010000);
    }
    return 1;
}
int CdReadSync(int mode, u_char *out) {
    int results[] = {-1, 1, 0, -1, 0};
    assert(mode == 1 && !out && polls < 5);
    return results[polls++];
}
void runBootUpdates(void) {
    assert(bootState.frame == updates && updates < 120);
    if (++updates == 118)
        bootState.fadeComplete = 1;
}
""", entry, """
int main(void) {
    assert(boot() == 42 && reads == 4 && polls == 5);
    assert(updates == 118 && displays == 95);
    return 0;
}
""", flags=("-DREGION_USA", "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast"),
              display=False)

    def test_international_music_player(self):
        src = (ROOT / "src/international/ovl5/music_player.c").read_text()
        run_c(src[src.index("typedef struct"):src.index("} PlayerState;") + len("} PlayerState;")], """
static PlayerState state, *player = &state;
static int playerSceneStep, result, status, ticks, stream, queued, resets, paused;
static int playerRequests[39][3];
static int handler(void) { return result; }
static int (*stageSceneHandlers[18])(void) = {handler, handler};
static int syncStreamQueue(int check) { return status; }
static int getActiveStreamId(void) { return stream; }
static int getCdStreamTicks(void) { return ticks; }
static int getCdRequestFlags(void) { return paused ? 0x40000000 : 0; }
static int getDiscStatus(void) { return 1; }
static void requestStreamReset(int a, int b) { resets++; }
static void requestStreamMode(int mode) { paused = mode; }
static void enqueueStreamTrackList(int *list, int count, int cb) {
    assert(count == 1 && cb == 0 && list == playerRequests[state.selected]);
    queued++;
}
static u_long *drawMusicPlayer(u_long *ot, u_long *packet) { return packet; }
""", definition(src, "int stepPlayerStage("), definition(src, "int stepMusicPlayer(void)\n{"), """
int main(void) {
    result = 0x04000000;
    assert(!stepPlayerStage() && playerSceneStep == 1);
    result = 0x50000009;
    assert(stepPlayerStage() && playerSceneStep == 9 && (context.flags & 8));
    context.input.pressedOrRepeat = 4;
    assert(!stepMusicPlayer() && state.playing == 38 && queued == 1);
    status = 1;
    ticks = 30;
    assert(!stepMusicPlayer() && state.playing == 38 && resets == 1);
    ticks = 29;
    assert(!stepMusicPlayer() && state.playing == 37 && resets == 2);
    context.input.pressedOrRepeat = 0;
    context.input.pressed = 16;
    assert(!stepMusicPlayer() && paused);
    assert(!stepMusicPlayer() && !paused);
    context.input.pressed = 32;
    assert(!stepMusicPlayer() && !state.exitTicks && resets == 3);
    assert(!stepMusicPlayer() && state.exitTicks == 19);
    context.input.pressed = 0;
    for (int i = 0; i < 18; i++)
        assert(!stepMusicPlayer());
    assert(stepMusicPlayer() && state.exitTicks == 0);
    return 0;
}
""")

    def test_international_music_display(self):
        src = (ROOT / "src/international/ovl5/music_player.c").read_text()
        for region, fps, y in (("USA", 60, 213), ("EUR", 50, 237)):
            with self.subTest(region=region):
                run_c("""
#include <string.h>
#define u_long u32
#include "ace3/structs.h"
static GameDisplayState context, *gameDisplayState = &context;
""", src[src.index("typedef struct"):src.index("} PlayerState;") + len("} PlayerState;")], """
static PlayerState state, *player = &state;
static char *playerStatus[4], playerNoNumber[1], playerNoTime[1], playerSeparator[1];
static u8 title[1];
static const u8 *playerNames[40] = {[39] = title};
static int digits[3], count;
static int playGameSample(int id) { assert(0); return 0; }
static int queueText(int x, int y, char *label) { assert(y == ROW); return x + 6; }
static int queueDecimal(int x, int y, int value, int fmt) {
    assert(y == ROW && fmt == 0x102 && count < 3);
    digits[count++] = value;
    return x + 12;
}
static u32 *drawLocalizedGlyphs(u32 *ot, u32 *p, int x, int y, int color, const u8 *label) {
    assert(label == title);
    return p;
}
static int measureLocalizedPrompt(const u8 *label) { assert(label == title); return 17; }
""", src[src.index("u_long *setPlayerPage("):], """
int main(void) {
    u32 ot = 0, packets[64] = {0};
    state.mode = 2;
    state.selected = 38;
    state.ticks = 3600 * FPS - 1;
    drawMusicPlayer(&ot, packets);
    assert(count == 3 && digits[0] == 39 && digits[1] == 59 && digits[2] == 59);
    state.ticks++;
    count = 0;
    drawMusicPlayer(&ot, packets);
    assert(count == 3 && digits[1] == 0 && digits[2] == 0);
    return 0;
}
""", flags=("-DREGION_" + region, f"-DFPS={fps}", f"-DROW={y}",
            "-Wno-pointer-to-int-cast", "-fno-strict-aliasing"), display=False)

    def test_international_console_pages(self):
        src = (ROOT / "src/international/ovl4/console_pages.c").read_text()
        run_c("""
#include "ovl4/structs.h"
#include <string.h>
static ConsolePosition consolePositions[10];
static int page, errors, reads, closes, uploads;
static char consolePagePath[1], consoleOpenError[1];
#define sprintf testPath
#define printf testError
static void testPath(char *file, char *fmt, int bg, int i) {
    assert(fmt == consolePagePath && bg == 24 && i == page + 1 && i <= 9);
    file[0] = page = i;
}
static int open(char *file, int flags) {
    assert(file[0] == page && flags == 1);
    return page == 3 ? -1 : page;
}
static void testError(char *fmt, char *file) {
    assert(fmt == consoleOpenError && file[0] == 3);
    errors++;
}
static void read(int fd, u32 *img, int size) {
    assert(fd == (page == 3 ? -1 : page) && size == 19744);
    reads++;
    memset(img, 0, size);
    img[2] = 12 + page * 4;
}
static void close(int fd) {
    assert(fd == (page == 3 ? -1 : page) && reads == page);
    closes++;
}
static void uploadTim(u32 *img) {
    assert(closes == page && img[3] == (511u << 16 | 704));
    assert(img[6 + page] == (u32)((page * 17 << 16) | page * 64));
    uploads++;
}
""", src[src.index("typedef struct"):src.index("extern const char consolePagePath")],
              definition(src, "void loadConsolePages("), """
int main(void) {
    for (int i = 1; i <= 9; i++) {
        consolePositions[i].x = i * 64;
        consolePositions[i].y = i * 17;
    }
    loadConsolePages(24);
    assert(uploads == 9 && errors == 1);
    return 0;
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_console_messages(self):
        source = (ROOT / "src/international/ovl4/console_messages.c").read_text()
        run_c("""
#include <stdio.h>
#include <string.h>
#include "ovl4/structs.h"
static Ovl4Context context, *gameDisplayState = &context;
static int consoleFile, consoleLine, consoleBank[8192], reads;
static char consoleLang0[1], consoleLang1[1], consoleLang2[1], consoleLang3[1], consoleLang4[1];
#define missionMessagePath "stage%d"
#define extraMessagePath "extra"
#define networkMessagePath "net"
#define titleMessagePath "title"
static char consoleFileError[] = "%s", consoleMessageCount[] = "%d/%d";
static char *expected;
static int open(char *name, int flags) {
    assert(flags == 1 && !strcmp(name, expected));
    return 7;
}
static void read(int fd, void *dest, int size) {
    assert(fd == 7 && dest == consoleBank && size == 32768);
    reads++;
}
static void close(int fd) { assert(fd == 7); }
static char *menuLanguageText(int line, int *bank) {
    assert(line == consoleLine && bank == consoleBank);
    return consoleLang0;
}
static int drawMenuText(int font, char *text, u_long *ot, int packet, int x, int y, int color) {
    assert(font == 2 && x == 8 && color == 0x808080);
    return packet + 1;
}
""", next(line for line in source.splitlines() if line.startswith("#define DRAW(")),
              definition(source, "int drawConsoleMessages("), """
int main(void) {
    context.held = 16;
    context.pressed = 4;
    assert(drawConsoleMessages(2, 5) == 8 && context.languageId == 4);
    context.pressed = 8;
    assert(drawConsoleMessages(2, 5) == 8 && context.languageId == 0);
    context.held = 0;
    consoleBank[1] = 24;
    consoleBank[6] = 3;
    context.pressed = 4;
    assert(drawConsoleMessages(2, 5) == 9 && consoleLine == 2 && reads == 0);
    context.held = 32;
    consoleFile = 1;
    expected = "title";
    assert(drawConsoleMessages(2, 5) == 8 && consoleLine == 0 && consoleFile == 33);
    expected = "net";
    drawConsoleMessages(2, 5);
    expected = "extra";
    drawConsoleMessages(2, 5);
    expected = "stage30";
    drawConsoleMessages(2, 5);
    assert(consoleFile == 30 && reads == 4);
    return 0;
}
""", display=False)

    def test_international_credits_scroll(self):
        scroll = (ROOT / "src/international/ovl3/credits_scroll.inc").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "region.h"
#include "ovl3/structs.h"
static Ovl3State state;
static int ovl3ScrollStep;
#define ovl3Display (&state)
static int calls, lastX, lastFont;
int measureCreditsText(int f, char *s) { return 57; }
u_long *drawCreditsText(int f, char *s, u_long *ot, u_long *q, int x, int y, int color)
{
    calls++;
    lastFont = f;
    lastX = x;
    return q + 1;
}
""", scroll, """
int main(void)
{
    Ovl3Records *p = &state.records;
    u_long ot = 0, packets[16] = {0};
    state.start = 1;
    p->font[0] = 1;
    p->y[0] = 42;
    p->y[1] = 500;
    p->y[2] = 600;
    drawScrollingPictures(p, &ot, packets);
#ifdef REGION_USA
    assert(CREDIT_ROWS == 194 && calls == 1 && p->y[0] == 42);
    assert(lastX == 64 && lastFont == 21);
#else
    assert(CREDIT_ROWS == 197 && calls == 2 && p->y[0] == 40);
    assert(lastX == 48 && lastFont == 21);
#endif
    p->elapsed = 1;
    drawScrollingPictures(p, &ot, packets);
    assert(p->y[0] == 40);
    for (int i = 0; i < CREDIT_CENTER; i++)
        p->y[i] = -300;
    p->y[CREDIT_CENTER] = 200;
    p->y[CREDIT_CENTER + 1] = 700;
    calls = 0;
    assert(drawScrollingPictures(p, &ot, packets) == packets + 1);
    assert(calls == 1 && lastX == 132 && lastFont == CREDIT_FONT);
    assert(p->firstPicture == CREDIT_CENTER && p->lastPicture == CREDIT_CENTER);
    p->font[CREDIT_CENTER] = 5;
    assert(drawScrollingPictures(p, &ot, packets) == packets + 7);
    assert(packets[4] == (32 << 16 | 128) && packets[6] == 0xE100023E);
}
""", flags=("-DREGION_" + tag, "-Wno-pointer-to-int-cast"), display=False)

    def test_international_title_transitions(self):
        folder = ROOT / "src/international/ovl1"
        frame = (folder / "title_frame.c").read_text()
        main = (folder / "title_main.c").read_text()
        card = (folder / "title_card.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_card.h"
#define DISPLAY gameDisplayState
#ifdef REGION_USA
#undef MENU_RECORDS
static MenuRecords titleRecords;
#define MENU_RECORDS (&titleRecords)
#endif
typedef int (*TitleStep)(void);
static struct { short page, step, previous, selection, choice; } state, *titleFrame = &state;
static struct { int step, frame, ticks; } screen, *titleScreen = &screen;
static int result, sample;
static int action(void) { return result; }
static int playGameSample(int id) { sample = id; return 0; }
static TitleStep steps[] = {action};
static TitleStep *titlePages[9];
static int account;
static void unpackMenuSaveAccount(void) { account++; }
""", frame[frame.index("u8 titleNextPage"):frame.index("int stepTitlePage")],
                      definition(frame, "int stepTitlePage("), definition(main, "int waitTitleStart("),
                      definition(card, "int restoreTitleAccount("), """
int main(void) {
    for (int i = 0; i < 9; i++)
        titlePages[i] = steps;
    result = 0x100;
    assert(!stepTitlePage());
#ifdef REGION_USA
    assert(state.page == 2 && restoreTitleAccount() == 16);
#else
    assert(state.page == 1 && restoreTitleAccount() == 1);
#endif
    assert(account == 1);
    state.page = 0;
    context.menuModeFlags = 1;
    assert(!stepTitlePage() && state.page == 2);
#ifdef REGION_USA
    titleRecords.flags = 4;
    context.input.held = 0x340;
    assert(waitTitleStart() == 2 && context.menuStreamIndex == 3);
    context.input.held = 0;
#endif
    screen.ticks = 0;
    assert(!waitTitleStart() && screen.ticks == -1);
    assert(waitTitleStart() == 2);
    context.input.pressed = 0x40;
    assert(waitTitleStart() == 4 && sample == 88);
    state.page = 3;
    state.selection = 1;
    assert(!stepTitlePage() && state.page == 5);
    state.choice = 6;
    assert(!stepTitlePage() && state.page == 7);
    result = 0x200;
    assert(!stepTitlePage() && state.page == 5);
    result = 0x100;
    state.choice = 7;
    assert(!stepTitlePage() && state.page == 6 && (context.menuModeFlags & 16));
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_aux_image_scroll(self):
        src = (ROOT / "src/international/aux/display.c").read_text()
        types = src[src.index("typedef struct {"):src.index("extern u_long auxTim")]
        draw = definition(src, "AuxTile *drawAuxImage(u_long *ot,")
        run_c("""
/* PSX packet tags occupy one 32-bit word. */
#define u_long u32
#include "psyq/libgpu.h"
#undef addPrim
static void *links[12];
static u_long head;
static int count;
#define addPrim(ot, p) do { assert(ot == &head && count < 12); links[count++] = (p); } while (0)
""", types, draw, """
int main(void) {
    AuxTile tiles[6] = {0};
    assert(auxY == 550 && auxClear.w == 1024 && auxClear.h == 512);
    for (int frame = 1; frame <= 257; frame++) {
        count = 0;
        assert(drawAuxImage(&head, tiles) == tiles + 6);
        assert(count == 12 && auxY == (frame < 255 ? 550 - frame * 2 : 40));
        for (int i = 0; i < 6; i++) {
            SPRT *s = &tiles[i].sprite;
            assert(links[2 * i] == s && links[2 * i + 1] == &tiles[i].page);
            assert(s->x0 == (i % 3) * 256 && s->y0 == (i / 3) * 256 + auxY);
            assert(s->w == (i % 3 == 2 ? 128 : 256));
            assert(s->h == (i == 3 || i == 4 ? 224 : 256));
            assert(s->clut == 0x7868 && s->code == 0x64);
            assert(tiles[i].page.code[0] == 0xE100000Au + 16 * (i / 3) + i % 3);
        }
    }
}
""", display=False)

    def test_international_prompts_and_alignment(self):
        src = (ROOT / "src/ace3/pause_menu.c").read_text()
        start = src.index("typedef struct {\n    s16 clut;")
        end = src.index("int measureLocalizedPrompt(", start)
        for region in ("USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#include <stdint.h>
#define u_long u32
#include "ace3/structs.h"
static GameDisplayState context, *gameDisplayState = &context;
static const u8 *rows[] = {(const u8 *)"A", (const u8 *)"A B"};
const u8 **promptTranslations[] = {0, rows};
""", src[start:end], definition(src, "int measureLocalizedPrompt(const u8 *text)"),
                      definition(src, "u_long *drawLocalizedPrompt(u_long *ot,"), """
PromptGlyph promptGlyphs[96];
int main(void) {
    _Static_assert(sizeof(PromptGlyph) == 8, "glyph stride");
    promptGlyphs['A' - ' '] = (PromptGlyph){-2, 0x4321, 5, 10, -3};
    promptGlyphs['B' - ' '].width = 8;
    for (int lang = 0; lang < 2; ++lang) {
        context.languageId = lang;
        int w = lang ? 19 : 5;
        assert(measureLocalizedPrompt(rows[lang]) == w);
        for (int align = 0; align < 3; ++align) {
            SPRT glyph[2] = {0};
            u32 ot = 0x1234;
            int x = 160 - (align == 1 ? w / 2 : align == 2 ? w : 0);
            u32 *end = drawLocalizedPrompt(&ot, (u32 *)glyph, 160, 60, 17, align, 1);
            assert(end == (u32 *)(glyph + 1 + lang));
            assert(ot == ((uintptr_t)&glyph[lang] & 0xFFFFFF));
            assert(glyph[0].tag == 0x04001234 && glyph[0].code == 0x66 && glyph[0].r0 == 17);
            assert(glyph[0].x0 == x && glyph[0].y0 == 57 && glyph[0].clut == 0xFFFE);
            assert(glyph[0].w == 5 && glyph[0].h == 10 && glyph[0].u0 == 0x21 && glyph[0].v0 == 0x43);
            if (lang)
                assert(glyph[1].x0 == x + 11 && glyph[1].w == 8);
        }
    }
}
""", flags=(f"-DREGION_{region}", "-Wno-pointer-to-int-cast"), display=False)

    def test_international_stage_index_and_glyphs(self):
        stage = (ROOT / "src/ace3/stage_loading.c").read_text()
        text = (ROOT / "src/ace3/mission_links.c").read_text()
        for region in ("USA", "EUR"):
            run_c("static StageEntry stageEntries[16];",
                  definition(stage, "void advanceStageEntry(void)\n{"),
                  definition(text, "s32 messageGlyphIndex(u8 c)\n{"), """
int main(void) {
    for (int i = 0; i < 16; i++) {
        stageEntries[i].first = 31 - i;
        stageEntries[i].second = i + 2;
    }
    for (int i = 0; i < 256; i++) {
        context.stageCycleIndex = i;
        advanceStageEntry();
        int row = i < 16 ? i : 1;
        assert(context.stageCycleIndex == row);
        assert(context.missionSlot == 31 - row && context.stageEntryId == row + 2);
    }
    assert(messageGlyphIndex('A') == 0 && messageGlyphIndex('Z') == 25);
    assert(messageGlyphIndex(' ') == 0x80 && messageGlyphIndex('-') == 30);
    assert(messageGlyphIndex(0xC0) == 0x1F00 && messageGlyphIndex(0xD6) == 0x220E);
    assert(messageGlyphIndex('1') == -1 && messageGlyphIndex(0xFF) == -1);
}
""", flags=("-DREGION_" + region,))

    def test_effect_frame_and_panel(self):
        effects = (ROOT / "src/ace3/stage_effects.c").read_text()
        hud = (ROOT / "src/ace3/message_panel.c").read_text()
        for region in ("JPN1", "USA", "EUR"):
            run_c("""
static StageScene scene, *stageScene = &scene;
static StageEffects first, second, *stageEffects = &first, *expected;
static SceneObject player, *sceneObjectSlots[] = {&player};
static int particles, poolCalls;
#define emitSpeedBasedSurfaceTrail(...) ((void)0)
#define tryEmitPlayerSpeedTrail(...) ((void)0)
#define trySpawnZeroGravityParticle(...) (particles++)
#define updateEffectCallbacks(mask) do { assert((mask) == &first.callbackMask); stageEffects = &second; } while (0)
#define updateParticlePool(pool, n) do { \\
    if ((n) == 3) assert((void *)(pool) == (void *)&expected->pointPool); \\
    else assert((void *)(pool) == (void *)expected->particleMasks && (n) == 10); \\
    poolCalls++; \\
} while (0)
#define ageActiveBursts(p) assert((p) == &expected->burstMask)
#define stepGunEffect(p) assert((p) == &expected->gun)
#define ageLineEffectMasks(p) assert((void *)(p) == (void *)&expected->lineMasks)
#define stepTerrainStrikeEffect(p) assert((p) == &expected->strike)
static char panelPacketBase[128];
static PanelTransition panelTransition;
static u_long packets[2], otEntry;
static int prims;
#ifdef REGION_INTERNATIONAL
static u_long *drawRadioCaption(u_long *ot, u_long *p) {
    assert(ot == &otEntry && p == packets && !prims);
    return p + 1;
}
#endif
#undef addPrim
#define addPrim(ot, p) do { assert((ot) == &otEntry); (void)(p); prims++; } while (0)
""", definition(effects, "void updateStageEffects(void)\n{"),
                  definition(hud, "void linkPanelFrame(void)\n{"), """
int main(void) {
    gameDisplayState->missionSlot = 17;
    player.hitPoints = 1;
#ifdef REGION_INTERNATIONAL
    expected = &first;
#else
    expected = &second;
#endif
    updateStageEffects();
    assert(poolCalls == 2);
    scene.activeOrderingTable = &otEntry;
    scene.packetCursor = packets;
    panelTransition.state = 1;
    linkPanelFrame();
    assert(prims == 7);
#ifdef REGION_INTERNATIONAL
    assert(particles == 1 && scene.packetCursor == packets + 1);
#else
    assert(!particles && scene.packetCursor == packets);
#endif
}
""", flags=("-DREGION_" + region,))

    def test_replay_music_modes(self):
        source = (ROOT / "src/ace3/replay_events.c").read_text()
        for region in ("JPN1", "USA", "EUR"):
            run_c("""
static StageScene scene, *stageScene = &scene;
static Track mission, replayTracks[7], *missionTrackLists[] = {&mission}, *queued;
static int available;
#define clearPadEffects() ((void)0)
#define missionTrackIndex(slot) (0)
#define isDiscResourceAvailable(id) available
#define enqueueStreamTrackList(track, a, b) (queued = (track))
#define resetParticlePools() ((void)0)
#define setReplayCameraMode() ((void)0)
#define copyWordsForward(dst, src, n) ((void)off)
#define resetReplayPlayback() ((void)0)
#define scanReplayTerrainChanges(a) ((void)0)
#define requestSceneChange(a, b) ((void)0)
""", definition(source, "void beginReplayScene(void)\n{"), """
int main(void) {
    context.missionSlot = 9;
    for (int mode = 0; mode <= 3; mode++) {
        context.replayCycleMode = mode;
        for (available = 0; available < 2; available++) {
            queued = 0;
            beginReplayScene();
            Track *expected = available ? &mission : &replayTracks[4];
#ifdef REGION_INTERNATIONAL
            if (mode == 3) expected = 0;
#endif
            assert(queued == (mode ? expected : replayTracks));
        }
    }
}
""", flags=("-DREGION_" + region,))

    def test_international_composite_glyphs(self):
        src = (ROOT / "src/ace3/mission_links.c").read_text()
        run_c("""
#include "ace3/mission_tables.h"
""", src[src.index("typedef struct { u8 phase;"):src.index("} DisplayMessageState;") + len("} DisplayMessageState;")],
              """
static DisplayMessageState state, *displayMessageState = &state;
u8 messageGlyphRects[35][4] = {[0] = {0, 0, 9, 8}, [31] = {0, 0, 4, 6}};
""", definition(src, "s32 messageGlyphIndex(u8 c)\n{"),
              definition(src, "void appendMessageLine(MessageLine *line)\n{"), """
int main(void) {
    const u8 text[] = {0xC0, ' ', 'A', 0xFF, 'A', 0};
    MessageLine line = {10, 20, text};
    appendMessageLine(&line);
    assert(state.glyphCount == 3);
    assert(state.glyphs[0].glyphIndex == 31 && state.glyphs[0].x == 12 && state.glyphs[0].y == 18);
    assert(state.glyphs[1].glyphIndex == 0 && state.glyphs[1].x == 10 && state.glyphs[1].y == 20);
    assert(state.glyphs[2].glyphIndex == 0 && state.glyphs[2].x == 28);
}
""", flags=("-DREGION_EUR",), display=False)

    def test_european_mission_messages(self):
        src = (ROOT / "src/ace3/mission_links.c").read_text()
        start = src.rindex("typedef struct {", 0, src.index("} LocalizedLine;"))
        select = definition(src, "void selectDisplayMessage(")
        # Preserve host pointer width for the PSX address calculation.
        select = select.replace("(s32)messages", "(long)messages")
        run_c("""
#include <stddef.h>
#include "ace3/mission_tables.h"
""", src[src.index("typedef struct { u8 phase;"):src.index("} DisplayMessageState;") + len("} DisplayMessageState;")],
              src[start:src.index("extern MessageLine localizedMessageLines", start)], """
static DisplayMessageState state, *displayMessageState = &state;
static MissionBlock *missionBlock;
static MessageLine localizedMessageLines[2];
static int sample;
void playGameSample(int id) { sample = id; }
void appendMessageLine(MessageLine *line) {
    assert(line == &localizedMessageLines[state.glyphCount]);
    state.glyphCount++;
}
""", select, """
int main(void) {
    struct Messages {
        s32 offsets[3];
        MessageTiming timing[8];
        LocalizedMessage rows[55];
        u8 text[12];
    };
    struct Mission { MissionBlock header; struct Messages data; } m = {0};
    missionBlock = &m.header;
    missionBlock->displayMessagesOffset = offsetof(struct Mission, data);
    m.data.offsets[0] = offsetof(struct Messages, timing);
    m.data.offsets[2] = offsetof(struct Messages, rows);
    m.data.timing[7].holdTicks = 42;
    m.data.timing[7].clutOffset = 9;
    m.data.rows[7] = (LocalizedMessage){2, {{11, 20, 3}, {90, 21, 8}}};
    context.languageId = 1;
    selectDisplayMessage(0xFF);
    assert(!state.messageId);
    selectDisplayMessage(7);
    assert(state.holdTicks == 42 && state.clutOffset == 9 && sample == 0x67);
    assert(state.glyphCount == 2 && state.glyphs[1].phase == 2);
    assert(localizedMessageLines[0].x == 11 && localizedMessageLines[0].text == m.data.text + 3);
    assert(localizedMessageLines[1].y == 21 && localizedMessageLines[1].text == m.data.text + 8);
    sample = 0;
    selectDisplayMessage(7);
    assert(!sample);
    selectDisplayMessage(6);
    assert(sample == 0x66 && state.glyphCount == 1 && !state.glyphs[1].phase);
}
""", flags=("-DREGION_EUR",))

    def test_international_caption_packets(self):
        src = (ROOT / "src/ace3/mission_hud.c").read_text()
        start = src.index('#include "ace3/caption_types.h"')
        # Keep packet words at 32 bits and use the host width for the glyph table address.
        emit = definition(src, "u_long *emitCaptionText(").replace("(u_long)table", "(uintptr_t)table")
        run_c("""
#include <stdint.h>
#define u_long u32
#include "psyq/libgpu.h"
#undef setaddr
#define setaddr(p, a) (((P_TAG *)(p))->addr = (unsigned int)(uintptr_t)(a))
""", src[start:src.index("u_long *emitCaptionText(", start)], """
CaptionStyle captionStyle;
u8 captionGlyphs[35][4] = {{0, 0, 5, 10}, [33] = {8, 9, 7, 254}, [34] = {4, 2, 6, 1}};
""", emit, r"""
int main(void) {
    u_long ot = 0x1234, packets[12] = {0};
    SPRT *glyphs = (SPRT *)packets;
    DR_TPAGE *page = (DR_TPAGE *)(glyphs + 2);
    initCaptionStyle();
    setCaptionPosition(2, 30);
    assert(emitCaptionText(&ot, packets, (u8 *)" \t\n") == packets && ot == 0x1234);
    assert(emitCaptionText(&ot, packets, (u8 *)"\tA\n B") == packets + 12);
    assert(glyphs[0].x0 == 20 && glyphs[0].y0 == 28 && glyphs[0].w == 7);
    assert(glyphs[1].x0 == 7 && glyphs[1].y0 == 41 && glyphs[1].h == 10);
    assert(glyphs[0].code == 0x66 && glyphs[1].clut == 0x1E16);
    assert(getaddr(glyphs) == 0x1234 && getaddr(glyphs + 1) == ((uintptr_t)glyphs & 0xFFFFFF));
    assert(getaddr(page) == ((uintptr_t)(glyphs + 1) & 0xFFFFFF));
    assert((ot & 0xFFFFFF) == ((uintptr_t)page & 0xFFFFFF) && page->code[0] == 0xE100023A);
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_radio_and_rank_branches(self):
        src = (ROOT / "src/ace3/mission_runtime.c").read_text()
        style = (ROOT / "src/ace3/mission_hud.c").read_text()
        start = style.index('#include "ace3/caption_types.h"')
        radio = src.index('#include "ace3/caption_types.h"')
        run_c(style[start:style.index("extern u8 captionGlyphs", start)], """
CaptionStyle captionStyle;
static int rank;
static u8 *branch;
s32 calculateMissionRank(void) { return rank; }
u8 *runMissionScript(u8 *p) { return branch = p; }
u_long *emitCaptionText(u_long *ot, u_long *p, u8 *text);
""", definition(src, "u8 *runMissionRankSetBranch(u8 *p)"),
              definition(src, "u8 *runMissionMenuFlagBranch(u8 *p)"),
              src[radio:src.index("void initRadioCueQueue(", radio)],
              definition(src, "void selectRadioCaption("),
              definition(src, "int advanceRadioCaption("),
              definition(src, "u_long *drawRadioCaption("),
              definition(src, "int isRadioCaptionActive("), """
static RadioCueQueue queue, *radioCueQueue = &queue;
static StageScene scene, *stageScene = &scene;
static int radioCueState, panel, opens, closes;
void requestPanelOpen(void) { opens++; }
void requestPanelClose(void) { closes++; }
int getPanelTransitionState(void) { return panel; }
void hidePanelPortrait(int mode) { assert(mode == 1); }
""", definition(src[src.index("#else\nvoid updateRadioCueQueue"):], "void updateRadioCueQueue(void)\n{"), """
u_long *emitCaptionText(u_long *ot, u_long *p, u8 *text) {
    assert(text == captionText + 7 && captionStyle.x == 132 && captionStyle.y == 18);
    assert(!captionStyle.r && captionStyle.g == 115 && !captionStyle.b);
    return p + 1;
}
int main(void) {
    u8 code[8] = {7, 4};
    u_long buf[2];
    u8 text[16];
    CaptionRange ranges[] = {{1, 2}};
    CaptionStep steps[] = {{0, 0}, {3, 4}, {7, 6}};
    for (int i = 1; i <= 34; ++i) context.missionRanks[i] = 1 + (i & 1);
    rank = 2;
    assert(runMissionRankSetBranch(code) == code + 7 && branch == code + 2);
    rank = 3;
    assert(runMissionRankSetBranch(code) == code + 7 && branch == code + 5);
    rank = 1;
    context.missionRanks[34] = 0;
    assert(runMissionRankSetBranch(code) == code + 7 && branch == code + 5);
    assert(runMissionMenuFlagBranch(code) == code + 7 && branch == code + 5);
    context.menuModeFlags = 0x10;
    assert(runMissionMenuFlagBranch(code) == code + 7 && branch == code + 2);
    initCaptionStyle();
    assert(captionStyle.r == 131 && !captionStyle.x && !captionStyle.y);
    selectRadioCaption(-1);
    assert(!isRadioCaptionActive() && drawRadioCaption(buf, buf) == buf);
    captionRanges = ranges;
    captionSteps = steps;
    captionText = text;
    captionElapsed = 9;
    captionIndex = 4;
    selectRadioCaption(0);
    assert(isRadioCaptionActive() && !captionIndex && !captionElapsed);
    for (int i = 0; i < 4; i++) advanceRadioCaption();
    assert(captionIndex == 0 && captionElapsed == 4);
    advanceRadioCaption();
    assert(captionIndex == 1 && !captionElapsed);
    assert(drawRadioCaption(buf, buf) == buf + 1 && captionStep == 2);
    for (int i = 0; i < 7; i++) advanceRadioCaption();
    assert(!isRadioCaptionActive() && !captionIndex && !captionStep);
    assert(drawRadioCaption(buf, buf) == buf);

    context.inputPanelEnabled = 1;
    scene.sceneState = 4;
    queue.activeCue = queue.queuedCue[1] = queue.queuedCue[2] = queue.queuedCue[3] = 0xFF;
    queue.delay[0] = 1;
    context.flags = 0x20000000;
    updateRadioCueQueue();
    assert(!queue.elapsed[0] && closes);
    context.flags = 0;
    updateRadioCueQueue();
    assert(queue.elapsed[0] == 1 && radioCueState == RADIO_IDLE);
    updateRadioCueQueue();
    assert(opens && radioCueState == RADIO_WAIT_PANEL && queue.queuedCue[0] == 0);
    panel = 2;
    updateRadioCueQueue();
    assert(radioCueState == RADIO_STREAM && queue.queuedCue[0] == 0xFF);
    assert(queue.activeCue == 0 && context.flags == 0x10000000 && captionElapsed == 1);
    for (int i = 0; i < 11; ++i) updateRadioCueQueue();
    assert(radioCueState == RADIO_IDLE && queue.activeCue == 0xFF && !context.flags);
}
""", flags=("-DREGION_USA",))

    def test_international_voice_masks(self):
        src = (ROOT / "src/libsnd_vm_f.c").read_text()
        start = src.index("#ifdef REGION_INTERNATIONAL", src.index("    SpuSetKey(1,"))
        stop = src.index("    pendingKeyOffLow = 0;", start)
        run_c("""
#include "vab.h"
s8 voiceLimit;
u16 voiceReverbLow, voiceReverbHigh, pendingNoiseLow, pendingNoiseHigh;
u32 reverb, noise;
u32 SpuGetReverbVoice(void) { return reverb; }
u32 SpuGetNoiseVoice(void) { return noise; }
void SpuSetReverbVoice(int mode, u32 mask) { assert(mode == 8); reverb = mask; }
void SpuSetNoiseVoice(int mode, u32 mask) { assert(mode == 8); noise = mask; }
static void flushMasks(void) {
    int mask;
    u32 bits, preserve;
""", src[start:stop], """
}
int main(void) {
    voiceReverbHigh = 0x55;
    voiceReverbLow = 0x5555;
    pendingNoiseHigh = 0xAA;
    pendingNoiseLow = 0xAAAA;
    for (voiceLimit = 0; voiceLimit <= SOUND_VOICES; voiceLimit++) {
        reverb = 0xAAAAAA;
        noise = 0x555555;
        flushMasks();
        for (int i = 0; i < SOUND_VOICES; i++) {
            int changed = i < voiceLimit;
            assert(((reverb >> i) & 1) == ((i & 1) ^ changed));
            assert(((noise >> i) & 1) == ((i & 1) ^ !changed));
        }
    }
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_pitch_and_bank_close(self):
        src = ROOT / "src"
        pitch = definition((src / "libsnd_vm_n2p.c").read_text(), "u16 note2pitch(void)")
        close = definition((src / "libsnd_vs_vab.c").read_text(), "void SsVabClose(short vab)")
        run_c("""
#include "vab.h"
VmState bootVoiceState;
u8 vabState[VAB_SLOTS];
u32 vabSpuAddress[VAB_SLOTS];
u16 vabCount;
int busy, releases;
int _spu_getInTransfer(void) { return busy; }
void _spu_setInTransfer(int value) { busy = value; }
void SpuFree(unsigned int addr) { assert(addr == 0x1200); releases++; }
u16 SsPitchFromNote(short note, short fine, u8 center, u8 shift) {
    assert(note == 62 && fine == 0 && center == 60);
    return shift;
}
""", pitch, close, """
int main(void) {
    bootVoiceState.center = 60;
    bootVoiceState.note = 62;
    for (int i = 0; i <= 255; i++) {
        bootVoiceState.shift = (s8)i;
        assert(note2pitch() == (i < 128 ? i : 127));
    }
    vabCount = 2;
    busy = 1;
    vabState[0] = 3;
    SsVabClose(0);
    SsVabClose(-1);
    SsVabClose(VAB_SLOTS);
    assert(busy && vabCount == 2 && !releases);
    vabState[1] = VAB_PENDING;
    vabState[2] = VAB_READY;
    vabSpuAddress[1] = vabSpuAddress[2] = 0x1200;
    SsVabClose(1);
    assert(!busy && vabCount == 1 && vabState[1] == VAB_FREE);
    SsVabClose(1);
    SsVabClose(2);
    assert(releases == 2 && !vabCount && vabState[2] == VAB_FREE);
}
""", flags=("-DREGION_EUR",), display=False)

    def test_sound_voice_layout_and_register_masks(self):
        layout = """
#include <stddef.h>
#include "vab.h"

int main(void) {
    assert(offsetof(SoundVoice, envelopeLevel) == 6);
    assert(offsetof(SoundVoice, f34) == 52);
    assert(sizeof(soundVoices) == 24 * EXPECTED_STRIDE);
    assert(sizeof(voiceRegisters) == 24 * 16);
#ifdef REGION_INTERNATIONAL
    assert(offsetof(SoundVoice, f36) == 54);
#endif
    return 0;
}
"""
        for release, stride in (("JPN1", 54), ("JPN", 54), ("USA", 56), ("EUR", 56)):
            with self.subTest(release=release):
                run_c(layout, flags=("-DREGION_" + release, f"-DEXPECTED_STRIDE={stride}"),
                      display=False)

        helpers = """
static volatile unsigned short registers[0xCE];
volatile unsigned short *spuRegs = registers;
"""
        sources = ROOT / "src/international"
        functions = [definition((sources / f"libspu_s_{unit}.c").read_text(),
                                f"unsigned long {name}(")
                     for unit, name in (("gav", "_SpuGetAnyVoice"),
                                        ("gnv", "SpuGetNoiseVoice"),
                                        ("grv", "SpuGetReverbVoice"))]
        check = """
int main(void) {
    registers[0xCA] = 0x8001;
    registers[0xCB] = 0xFF80;
    registers[0xCC] = 0x4210;
    registers[0xCD] = 0xAA01;
    assert(SpuGetNoiseVoice() == 0x808001);
    assert(SpuGetReverbVoice() == 0x014210);
    registers[0xCA] = 0;
    registers[0xCB] = 0xFF00;
    assert(SpuGetNoiseVoice() == 0);
    return 0;
}
"""
        for release in ("USA", "EUR"):
            with self.subTest(release=release):
                run_c(helpers, *functions, check, flags=("-DREGION_" + release,), display=False)

    def test_international_boot_stream(self):
        source = (ROOT / "src/international/psy.inc").read_text()
        check = """
int main(void) {
    /* Two literals, a distance-two overlapping copy, then a new group. */
    const u8 stream[] = {12, 11, 'A', 'B', 0x60, 2, 3, 'C', 0};
    const u8 expected[] = "ABABABABC";
    const u32 words[] = {0xFFFFFFFF, 4, 7};
    u8 out[sizeof(expected)] = {0};
    assert(decodePsyStream(stream, out) == out + sizeof(expected) - 1);
    for (int i = 0; i < sizeof(expected); i++) {
        assert(out[i] == expected[i]);
    }
    assert(sumPsyWords(words, 3) == 10);
    assert(sumPsyWords(words, 0) == 0);
    return 0;
}
"""
        run_c(definition(source, "u8 *decodePsyStream("),
              definition(source, "u32 sumPsyWords("), check, display=False)

    def test_weapon_override_and_impact_marker(self):
        source = (ROOT / "src/ace3/target_selection.c").read_text()
        hud = (ROOT / "src/ace3/target_hud.c").read_text()
        helpers = """
static SharedHudState sharedHudState;
static s32 objectSlotFlags[64], alternate;
static int shouldUseAlternateWeapon(void) { return alternate; }
static void updateTargetMarkerStates(void) {}
static void updateLockReticle(void) {}
"""
        check = """
int main(void) {
    sharedHudState.targetSlot = 3;
    sharedHudState.lockedTargetSlot = 4;
    context.missionSlot = 0x16;
    context.primaryWeaponId = 5;
    objectSlotFlags[3] = 0x100;
    updateTargetHud();
#ifdef REGION_JPN
    assert(getPlayerWeaponOverride() == 11 && !sharedHudState.showBallisticImpact);
#else
    assert(getPlayerWeaponOverride() == -1 && sharedHudState.showBallisticImpact);
#endif
    objectSlotFlags[3] |= 0x400;
    assert(getPlayerWeaponOverride() == -1);
    alternate = 1;
    context.alternateWeaponId = 1;
    updateTargetHud();
#ifdef REGION_JPN
    assert(!sharedHudState.showBallisticImpact);
#else
    assert(sharedHudState.showBallisticImpact);
#endif
    context.alternateWeaponId = 9;
    updateTargetHud();
    assert(sharedHudState.showBallisticImpact);
}
"""
        for release in ("REGION_JPN", "REGION_JPN1"):
            with self.subTest(release=release):
                run_c(helpers, definition(source, "s32 getPlayerWeaponOverride(void)\n{"),
                      definition(hud, "void updateTargetHud(void)\n{"), check,
                      flags=("-D" + release,))

    def test_stream_deadline(self):
        source = (ROOT / "src/ace3/pad_and_cd.c").read_text()
        helpers = """
#include "ace3/structs.h"
#include "psyq/libcd.h"
static CdDriveState drive, *cdDriveStatePtr = &drive;
static CdReadRequest request, *cdReadRequestPtr = &request;
static StreamChannels *streamChannelsPtr;
int CdGetSector(void *data, int words) {
    assert(words == 3);
    ((u8 *)data)[6] = 8;
    return 1;
}
int CdPosToInt(CdlLOC *pos) { return 40; }
int CdGetSector2(void *data, int words) { assert(0); }
void readStreamChunkSector(u8 *sub) { assert(0); }
void setSpuCdMixMuted(int muted) { assert(0); }
CdlCB CdReadyCallback(CdlCB cb) { assert(0); }
int CdControlF(u_char cmd, u_char *param) { assert(0); }
"""
        check = """
int main(void) {
    int tick = 9;
    drive.tick = &tick;
    request.flags = 0x400;
    for (int n = 1; n <= 151; ++n) {
        request.endSector = 40 + n;
        readStreamSector();
        assert(request.remaining == n);
        assert(request.deadlineTick == tick + 2 + n * TICKS / 150);
    }
}
"""
        for release, ticks in (("USA", 60), ("EUR", 50), ("JPN", 60), ("JPN1", 60)):
            with self.subTest(release=release):
                run_c(helpers, definition(source, "void readStreamSector("), check,
                      flags=("-DREGION_" + release, f"-DTICKS={ticks}"), display=False)

    def test_cd_resume_deadline(self):
        source = (ROOT / "src/ace3/cd_requests.c").read_text()
        timing = source[source.index("#ifdef REGION_EUR", source.index("/* The drive supplies")):
                        source.index("/* The stream request")]
        helpers = """
#include "ace3/structs.h"
static CdDriveState drive, *cdDriveStatePtr = &drive;
static CdReadRequest request, *cdReadRequestPtr = &request;
"""
        check = """
int main(void) {
    int tick = 100;
    cdDriveStatePtr->tick = &tick;
    request.deadlineTick = 17;
    assert(requestCdStreamPause(0) == -1 && request.deadlineTick == 17);
    for (int n = 0; n <= 151; ++n) {
        assert(TICK_SECTORS(n) == n * 150 / TICKS);
        request.remaining = n;
        request.flags = 0xC0000000;
        request.deadlineTick = 17;
        assert(requestCdStreamPause(1) == 1 && request.deadlineTick == 17);
        assert(requestCdStreamPause(0) == 1 && (request.flags & 0x40));
#ifdef REGION_INTERNATIONAL
        assert(request.deadlineTick == tick + 2 + n * TICKS / 150);
#else
        assert(request.deadlineTick == 17);
#endif
    }
}
"""
        for release, ticks in (("USA", 60), ("EUR", 50), ("JPN", 60), ("JPN1", 60)):
            with self.subTest(release=release):
                run_c(helpers, timing, definition(source, "int requestCdStreamPause("), check,
                      flags=("-DREGION_" + release, f"-DTICKS={ticks}"), display=False)

    def test_tracked_voice_types(self):
        source = (ROOT / "src/ace3/game_sound.c").read_text()
        tables = (ROOT / "src/ace3/tracked_voices.c").read_text().replace('#include "common.h"', '')
        helpers = """
static TrackedSlot trackedSlots[4];
static SceneObject object, *sceneObjectSlots[] = {&object};
"""
        check = """
int main(void) {
    assert(sizeof(trackedVoiceByType) == TYPE_COUNT);
    for (int i = 0; i <= TYPE_COUNT; ++i) {
        object.objectTypeId = i;
        trackedSlots[2].preset = 4;
        selectTrackedVoicePreset(2, 0);
        int idx = trackedSlots[2].preset;
        assert(idx >= 0 && idx < 5);
        assert(idx == (i < TYPE_COUNT ? trackedVoiceByType[i] : 4));
    }
#ifdef REGION_INTERNATIONAL
    assert(trackedVoiceByType[63] == 3);
#endif
#ifdef REGION_EUR
    assert(trackedVoicePresets[1].samples[0] == 101);
#else
    assert(trackedVoicePresets[1].samples[0] == 91);
#endif
}
"""
        for release, size in (("USA", 64), ("EUR", 64), ("JPN", 48), ("JPN1", 48)):
            with self.subTest(release=release):
                run_c(tables, helpers, definition(source, "void selectTrackedVoicePreset("), check,
                      flags=("-DREGION_" + release, f"-DTYPE_COUNT={size}"), display=False)

    def test_third_pad_hold_counter(self):
        source = (ROOT / "src/ace3/pad_and_cd.c").read_text()
        macros = source[source.index("#define CLEAR_PAD_INPUT"):source.index("void mapPadInput(")]
        helpers = """
static int padMotorPatterns[16];
static void scalePadAxes(short *p, unsigned char *v) { assert(0); }
static int boostPadAxisResponse(int x) { return x; }
static int softenPadAxisResponse(int x) { return x; }
static void mixPadEffects(u8 *p) {}
"""
        check = """
int main(void) {
    PadSample pad = {0};
    PadProfile profiles[5] = {0};
    AxisInput st = {0};
    profiles[0].flags = 0x10;
    profiles[0].buttons[21] = 1;
    profiles[0].buttons[22] = 2;
    pad.device = 0x41;
    pad.held = 2;
    for (int i = 1; i <= 7; ++i) {
        mapPadInput(&pad, &st, profiles);
#ifndef REGION_JPN1
        assert(st.held == (i == 7 ? 0x2000 : 0));
#else
        assert(st.held == 0x400000);
#endif
    }
    pad.held = 0;
    mapPadInput(&pad, &st, profiles);
#ifndef REGION_JPN1
    assert(st.held == 0x400000 && !st.holdC);
    st.holdA = 7;
    st.holdC = 1;
    pad.held = 1;
    mapPadInput(&pad, &st, profiles);
    assert(st.held == 0x2000 && !st.holdC);
#else
    assert(st.held == 0);
#endif
}
"""
        for release in ("REGION_JPN", "REGION_JPN1", "REGION_USA", "REGION_EUR"):
            with self.subTest(release=release):
                run_c(helpers, macros, definition(source, "void mapPadInput("),
                      check, flags=("-D" + release,))

    def test_account_confirmation(self):
        source = (ROOT / "src/ovl1/account_setup.c").read_text()
        update = definition(source, "void updateAccountNameConfirmation(")
        helpers = """
#include <string.h>
static struct { int page, pageStep; } menu, *titleMenuState = &menu;
static int resets, profiles, sample;
static char *getAccountDisplayName(int slot) { assert(slot == 0); return "AC"; }
static void resetNewAccountProgress(void) { ++resets; }
#ifdef REGION_JPN
static void resetPadProfiles(PadProfile *p) { assert(p == context.profiles); ++profiles; }
#endif
static void playGameSample(int id) { sample = id; }
"""
        check = """
int main(void) {
    context.input.flags = 0x14;
    context.input.held = 0x10;
    context.inputPanelEnabled = context.radarMapDisabled = 9;
    context.menuRecordBlock.reopenFlags = 3;
    updateAccountNameConfirmation();
    assert(!resets && !profiles && !sample);
    context.input.pressed = 0x10;
    updateAccountNameConfirmation();
    assert(!strcmp(context.playerName, "AC") && menu.page == 2);
    assert(resets == 1 && sample == 0x59 && context.menuRecordBlock.reopenFlags == 2);
#ifdef REGION_JPN
    assert(profiles == 1 && context.input.flags == 0x11);
    assert(context.inputPanelEnabled == 1 && context.radarMapDisabled == 0);
#else
    assert(!profiles && context.input.flags == 0x14);
    assert(context.inputPanelEnabled == 9 && context.radarMapDisabled == 9);
#endif
}
"""
        for release in ("REGION_JPN", "REGION_JPN1"):
            with self.subTest(release=release):
                run_c(helpers, update, check, flags=("-D" + release,))

    def test_map_intro_input(self):
        source = (ROOT / "src/ovl2/ground_map.c").read_text()
        intro = definition(source, "void stepMapIntro(")
        helpers = """
#include "ovl2/structs.h"
#ifdef REGION_JPN
static Ovl2Gs state;
#endif
static void updateGroundViewCamera(void) {}
#define OVL2_GS (&state)
#define OVL2_CX (&gameDisplayState->input)
static int menuGraphics[128];
static unsigned char groundView[0xA00];
static void resetDrawSlotOffset(int a, int b) {}
static void setMenuRamp(int a, int b, int c, int d) {}
static void setDrawSelectionByte(int slot, int value) {}
"""
        check = """
int main(void) {
    context.input.pressed = 0x10;
    menuGraphics[0x14] = 1;
#ifdef REGION_JPN
    state.mapInput = 2;
    stepMapIntro();
    assert(!groundView[0x9D4] && state.mapInput == 2);
    state.mapInput = 0;
#endif
    stepMapIntro();
    assert(groundView[0x9D4] == 1 && menuGraphics[0x69] == 0x190);
#ifdef REGION_JPN
    assert(state.mapInput == 1 && MENU_STREAM_COUNTDOWN == 600);
#else
    assert(MENU_STREAM_COUNTDOWN == 180);
#endif
}
"""
        for release in ("REGION_JPN", "REGION_JPN1"):
            with self.subTest(release=release):
                run_c(helpers, intro, check, flags=("-D" + release,))

    def test_console_name_terminator(self):
        source = (ROOT / "src/ovl4/console_script.c").read_text()
        end = source.index("} ConsoleCommand;") + len("} ConsoleCommand;")
        command = source[source.index("#define CONTEXT"):end]
        writer = definition(source, "void writeConsolePlayerNameChar(")
        helpers = """
#include "ovl4/structs.h"
#include <string.h>
static Ovl4Text state, *consoleTextState = &state;
static int samples;
static void restartGameSample(int id) { assert(id == 0x3F); ++samples; }
static void advanceConsoleLine(void) { assert(0); }
"""
        check = """
int main(void) {
    ConsoleCommand cmd = {0};
    u8 *name = (u8 *)gameDisplayState + 0x948;
    name[0] = 'A';
    name[1] = 0;
    name[2] = 'B';
    writeConsolePlayerNameChar(&cmd);
    assert(state.column == 1 && state.text.cells[0] == 'A' && samples == 1);
    cmd.index = 1;
    writeConsolePlayerNameChar(&cmd);
    assert(state.column == 1 && samples == 1);
    cmd.index = 2;
    writeConsolePlayerNameChar(&cmd);
#ifdef REGION_JPN
    assert(state.column == 1 && samples == 1);
#else
    assert(state.column == 2 && state.text.cells[1] == 'B' && samples == 2);
#endif
}
"""
        for release in ("REGION_JPN", "REGION_JPN1"):
            with self.subTest(release=release):
                run_c(helpers, command, writer, check, flags=("-D" + release,))

    def test_international_letterbox_ranges(self):
        src = (ROOT / "src/ace3/movie_effects.c").read_text()
        letterbox = definition(src, "u_long *drawLetterbox(")
        # Use full host addresses for slot arithmetic and model the two PSX partial stores.
        for region in ("USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#include <stdint.h>
#define u_long u32
#include "ace3/structs.h"
#define RANGE_SLOT(ot, depth) ((ot) + (depth))
#define LOW(p) ((uintptr_t)(p) & 0xFFFFFF)
#define linkPacketChainBlock_l(slot, first, last, tag) do { \\
    tag = *(slot); *(last) |= LOW(tag); *(slot) = LOW(first); \\
} while (0)
static StageScene scene, *stageScene = &scene;
static GameDisplayState display, *gameDisplayState = &display;
static u16 anglePairs[2048];
""", letterbox, """
int main(void) {
    s16 depths[17] = {0};
    scene.rangeThresholds = depths;
    for (int i = 1; i <= 15; i++)
        depths[i] = i + 20;
    for (int skip = 0; skip <= 1; skip++) {
        scene.flags = skip * 0x200;
        for (int page = 0; page <= 1; page++) {
            u32 ot[4096] = {0}, p[59] = {0};
            int count = skip ? 0 : 15;
            int y = page * 256;
            int bottom = RENDER_HEIGHT == 256 ? 32 : 48;
            display.displayBufferIndex = page;
            ot[1] = 0x1234;
            p[58] = 42;
            assert(drawLetterbox(ot, p, 0) == p && !ot[4095]);
            assert(drawLetterbox(ot, p, 4096) == p + 13 + 3 * count);
            assert(ot[4095] == LOW(p) && p[58] == 42);
            for (int i = 0; i <= count; i++) {
                assert(p[3*i+1] == (0xE3000000 | ((y + 32) << 10)));
                assert(p[3*i+2] == (0xE400013F | ((y + RENDER_HEIGHT - bottom - 1) << 10)));
                if (i)
                    assert(ot[depths[i]] == LOW(p + 3*i));
            }
            u32 *restore = p + 3 * (1 + count);
            assert(ot[1] == LOW(restore) && restore[3] == 0x06001234);
            assert(restore[6] == 0x00200140 && restore[9] == ((bottom << 16) | 320));
        }
    }
}
""", flags=(f"-DREGION_{region}", "-Wno-pointer-to-int-cast"), display=False)

    def test_sky_arc_region_and_clipping(self):
        sky = (ROOT / "src/ace3/sky_gradient.c").read_text()
        arc = sky[sky.index("/* The words of stageScene->effectSettings"):sky.index("void emitSkyPoints(")]
        for region in ("JPN1", "JPN", "USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#define u_long u32
#include "ace3/structs.h"
#define PKT_B(p, n) (((u8 *)(p))[n])
#define PKT_H(p, n) (((s16 *)(p))[n])
#define abs(x) __builtin_abs(x)
static StageScene scene, *stageScene = &scene;
static u16 anglePairs[8192];
static int projectionY;
int ratan2(int x, int scale) {
#ifdef REGION_EUR
    assert(x == 205);
#else
    assert(x == 200);
#endif
    assert(scale == 300);
    return 0;
}
/* Supply the projected endpoints directly to test clipping and packet emission. */
#define gte_SetRotMatrix(m)
#define gte_ctc2z(n)
#define gte_lddp(n)
#define gte_mtc2(v, n) ((void)(v))
#define gte_dpcs()
#define gte_mfc2(v, n)
#define gte_lwc2o(r, n, off)
#define gte_mtc2z(n)
#define gte_rtpt_b()
#define gte_swc2o(r, n, off) ((r)->vertexXY[(n) - 10] = (n) == 12 ? projectionY << 16 : 0)
""", arc, """
int main(void) {
    SkyArcParams settings = {.colorAndPageFlag = 0x01010203};
    SkyEffectScratch work = {0};
    u32 packets[22] = {0};
    SkyEffectDrawHeader view = {.packetCursor = packets, .projectionScale = 300};
    scene.effectSettings = (void *)&settings;
    projectionY = RENDER_HEIGHT + 41;
    emitTexturedSkyArc(&view, &work);
    assert(view.packetCursor == packets);
    projectionY--;
    emitTexturedSkyArc(&view, &work);
    assert(packets[1] == 0x2E010203 && packets[11] == packets[1]);
#ifdef REGION_INTERNATIONAL
    assert(PKT_H(packets, 11) == 0x39 && view.packetCursor == packets + 20);
#else
    assert(PKT_H(packets, 11) == 0x59 && view.packetCursor == packets + 22);
    assert(packets[21] == 0xE1000220);
#endif
}
""", flags=(f"-DREGION_{region}", "-Wno-pointer-to-int-cast"), display=False)

    def test_regional_rendering(self):
        source = (ROOT / "src/ace3/avionics_hud.c").read_text()
        models = (ROOT / "src/ace3/scene_models.c").read_text()
        packets = source[source.index("typedef struct {"):source.index("void initAvionicsHudPackets")]
        fixtures = """
static StageCamera camera;
static StageScene scene = {.activeCamera = &camera}, *stageScene = &scene;
static SceneObject objects[32], *sceneObjectSlots[32], *extendedSceneObjects[32];
static SharedHudState sharedHudState;
static s32 objectSlotFlags[64];
u8 activeMissionId;
static SVECTOR projected;
static int shouldUseAlternateWeapon(void) { return 1; }
static void buildTransposedYxzRotationQ12(SVECTOR *r, MATRIX *m) {}
void SetRotMatrix(MATRIX *m) {}
void SetTransMatrix(MATRIX *m) {}
int RotTransPers(SVECTOR *point, s32 *screen, long *depth, long *flag) {
    projected = *point;
    *screen = 0;
    return 0;
}
"""
        check = """
int main(void) {
    AviDisplay display = {0};
    AviPackets buffers = {0};
    aviDisplay = &display;
    aviPackets = &buffers;
    drawHorizonLines(0);
    assert(display.lines == 3);
    for (int i = 0; i < 3; i++)
        assert(buffers.lines[i].y0 == CENTER && buffers.lines[i].y1 == CENTER);

    /* The two groups of IDs should only select setups on their own discs. */
    const int ids[] = {43, 35, 36, 61, 50, 51};
    SceneDrawEntry entries[7];
    for (int i = 0; i < 32; i++)
        extendedSceneObjects[i] = &objects[i];
    for (int i = 0; i < 6; i++) {
        objects[i].flags = 0x14000;
        objects[i].objectTypeId = ids[i];
    }
    assert(appendExtendedSceneObjects(entries) == entries + 6);
    for (int i = 0; i < 6; i++)
        assert(entries[i].plainSetupIndex == (i / 3 == INTL ? 3 + i % 3 : 0));

    /* Deliberately disagree about mission 13 and force the height exception. */
    MissionHudFrame hud = {.groundY = 8192};
    sceneObjectSlots[0] = &objects[0];
    sceneObjectSlots[1] = &objects[1];
    objects[1].position.vy = 4096;
    objects[0].velocity.vx = 8192;
    objects[0].velocity.vy = 1024;
    sharedHudState.targetSlot = 1;
    objectSlotFlags[1] = 0x400;
    context.missionSlot = 13;
    activeMissionId = 1;
    context.primaryWeaponId = 9;
    drawBallisticImpactMarker(&hud);
    assert(projected.vy == (INTL ? 2 : 1) && projected.vx == (INTL ? 6 : 4));
    context.missionSlot = 1;
    activeMissionId = 13;
    context.primaryWeaponId = 0;
    context.alternateWeaponId = 9;
    drawBallisticImpactMarker(&hud);
    assert(projected.vy == (INTL ? 1 : 2) && projected.vx == (INTL ? 4 : 6));
    return 0;
}
"""
        for region, center, intl in (("JPN1", 120, 0), ("JPN", 120, 0),
                                     ("USA", 120, 1), ("EUR", 128, 1)):
            with self.subTest(region=region):
                run_c(packets, fixtures,
                      definition(source, "void drawHorizonLines("),
                      definition(models, "SceneDrawEntry *appendExtendedSceneObjects("),
                      definition(source, "int countBallisticFallFrames("),
                      definition(source, "void drawBallisticImpactMarker("), check,
                      flags=(f"-DREGION_{region}", f"-DCENTER={center}", f"-DINTL={intl}"))

    def test_international_hud_name(self):
        src = (ROOT / "src/ace3/target_selection.c").read_text()
        name = definition(src, "void uppercaseHudName(void)\n{")
        for region in ("USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#include <string.h>
u8 displayNameUpper[16];
""", name, """
int main(void) {
    static const char input[16] = "azAZ0@[]{!xybZ09";
    /* Use the PSX byte offset here. Only the target build has 32-bit pointers. */
    memcpy((u8 *)gameDisplayState + 0x94C, input, 16);
    uppercaseHudName();
    assert(memcmp(displayNameUpper, "AZAZ0@[]{!XYBZ09", 16) == 0);
    assert(memcmp((u8 *)gameDisplayState + 0x94C, input, 16) == 0);
}
""", flags=(f"-DREGION_{region}",))

    def test_camera_mode_and_clamp(self):
        flight = (ROOT / "src/ace3/flight_camera.c").read_text()
        replay = (ROOT / "src/ace3/replay_camera.c").read_text()
        run_c('#include "ace3/structs.h"',
              definition(flight, "void requestCameraDeltaReset("),
              definition(flight, "void setCameraMode("),
              definition(replay, "void clampCameraPosition("), """
int main(void) {
    StageCamera camera = {.flagsAndSlot = 0x23F, .modeFrame = 9};
    SceneObject source = {.flags = 0x10005};
    setCameraMode(&camera, 1, &source);
    assert(camera.flagsAndSlot == 0x705);
    assert(camera.sourceObjectSlot == 5 && camera.hiddenObjectSlot == 5);
    assert(camera.sourcePose == &source.position && camera.modeFrame == 0);
    setCameraMode(&camera, 0x200, &source);
    assert(camera.flagsAndSlot == 0x605 && camera.hiddenObjectSlot == -1);

    int position[3] = {-12, 3, 99};
    for (int i = 0; i < 3; ++i) {
        camera.positionMin[i] = -10 + i;
        camera.positionMax[i] = 10 + i;
    }
    clampCameraPosition(camera.positionMin, camera.positionMax, position);
    assert(position[0] == -10 && position[1] == 3 && position[2] == 12);
}
""", display=False)

    def test_camera_stage_limits(self):
        source = (ROOT / "src/ace3/scene_dispatch.c").read_text()
        for region, boxed, vertical, deferred in (
            ("JPN1", 32, 55, 42), ("JPN", 47, 55, 58),
            ("USA", 33, 32, 17), ("EUR", 34, 32, 37),
        ):
            with self.subTest(region=region):
                run_c("""
#include "ace3/structs.h"
static StageScene scene, *stageScene = &scene;
""", definition(source, "void configureStageBounds("), """
int main(void) {
    StageCamera *camera = &scene.camera;
    scene.activeCamera = camera;
    configureStageBounds(BOXED);
    assert(scene.flags == 0x10);
    assert(camera->positionMin[0] == (int)0xDE96E000);
    assert(camera->positionMax[2] == 0x11764000);
    configureStageBounds(VERTICAL);
    assert(camera->positionMin[0] == -0x7fffffff);
    assert(camera->positionMax[1] == (int)0xFFEF8000);
    assert(camera->positionMax[2] == 0x7fffffff);
    camera->flagsAndSlot = 5;
    configureStageBounds(DEFERRED);
    assert(camera->flagsAndSlot == 0x1005);
    assert(camera->positionMax[1] == 0x7fffffff);
    assert(scene.flags == 0x310);
}
""", flags=("-DREGION_" + region, f"-DBOXED={boxed}",
            f"-DVERTICAL={vertical}", f"-DDEFERRED={deferred}"), display=False)

    def test_camera_offsets(self):
        source = (ROOT / "src/ace3/gun_shots.c").read_text()
        globals_c = """
static StageScene stage, *stageScene = &stage;
static StageCamera camera;
"""
        run_c(
            globals_c,
            definition(source, "u16 cameraBonusOffsets[8][2] ="),
            definition(source, "u16 cameraZeroOffsets[8][2] ="),
            definition(source, "u16 cameraNonzeroOffsets[8][2] ="),
            definition(source, "static inline void addCameraOffset("),
            definition(source, "void addCameraShake("), """
static int expected(int value, int axis, int frame, int mode, int enabled) {
    static const int zero[2][8] = {{0,1,1,2,0,1,0,1}, {0,0,2,0,1,2,1,1}};
    static const int combined[2][8] = {{0,5,6,0,5,0,6,3}, {2,7,6,3,3,3,4,2}};
    if (!enabled) return value;
    if (mode == 0) value += zero[axis][frame % 8];
    else if (mode == 1) value += combined[axis][frame % 8];
    else if (axis == 1) value += frame % 2;
    // Signed halfword storage wraps before the upper clamp.
    if (value > 32767) value -= 65536;
    return value > 6 ? 6 : value;
}

int main(void) {
    const int values[] = {-32768, -17, -1, 0, 4, 5, 6, 7, 32765, 32767};
    stage.activeCamera = &camera;
    for (int flags = 0; flags < 8; ++flags)
    for (int mode = -1; mode <= 3; ++mode)
    for (int tick = 0; tick < 16; ++tick)
    for (int k = 0; k < 10; ++k) {
        int a = values[k], b = values[(k+3)%10];
        int c = values[(k+6)%10], d = values[(k+8)%10];
        camera.mode = flags;
        context.frameCounter = tick;
        stage.drawOffsetX = a;
        stage.drawOffsetY = b;
        stage.centerOffsetX = c;
        stage.centerOffsetY = d;
        addCameraShake(mode);
        assert(stage.drawOffsetX == expected(a, 0, tick, mode, flags & 3));
        assert(stage.drawOffsetY == expected(b, 1, tick, mode, flags & 3));
        assert(stage.centerOffsetX == expected(c, 0, tick, mode, flags & 3));
        assert(stage.centerOffsetY == expected(d, 1, tick, mode, flags & 3));
        assert(camera.mode == flags && context.frameCounter == tick);
    }
}
""")

    def test_international_mission_lookup(self):
        folder = ROOT / "src/international/ovl2"
        missions = (folder / "menu_missions.c").read_text()
        pages = (folder / "menu_load_pages.c").read_text()
        catalog = (folder / "menu_catalog.c").read_text()
        table = catalog[catalog.index("MenuMissionTable menuMissions"):catalog.index("/* Each image")]
        # Use distinct addresses for the name pointers without any string data.
        names = "".join(f"char menuMissionName{i}[1];\n" for i in range(41))
        for tag, delta in (("USA", 7), ("EUR", 0)):
            with self.subTest(tag=tag):
                run_c('#include "ovl2/international_menu.h"', names, table,
                      missions[missions.index("int menuMissionIndexAt"):], """
#define DISPLAY gameDisplayState
typedef struct { short phase, step; int frames; } MenuLoadPage;
static MenuLoadPage page, *menuPage13 = &page;
static void setMenuLoadList(int list) { assert(list == 4); }
""", definition(pages, "int initMenuPage13("), """
int main(void) {
    for (int i = 0; i < 41; i++) {
        int index = menuMissionIndex(i);
        assert(index == menuMissionIndexAt(i));
        assert(index >= 0 && index < 37 && menuMissionSlot(index) <= i);
        assert(menuMissionIndex(menuMissionSlot(index)) == index);
        assert(menuMissionFile(i) == 73 + index);
    }
    assert(menuMissionSlot(16) == 16 && menuMissionSlot(35) == 36 && menuMissionSlot(36) == 39);
    assert(menuMissionStage(38) == 59 && menuMissionGroup(38) == 3);
    assert(menuMissionIndex(-1) == ((u8 *)menuMissions.data.extraNames)[2]);
    assert(menuMissionSlot(-1) == 0 && menuMissionFile(41) == 73);
    context.menuModeFlags = 0x50;
    assert(menuMissionFile(17) == 110);
    context.missionSlot = 38;
    context.stageCrashCount = 7;
    context.missionCrashes[35] = 2;
    page.phase = page.step = 4;
    assert(initMenuPage13() == 1 && !page.phase && !page.step);
    assert(context.missionSlot == 36 && context.stageCrashCount == 7 - DELTA);
    assert(context.missionCrashes[35] == 2 + DELTA && context.menuCrashTotal == DELTA);
    assert(context.missionCrashes[36] == 0 && context.missionCrashes[38] == 0);
}
""", flags=("-DREGION_" + tag, f"-DDELTA={delta}"))

    def test_international_opening_grid(self):
        src = (ROOT / "src/international/ovl2/menu_opening_grid.c").read_text()
        run_c('#include "ovl2/international_menu.h"', src[src.index("extern int drawMenuTile"):src.index("extern u32 menuStageMap")], """
static MenuPage0 page;
MenuPage0 *menuPage0 = &page;
static int calls;
int drawMenuTile(int packet, u_long *ot, int x, int y, int w, int h, int r, int g, int b) {
    assert(!ot && r == 128 && g == 128 && b == 128);
    assert(packet == 100 + calls);
    if (!calls)
        assert(x == 168 + page.scrollX && y == 258 && w == 140 && h == 2);
    if (calls == 33)
        assert(x == 307 + page.scrollX && y == 160 && w == 1 && h == 242);
    ++calls;
    return packet + 1;
}
int main(void) {
    page.scrollX = -23;
    assert(drawMenuPage0Grid(100, 0, 0) == 100 && !calls);
    for (int frame = 119; frame <= 120; ++frame) {
        calls = 0;
        assert(drawMenuPage0Grid(100, 0, frame) == 135 && calls == 35);
    }
    for (int row = 0; row < 32; ++row) {
        for (int bit = 0; bit < 32; ++bit) {
            page = (MenuPage0){.revealFrame = 57};
            u32 cell = 1U << bit;
            u32 neighbors = cell | (cell << 1) | (cell >> 1);
            page.mask[row] = cell;
            spreadMenuPage0Mask();
            assert(page.revealFrame == 57);
            for (int r = 0; r < 32; ++r) {
                u32 expected = 0;
                if (r == row || r == (row ^ 1))
                    expected = neighbors;
                else if (r == row - 1 || r == row + 1)
                    expected = cell;
                assert(page.mask[r] == expected && !page.spread[r]);
            }
        }
    }
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_opening_map(self):
        src = (ROOT / "src/international/ovl2/menu_opening_grid.c").read_text()
        # Keep packet words at 32 bits and the cursor at host pointer width.
        draw = definition(src, "int drawMenuPage0Map(")
        draw = draw.replace("int drawMenuPage0Map(int packet", "uintptr_t drawMenuPage0Map(uintptr_t packet")
        for reg in ("$3", "$4", "$14"):
            draw = draw.replace(f' __asm__("{reg}")', "")
        run_c("""
#include <stdint.h>
#include "ovl2/international_menu.h"
#define u_long u32
#include "psyq/libgpu.h"
#undef setaddr
#define setaddr(p, a) (((P_TAG *)(p))->addr = (unsigned int)(uintptr_t)(a))
static MenuPage0 page;
MenuPage0 *menuPage0 = &page;
static u32 menuStageMap[32];
static int modes;
void SetDrawMode(DR_MODE *p, int a, int b, int t, RECT *r) {
    assert(!a && !b && !r && t == (modes++ ? 71 : 7));
}
""", draw, """
int main(void) {
    page.scrollX = -14;
    page.stage.row = 2;
    page.stage.bit = 3;
    menuStageMap[1] = 3;
    page.mask[1] = 6;
    for (int frame = 0; frame <= 128; frame++) {
        u32 ot = 0x1234, packets[32] = {0};
        SPRT *marker = (SPRT *)packets;
        SPRT *cell = (SPRT *)((DR_MODE *)(marker + 1) + 1);
        DR_MODE *last = (DR_MODE *)(cell + 1);
        modes = 0;
        context.vsyncTick = frame;
        assert(drawMenuPage0Map((uintptr_t)packets, &ot, frame) == (uintptr_t)(last + 1));
        assert(modes == 2 && ot == ((uintptr_t)last & 0xFFFFFF));
        assert(marker->x0 == 146 && marker->y0 == 225 && marker->clut == 664);
        assert(marker->r0 == (frame <= 64 ? 128 - 2 * frame : 2 * frame - 128));
        assert(cell->x0 == 141 && cell->y0 == 200 && cell->clut == 600);
        assert(cell->r0 == (frame <= 30 ? 128 : frame >= 60 ? 0 : 128 - (frame - 30) * 128 / 30));
    }
}
""", flags=("-DREGION_USA",))

    def test_international_opening_menu(self):
        src = (ROOT / "src/international/ovl2/menu_opening.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c('#include "ovl2/international_menu.h"', src[src.index("extern int playGameSample"):], """
MenuPage0 menuPage0State;
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
static int retracted, layer2, layer3;
void retractMenuPathSprites(void) { retracted++; }
void setMenuDrawOffset(int layer, int x, int y) {
    if (layer == 2) layer2 = x;
    if (layer == 3) layer3 = x;
}
void setMenuDrawValue(int i, int v) {}
void setMenuEntryValue(int i, int v) { assert(i == 1 && v == 10); }
void setMenuClearColor(int r, int g, int b) { assert(r == 143 && g == 135 && b == 83); }
int playGameSample(int i) { return i; }
int main(void) {
    assert(menuPage0 == &menuPage0State);
    assert(menuPage0Handlers[0] == slideInMenuPage0 && menuPage0Handlers[3] == slideOutMenuPage0);
    menuPage0State.frames = SLIDE_FRAMES;
    menuPage0State.flags = 1;
    context.input.pressed = 4;
    assert(slideInMenuPage0() == 0 && menuPage0State.selection == 3);
    assert(layer2 == -SLIDE_FRAMES * SLIDE_FRAMES);
    context.input.pressed = 16;
    assert(slideInMenuPage0() == 1 && menuPage0State.flags == 4 && layer2 == 0);
    context.input.pressed = 8;
    assert(revealMenuPage0() == 1 && menuPage0State.flags == 0 && menuPage0State.selection == 0);
    assert(menuPage0State.revealFrame == 120);
    context.input.pressed = 16;
    context.menuModeFlags = 16;
    frame.selection = 3;
    assert(chooseMenuPage0() == 1 && frame.selection == 0 && menuPage0State.flags == 0);
#ifdef REGION_USA
    assert(retracted == 1);
#else
    assert(retracted == 0);
#endif
    assert(slideOutMenuPage0() == 0 && layer2 == 0 && layer3 == -1);
    menuPage0State.flags = 2;
    menuPage0State.frames = SLIDE_FRAMES - 1;
    assert(slideOutMenuPage0() == 0 && layer2 == -SLIDE_FRAMES * SLIDE_FRAMES);
    assert(slideOutMenuPage0() == 2 && menuPage0State.flags == 0);
}
""", flags=("-DREGION_" + tag,))

    def test_international_debrief_records(self):
        src = (ROOT / "src/international/ovl2/menu_result_events.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include <string.h>
#undef strcpy
#include "ovl2/international_card.h"
#include "ovl2/international_menu.h"
#undef MENU_RECORDS
static MenuRecords history;
#define MENU_RECORDS (&history)
""", src[src.index("extern int playGameSample"):src.index("int setMenuResultClip(")], """
static MenuResultPage page;
MenuResultPage *menuResultPage = &page;
ReplayData *menuResultReplay = &context.replay;
char *menuResultAircraft[] = {"unit"};
char *menuResultObjects[] = {"item"};
int menuMissionIndex(int mission) { return 3; }
int playGameSample(int id) { return id; }
int rand(void) { return 0; }
int drawMenuText(int mode, char *s, u_long *ot, int p, int x, int y, int color) {
#ifdef REGION_USA
    assert(!strcmp(s, "00:30.50") && y == 329);
#else
    assert(!strcmp(s, "00:36.60") && y == 335);
#endif
    return p + 1;
}
int main(void) {
    context.replay.frames.ticks = 915;
    context.replay.rank = 2;
    context.replay.count = 3;
    context.difficulty = 2;
    context.stageCrashCount = 1;
    saveMenuResult();
    assert(history.bestFrames[2][3] == 915 && history.bestRank[2][3] == 2);
    assert(context.missionCrashes[3] == 1 && context.stageCrashCount == 0);
    context.replay.frames.ticks = 0;
    context.replay.rank = 1;
    saveMenuResult();
    assert(history.lastFrames[3] == 915 && history.savedMissionFrames == 915);
    assert(history.bestRank[2][3] == 1 && context.lastDebriefEventCount[3] == 3);
    assert(context.totalDebriefEvents == 6);
    context.replay.frames.ticks = 915;
    context.replay.samples = 12;
    context.replay.events[2].id = 112;
    context.replay.events[2].time = 10;
    assert(updateMenuResultMarkers() && page.event == 2 && page.aircraftCount == 1);
    assert(page.aircraft[0].count == 2 && !strcmp(page.aircraft[0].name, "unit"));
    page.seconds = 30;
    assert(updateMenuResultMarkers() && page.objectCount == 1 && page.markers[2].active);
    assert(!updateMenuResultMarkers() && drawMenuResultClock(4, 0) == 5);
}
""", flags=("-DREGION_" + tag,))

    def test_international_font_tables(self):
        for tag in ("USA", "EUR"):
            with self.subTest(region=tag):
                run_c("""
#include "src/international/ovl2/menu_fonts.c"
int main(void) {
    for (int i = 0; i < 256; i++)
        assert(menuGlyphIds[i] < 182);
    assert(menuFonts[0].glyphs == menuFonts[1].glyphs);
    assert(menuFonts[23].glyphs == menuFonts[24].glyphs);
#ifdef REGION_USA
    assert(menuMetrics[3][174].width == 8 && menuMetrics[5][13].width == 11);
#else
    assert(menuMetrics[3][174].width == 9 && menuMetrics[5][13].width == 8);
#endif
    return 0;
}
""", flags=("-I", ROOT, "-DREGION_" + tag), display=False)
        run_c("""
#include "src/international/ovl3/credits_fonts.c"
int main(void) {
    for (int i = 0; i < 256; i++)
        assert(creditsGlyphIds[i] < 182);
    assert(creditsFaces[0].glyphs == menuMetrics[0]);
    assert(creditsFaces[23].glyphs == menuMetrics[7]);
    return 0;
}
""", flags=("-I", ROOT, "-DREGION_EUR"), display=False)

    def test_international_glyph_spacing(self):
        src = (ROOT / "src/international/ovl2/menu_spacing.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c(definition(src, "int menuGlyphSpacing("), """
int main(void) {
    assert(menuGlyphSpacing(4, 's', 'c') == -1);
    assert(menuGlyphSpacing(5, '1', '0') == -1);
    assert(menuGlyphSpacing(6, '1', '0') == 0);
    assert(menuGlyphSpacing(8, '1', '0') == 0);
    assert(menuGlyphSpacing(16, 'W', 'i') == 2);
    assert(menuGlyphSpacing(23, 'W', 'i') == 0);
#ifdef REGION_USA
    assert(menuGlyphSpacing(1, 'e', 't') == -1);
    assert(menuGlyphSpacing(3, 's', 0xed) == 0);
#else
    assert(menuGlyphSpacing(1, 'e', 't') == -2);
    assert(menuGlyphSpacing(3, 's', 0xed) == -1);
#endif
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_international_record_display(self):
        src = (ROOT / "src/international/ovl2/menu_records.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include <string.h>
#include "ovl2/international_card.h"
#include "ovl2/international_menu.h"
#undef MENU_RECORDS
static MenuRecords history;
#define MENU_RECORDS (&history)
static char menuNoTime[] = "no time";
""", src[src.index("static const char menuCountFormat"):src.index("extern char menuNoTime")],
     src[src.index("extern void enableMenuLabel"):], """
static MenuPage7 page;
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
MenuPage7 *menuPage7 = &page;
MenuMissionTable menuMissions;
static int shown, last, best, total;
int menuMissionSlot(int index) { assert(index == 1); return 2; }
void clearMenuLabels(void) {}
void enableMenuLabel(int i, int on) { assert(on); }
void setMenuDrawValue(int i, int value) { if (i == 4) shown = value; }
int drawMenuText(int mode, char *s, u_long *ot, int p, int x, int y, int color) {
    if (y == 214) assert(!strcmp(s, "test") && x == 179);
    if (y == 250) {
        assert(x == 263 && !strcmp(s, "00:02.00"));
        last++;
    }
    if (y == 154) {
        assert(x == 231 && !strcmp(s, page.flags ? menuNoTime : "00:01.00"));
        best++;
    }
    if (y == 360) {
        assert(!strcmp(s, page.flags ? "  2:00:00" : "  1:00:00"));
        total++;
    }
    return p + 1;
}
int main(void) {
    menuMissions.lookup[2].name = "test";
    page.index = page.difficulty = 1;
    history.lastRank[1] = 3;
    history.bestRank[1][1] = 2;
    history.lastFrames[1] = 2 * FPS;
    history.bestFrames[1][1] = FPS;
    history.totalMissionFrames = 3600 * FPS;
    history.savedMissionFrames = 7200 * FPS;
    drawMenuRecords(3);
    assert(last == 1 && best == 1 && total == 1 && shown == 3);
    page.flags = 1;
    history.bestRank[1][1] = 5;
    drawMenuRecords(3);
    assert(last == 1 && best == 2 && total == 2 && shown == 5);
    assert(gameDisplayState == &context);
}
""", flags=("-DREGION_" + tag,))

    def test_international_result_page(self):
        src = (ROOT / "src/international/ovl2/menu_result.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c('#include "ovl2/international_menu.h"',
                      src[src.index("typedef int (*MenuLoadStep"):src.index("extern int updateMenuResultMarkers")],
                      "int drawMenuResult(int, u_long *);",
                      definition(src, "int stepMenuResultPage("),
                      definition(src, "int finishMenuResultPage("), """
static MenuResultPage page;
static MenuFrame frame;
MenuResultPage *menuResultPage = &page;
MenuFrame *menuFrame = &frame;
static int ready(void) { return 4; }
static MenuLoadStep steps[] = {ready};
MenuLoadStep *menuLoadSteps[] = {steps};
void clearMenuLabels(void) {}
void enableMenuLabel(int i, int on) { assert((i == 204 || i == 205) && on); }
void setMenuDrawValue(int i, int v) { assert(i == 2 || (i == 1 && v == 0)); }
void setMenuEntryValue(int i, int v) { assert(i == 2 && v == page.fade); }
int menuResultLineCount(int g, s32 *p) { return 2; }
char *menuResultLine(int g, int i, s32 *p) { return i ? "b" : "a"; }
int drawMenuText(int mode, char *s, u_long *ot, int p, int x, int y, int color) {
    assert(mode == 17 && x == 17 && y == LINE_Y + (*s - 'a') * 20);
    return p + 1;
}
int drawMenuResult(int p, u_long *ot) { return p; }
int main(void) {
    s32 text = 1;
    frame.resultText = &text;
    context.replay.frames.ticks = 60;
    page.ticks = LINE_TICKS - 1;
    assert(stepMenuResultPage() == 0 && frame.packet == 1 && page.line == 0);
    assert(stepMenuResultPage() == 0 && frame.packet == 3 && page.line == 1);
    assert(page.seconds == 2);
#ifdef REGION_USA
    context.input.pressed = 0x30;
    context.input.deviceKind = 0x10;
    context.padInput[0].axes[3] = 128;
    assert(stepMenuResultPage() == 0 && page.seconds == 2);
    context.padInput[0].axes[3] = 129;
#else
    context.padInput[0].pressed = 0xFF08;
    assert(stepMenuResultPage() == 0 && page.seconds == 2);
    context.input.pressed = 0x10;
#endif
    assert(stepMenuResultPage() == 1 && page.fade == 10);
    for (int i = 0; i < 10; i++) assert(finishMenuResultPage() == 0);
    assert(finishMenuResultPage() == 0x100);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_text_offsets(self):
        source = (ROOT / "src/international/ovl2/menu_text.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c(source[source.index("#define DISPLAY"):], """
int main(void) {
    /* Deliberately use unaligned byte offsets. Each level drops the low two bits. */
    s32 data[] = {2, 0, 15, 2, 0, 13, 2, 15, 18, 7, 9};
    context.languageId = 1;
    assert(menuLanguageText(1, data) == (char *)&data[6]);
    assert(menuResultLineCount(1, data) == 2);
    assert(menuResultLine(1, 0, data) == (char *)&data[9]);
    assert(menuResultLine(1, 1, data) == (char *)&data[10]);
}
""", flags=("-DREGION_" + tag,))

    def test_international_menu_load(self):
        source = (ROOT / "src/international/ovl2/menu_load.c").read_text()
        state = '#include "ovl2/international_storage.h"'
        helpers = """
#define DISPLAY gameDisplayState
#define SLOT scene.streamReadSlot
static DisplayScene scene;
static MenuLoad load;
MenuLoad *menuLoad = &load;
static u32 cursor;
static int frame;
static void requestStreamReset(void *unused, void (*cb)(s32)) { assert(!unused && !cb); }
static int menuMissionFile(int mission) { assert(mission == 17); return 23; }
static int streamReadListSize(int *slot, int count) {
    assert(slot == &SLOT && count == 1);
    return *slot == 23 ? 100 : 50;
}
static void clearAssetReadPending(s32 result) { context.assetReadPending = 0; }
static int allocResidentBytes(int bytes) {
    assert(bytes == 100 || bytes == 50);
    return bytes == 100 ? 1000 : 3000;
}
static void enqueueStreamReadList(int *slot, int n, int address, void (*done)(s32)) {
    assert(n == 1 && context.assetReadPending && done == clearAssetReadPending);
    assert((*slot == 23 && address == 1000) || (*slot == 0x48 && address == 3000));
}
static int getStreamReadProgress(u32 *position) { *position = cursor; return 0; }
static void setMenuEntryValue(int i, int value) { assert(i == 1); frame = value; }
"""
        funcs = [definition(source, ret + " " + name + "(") for ret, name in (
            ("void", "getMenuLoadProgress"), ("int", "measureMenuLoad"),
            ("int", "requestMissionMenuAssets"), ("int", "requestCommonMenuAssets"),
            ("int", "pollMissionMenuAssets"), ("int", "pollCommonMenuAssets"),
            ("int", "stepMenuLoadAnimation"))]
        check = """
int main(void) {
    int total, done;
    context.missionSlot = 17;
    assert(measureMenuLoad() == 2 && load.total == 150);
    assert(requestMissionMenuAssets() == 1 && load.origin == 1000 && load.missionSize == 100);
    cursor = 1050;
    assert(pollMissionMenuAssets() == 0 && load.completed == 50);
    cursor = 1100;
    clearAssetReadPending(0);
    assert(pollMissionMenuAssets() == 1 && load.completed == 100);
    assert(requestCommonMenuAssets() == 1 && load.origin == 2900);
    cursor = 3010;
    assert(pollCommonMenuAssets() == 0 && load.completed == 110);
    clearAssetReadPending(0);
    cursor = 3056;
    assert(pollCommonMenuAssets() == 1);
    getMenuLoadProgress(&total, &done);
    assert(total == 150 && done == total && load.completed == 156);
    for (int i = 0; i < 10; ++i) assert(stepMenuLoadAnimation() == 0 && frame == i);
    assert(stepMenuLoadAnimation() == 2 && frame == 10);
}
"""
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c(state, helpers, *funcs, check, flags=("-DREGION_" + tag,))

    def test_international_menu_navigation(self):
        frame = (ROOT / "src/international/ovl2/menu_frame.c").read_text()
        dispatch = frame[frame.index("extern void stopAllGameVoices"):frame.index("int initInternationalMenu")]
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c('#include "ovl2/international_menu.h"', dispatch, """
static MenuFrame state;
MenuFrame *menuFrame = &state;
static int command, stops;
static int step(void) { return command; }
void stopAllGameVoices(void) { stops++; }
""" + "".join(f"MenuPageStep menuPage{i}Steps[] = {{step, step}};\n"
              for i in range(16) if i not in (4, 8)), """
int main(void) {
    for (int i = 31; i <= 38; i++) {
        context.missionSlot = i;
        updateMenuMissionFlag();
        assert(!!(context.menuModeFlags & 0x80) == (i >= 32 && i <= 37));
    }
    assert(menuPageSteps[0] == menuPageSteps[4] && menuPageSteps[7] == menuPageSteps[8]);
    state.page = 1;
    state.previous = 11;
    command = 1;
    assert(stepMenuPage() == 0 && state.step == 1);
    command = 0x100;
    assert(stepMenuPage() == 0 && state.page == 2 && !state.step && state.previous == 11);
    state.page = 10;
    state.step = 1;
    assert(stepMenuPage() == 0 && !state.page && !state.step && state.previous == 10);
    command = 0x200;
    state.page = 1;
    assert(stepMenuPage() == 0 && state.page == 10);
    state.previous = 4;
    assert(stepMenuPage() == 0 && state.page == 4);
    command = 0x100;
    state.page = 9;
    context.menuModeFlags = 8;
    context.difficulty = 0;
#ifdef REGION_USA
    assert(stepMenuPage() == 0x60000004 && context.menuReopenFlags == 4 && stops == 1);
#else
    assert(stepMenuPage() == 0 && !state.page && !context.menuReopenFlags && !stops);
#endif
    assert(!(context.menuModeFlags & 8));
    context.difficulty = 1;
    context.menuModeFlags = 0x18;
    state.page = 9;
    assert(stepMenuPage() == 0 && state.page == 4 && context.menuModeFlags == 0x10);
    command = 0x10;
    assert(stepMenuPage() == 0x60000009 && context.returnSceneIndex == 3 && (context.menuReopenFlags & 0x20));
}
""", flags=("-DREGION_" + tag,))

    def test_international_menu_geometry(self):
        src = (ROOT / "src/international/ovl2/menu_geometry.c").read_text()
        run_c("""
#include "ovl2/international_draw.h"
#include "psyq/libgte.h"
static int calls;
MATRIX *RotMatrix(SVECTOR *v, MATRIX *m) {
    assert(v->vx == 0 && v->vy == 0 && v->vz == -1);
    *m = (MATRIX){0};
    m->m[1][0] = 1;
    m->m[1][1] = -2;
    m->m[1][2] = 3;
    return m;
}
MATRIX *TransMatrix(MATRIX *m, VECTOR *v) {
    assert(v->vx == 10 && v->vy == 20 && v->vz == 0);
    return m;
}
void SetRotMatrix(MATRIX *m) {
    assert(m->m[1][0] == 2 && m->m[1][1] == -4 && m->m[1][2] == 6);
}
void SetTransMatrix(MATRIX *m) { assert(m->m[1][1] == -4); }
void RotTrans(SVECTOR *v, VECTOR *out, long *flag) {
    assert(v->vz == 0);
    out->vx = v->vx;
    out->vy = v->vy;
    calls++;
}
""", src[src.index("void doubleMenuMatrixY"):], """
int main(void) {
    MenuDrawRect r = {14, 16, 12, 8};
    MenuEntry16 e = {1, 1, 10, 20, 0, 4, 8, 0};
    MenuEntry8 small = {1, 10, 20, -4097};
    POLY_FT4 p = {0};
    assert(!clipMenuRectangle(&r, &e));
    e.value = 2;
    assert(clipMenuRectangle(&r, &e));
    assert(r.x == 12 && r.y == 19 && r.w == 6 && r.h == 2);
    r = (MenuDrawRect){14, 16, 12, 8};
    e.mode = 2;
    assert(clipMenuRectangle(&r, &e));
    assert(r.x == 11 && r.y == 18 && r.w == 1 && r.h == 4);
    r = (MenuDrawRect){14, 16, 12, 8};
    e.mode = 3;
    assert(clipMenuRectangle(&r, &e));
    assert(r.x == 12 && r.y == 18 && r.w == 3 && r.h == 4);
    e.mode = 4;
    assert(!clipMenuRectangle(&r, &e));
    e.value = e.end;
    assert(clipMenuRectangle(&r, &e));
    assert(placeMenuQuad(&p, &r, &small, 0) == 2 && !calls);
    assert(p.x0 == 12 && p.y0 == 18 && p.x3 == 15 && p.y3 == 22);
    assert(placeMenuQuad(&p, &r, &small, 1) == 1 && calls == 4);
    assert(p.x0 == 2 && p.y0 == -2 && p.x3 == 3 && p.y3 == 0);
    return 0;
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_motion_sampling(self):
        src = (ROOT / "src/ace3/object_steps_runtime.c").read_text()
        signature = "MotionUpdateResult updateObjectLinksAndRangesAfterMotion(void)"
        # The International declaration has no usable result. Test side effects only.
        run_c("""
StageScene scene, *stageScene = &scene;
u8 activeMissionId;
static int order;
static void applyMissionObjectLinks(void) { assert(order++ == 0); }
static void refreshObjectTargetRanges(void) { assert(order++ == 1); }
static void sampleDebriefPath(void) { assert(order++ == 2); }
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
""", definition(src, signature), """
#pragma clang diagnostic pop
int main(void) {
    for (int state = 0; state < 16; state++)
        for (int mission = 8; mission <= 10; mission++)
            for (int arg = -1; arg <= 1; arg++) {
                gameDisplayState->missionSlot = mission == 9 ? 8 : 9;
                activeMissionId = mission;
                scene.sceneState = state;
                scene.sceneArgument = arg;
                order = 0;
                updateObjectLinksAndRangesAfterMotion();
                assert(order == 2 + ((state & 4) && !(mission == 9 && arg > 0)));
            }
}
""", flags=("-DREGION_INTERNATIONAL",))

    def test_international_map_inset(self):
        src = (ROOT / "src/international/ovl2/menu_map_inset.c").read_text()
        # Keep PSX packet words at 32 bits and use a host-sized packet cursor.
        draw = definition(src, "int drawMenuMapInset(").replace(
            "int drawMenuMapInset(int packet", "uintptr_t drawMenuMapInset(uintptr_t packet"
        ).replace("(u_long)quad", "(uintptr_t)quad")
        run_c("""
#include <stdint.h>
#define u_long u32
#include "psyq/libgpu.h"
#include "ovl2/international_menu_page1.h"
#undef setaddr
#define setaddr(p, a) (((P_TAG *)(p))->addr = (u32)(uintptr_t)(a))
#define PAGE menuPage1
static MenuPage1 page;
MenuPage1 *menuPage1 = &page;
static const RECT menuMapFullArea = {0, 0, 320, 480};
static int calls;
static RECT areas[2];
void SetDrawArea(DR_AREA *p, RECT *r) {
    assert(calls < 2);
    areas[calls++] = *r;
    p->tag = 2u << 24;
}
static u32 link(void *p) { return (uintptr_t)p & 0xffffff; }
""", draw, """
int main(void) {
    u32 buf[256] = {0}, ot = 0xABFFFFFF;
    page.x = -385;
    page.z = 256;
    page.bottomOffset = 6;
    for (int i = 0; i < 12; i++) {
        page.items[i].flags = 1;
        page.items[i].icon = i;
        page.items[i].x = -256;
        page.items[i].z = -384;
    }
    uintptr_t end = drawMenuMapInset((uintptr_t)buf, &ot);
    DR_AREA *first = (DR_AREA *)buf;
    TILE *tiles = (TILE *)(first + 1);
    POLY_FT4 *map = (POLY_FT4 *)(tiles + 10);
    DR_AREA *last = (DR_AREA *)(map + 1);
    assert(end == (uintptr_t)(last + 1) && calls == 2);
    assert(areas[0].w == 320 && areas[0].h == 480);
    assert(areas[1].x == 243 && areas[1].y == 106 && areas[1].w == 64 && areas[1].h == 128);
    assert(getaddr(first) == 0xffffff && getaddr(tiles) == link(first));
    assert(getaddr(map) == link(&tiles[9]) && getaddr(last) == link(map));
    assert(ot == (0xAB000000 | link(last)));
    assert(map->x0 == 213 && map->y0 == 44 && map->x3 == 341 && map->y3 == 300);
    assert(map->tpage == 5 && map->clut == 0x5714);
    const int red[] = {56,56,255,255,232,232,240,240,144,56};
    for (int i = 0; i < 10; i++) {
        assert(tiles[i].r0 == red[i] && tiles[i].w == 3 && tiles[i].h == 6);
        assert(tiles[i].x0 == 275 && tiles[i].y0 == 175);
        if (i) assert(getaddr(&tiles[i]) == link(&tiles[i-1]));
    }
}
""", display=False)

    def test_international_map_motion(self):
        src = (ROOT / "src/international/ovl2/menu_map.c").read_text()
        run_c("""
#include "ovl2/international_menu_page1.h"
static MenuPage1 page;
MenuPage1 *menuPage1 = &page;
#define PAGE menuPage1
int rsin(int a) { assert(a == 3); return -3072; }
int rcos(int a) { assert(a == 3); return 2048; }
static int value = -1, offset, samples;
static void setMenuEntryValue(int i, int v) { assert(i == 1); value = v; }
static void getMenuDrawOffset(int i, short *x, short *y) { assert(i == 2); *x = 5; *y = 7; }
static void setMenuDrawOffset(int i, int x, int y) { assert(i == 4 && x == 8); offset = y; }
static void playGameSample(int id) { assert(id == 100); samples++; }
""", definition(src, "int stepMenuMapItems("), definition(src, "int stepMenuMapOrigin("),
              definition(src, "void stepMenuMapObjects("), """
int main(void) {
    MenuPageItem *item = &page.items[31];
    MenuPageObject *obj = &page.objects[0];
    item->command = 2;
    item->yaw = page.heading = 3;
    item->speed = page.moveSpeed = 7;
    item->remaining = page.moveFrames = 1;
    assert(stepMenuMapItems() && stepMenuMapOrigin());
    assert(item->x == -5 && item->z == 3 && !item->remaining);
    assert(page.x == -5 && page.z == 3 && !page.moveFrames);
    assert(stepMenuMapItems() && !stepMenuMapOrigin());
    assert(item->x == -5 && page.z == 3);
    obj->flags = 0x43;
    obj->frame = 25;
    obj->x = 3;
    stepMenuMapObjects();
    assert(obj->flags == 7 && !obj->frame && samples == 1 && value == -1);
    stepMenuMapObjects();
    assert(obj->frame == 1 && value == 0 && offset == 7);
    obj->flags = 0x0B;
    obj->frame = 24;
    stepMenuMapObjects();
    assert(obj->frame == 25 && value == 25 && offset == 127);
    obj->flags = 0x13;
    stepMenuMapObjects();
    assert(obj->flags == 1 && obj->frame == 0 && value == 25);
    stepMenuMapObjects();
    assert(value == 0 && offset == 7);
    return 0;
}
""", flags=("-DREGION_USA",), display=False)

    def test_international_page_timeline(self):
        folder = ROOT / "src/international/ovl2"
        steps = (folder / "menu_page1_steps.c").read_text()
        commands = (folder / "menu_page1_commands.c").read_text()
        for tag, line, delay in (("USA", 115, 30), ("EUR", 95, 25)):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_menu.h"
#include "ovl2/international_menu_page1.h"
static MenuPage1 page;
MenuPage1 *menuPage1 = &page;
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
static int ticks, lines;
int stepMenuMapItems(void) { ticks++; return 1; }
void stepMenuMapObjects(void) { ticks++; }
int stepMenuMapOrigin(void) { ticks++; return 1; }
static void playGameSample(int id) { assert(id == 60 || id == 101); }
static char *menuResultLine(int group, int i, s32 *data) {
    assert(group == 2 && i == lines++);
    return "text";
}
int drawMenuText(int font, char *s, u_long *ot, int p, int x, int y, int rgb) {
    assert(x == 25 && y == 320 + (lines - 1) * 20);
    return p + 1;
}
""", steps[steps.index("#ifdef REGION_USA"):steps.index("MenuPageObject *cycle")],
                      definition(commands, "void setMenuPageOrigin("), """
static void (*menuPageCommands[8])(MenuPageCommand *) = { [6] = setMenuPageOrigin };
""", definition(steps, "int runMenuPageTimeline("),
                      definition(steps, "int waitMenuPageTimeline("),
                      definition(steps, "MenuPageObject *cycleMenuPageObject("), """
int main(void) {
    MenuPageCommand cmds[] = {
        {.time = 0, .opcode = 6, .x = 130, .z = 127},
        {.time = 2, .opcode = 6, .x = 120, .z = 129},
        {.time = -2}
    };
    page.command = cmds;
    page.lineCount = 4;
    page.lineFrame = LINE_LIMIT;
    assert(runMenuPageTimeline() == 0);
    assert(page.x == 256 && page.z == -128 && page.command == &cmds[1]);
    assert(page.lineIndex == 1 && lines == 2 && frame.packet == 2);
    context.input.pressed = 0x40;
    assert(runMenuPageTimeline() == 2 && ticks == 3);
    assert(page.x == -1024 && page.z == 128 && page.command == &cmds[2]);
    context.input.pressed = 0;
    page.delay = WAIT_LIMIT - 1;
    assert(!waitMenuPageTimeline() && waitMenuPageTimeline() == 2);
    page.objectCount = 3;
    page.objects[0].flags = 0x42;
    assert(cycleMenuPageObject(4) == &page.objects[2]);
    assert(!page.objects[0].flags && page.objects[2].flags == 0x42);
    assert(cycleMenuPageObject(12) == &page.objects[0]);
    return 0;
}
""", flags=(f"-DREGION_{tag}", f"-DLINE_LIMIT={line}", f"-DWAIT_LIMIT={delay}"))

    def test_international_menu_commands(self):
        src = (ROOT / "src/international/ovl2/menu_commands.c").read_text()
        for tag, height in (("USA", 480), ("EUR", 511)):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_draw.h"
static MenuDrawState state;
static MenuDrawScript script;
MenuDrawScript *menuDrawScript = &script;
MenuDrawState *menuDrawState = &state;
static RECT area;
static int links;
/* The PSX links only three address bytes. Count links on the host. */
#define linkPacketChainBlock_l(ot, first, last, old) do { \\
    (void)(ot); (void)(first); (void)(last); (void)sizeof(old); links++; \\
} while (0)
void SetDrawArea(DR_AREA *packet, RECT *r) { area = *r; }
void SetDrawMode(DR_MODE *p, int a, int b, int c, RECT *r) { assert(0); }
int placeMenuQuad(POLY_FT4 *p, MenuDrawRect *r, MenuEntry8 *e, int i) { assert(0); }
int clipMenuRectangle(MenuDrawRect *r, MenuEntry16 *entry) { return 1; }
""", src[src.index("#define SCRIPT"):], """
#define PAIR(a, b) ((s32)((u16)(a) | ((u32)(u16)(b) << 16)))
int main(void) {
    u_long packets[128] = {0};
    s32 parent[] = {6, PAIR(3, 5), 2, 9, 11, PAIR(1, 6), PAIR(4, 0), 0};
    s32 child[] = {10, PAIR(2, 3), 0};
    s32 skip[] = {27, PAIR(1, 12), 0, 0, 0, 26, PAIR(1, 12), 0, 0, 0, 0, 0, 0, 2, 7, 0};
    s32 clip[] = {23, PAIR(-1, 0), 0, 0};
    s32 *list[] = {parent, child, skip, clip};
    state.list = list;
    state.packet = packets;
    for (int i = 0; i < 28; i++) {
        script.lengths[i] = menuCommandLengths[i];
        script.conditional[i] = menuCommandConditions[i];
    }
    runMenuDrawCommands(0);
    assert(!script.color && !script.x);
    state.flags = 1;
    runMenuDrawCommands(0);
    assert(!script.color && !script.x && !script.y);
    state.values[3] = 5;
    runMenuDrawCommands(0);
    assert(script.color == 9 && script.x == 2 && script.y == 3);
    assert(!script.savedX && !script.savedY);
    state.activeEntry = 1;
    parent[6] = PAIR(4, 2);
    runMenuDrawCommands(0);
#ifdef REGION_USA
    assert(script.x == 2 && script.y == 3);
#else
    assert(script.x == 4 && script.y == 6);
#endif
    runMenuDrawCommands(2);
    assert(script.color == 7 && script.extra == 0 && !links);
    script.x = script.y = 0;
    runMenuDrawCommands(3);
    assert(links == 1 && area.x == 0 && area.y == 0 && area.w == 320 && area.h == HEIGHT);
    clip[1] = PAIR(8, HEIGHT - 10);
    clip[2] = PAIR(15, 3);
    runMenuDrawCommands(3);
    assert(links == 2 && area.w == 15 && area.h == 10);
    clip[1] = PAIR(-3, -2);
    clip[2] = PAIR(8, 12);
    runMenuDrawCommands(3);
    assert(links == 3 && !area.x && !area.y && area.w == 5 && area.h == 10);
    clip[1] = PAIR(320, 0);
    runMenuDrawCommands(3);
    assert(links == 3);
    return 0;
}
""", flags=("-DREGION_" + tag, "-DHEIGHT=" + str(height)), display=False)

    def test_international_menu_draw(self):
        draw = (ROOT / "src/international/menu_draw.inc").read_text()
        for tag, period in (("USA", 60), ("EUR", 50)):
            with self.subTest(tag=tag):
                run_c("""
static void *allocResidentBytes(unsigned long);
static s32 **relocateOffsetList(void *p) { return p; }
/* Model the list links with host-width pointers. */
#undef setaddr
#undef getaddr
#define setaddr(p, a) (*(p) = (u_long)(a))
#define getaddr(p) (*(p))
u_long *ClearOTagR(u_long *p, int n) {
    assert(n == 16);
    for (int i = n - 1; i > 0; i--) p[i] = (u_long)&p[i-1];
    return p;
}
""", draw[draw.index('#include "ovl2/international_draw.h"'):draw.index("extern int menuCommandLengths")], """
static MenuDrawState state;
MenuDrawState *menuDrawState;
static void *allocResidentBytes(unsigned long bytes) {
    assert(bytes == sizeof state);
    return &state;
}
int main(void) {
    CVECTOR a = {0, 200, 47, 0}, b = {250, 0, 47, 0};
    s32 *list[1] = {0};
    short x, y;
    state.values[127] = 3;
    state.offsets[31].x = -3;
    initMenuDrawState();
    assert(state.colors[127].g == 128 && !state.values[127] && !state.offsets[31].x);
    assert(state.entries[15].index == 15 && state.smallEntries[15].index == 15);
    setMenuDrawOffset(4, -12, 91);
    getMenuDrawOffset(4, &x, &y);
    assert(x == -12 && y == 91);
    for (int i = 0; i <= PERIOD; ++i) {
        int t = i < PERIOD/2 ? PERIOD/2 - i : i - PERIOD/2;
        context.vsyncTick = i;
        pulseMenuDrawColor(5, &a, &b);
        assert(state.colors[5].r == 250*t/(PERIOD/2));
        assert(state.colors[5].g == 200 - 200*t/(PERIOD/2) && state.colors[5].b == 47);
    }
    state.flags = 2;
    bindMenuDrawList(list);
    assert(state.flags == 3 && state.list == list);
    bindMenuDrawList(0);
    assert(state.flags == 2 && !state.list);
    for (int i = 0; i < 2; i++) {
        u_long head = 42;
        context.displayBufferIndex = i;
        linkMenuDrawTable(&head);
        assert(getMenuDrawTable() == state.tables[i]);
        assert(head == (u_long)&state.tables[i][15] && state.tables[i][0] == 42);
    }
}
""", flags=("-DREGION_" + tag, f"-DPERIOD={period}"))

    def test_international_menu_borders(self):
        root = ROOT / "src/international"
        draw = (root / "menu_draw.inc").read_text()
        body = draw[draw.index("extern int menuCommandLengths"):]
        # Use host pointers for the packet cursor and supply a local scratchpad.
        body = body.replace("int drawMenuList(int packet)", "long drawMenuList(long packet)")
        body = body.replace("(int)menuDrawState->packet", "(long)menuDrawState->packet")
        body = body.replace("(MenuDrawScript *)0x1F800000", "&scratch")
        for overlay in ("ovl1", "ovl2"):
            spec = (root / overlay / "menu_draw.c").read_text().split('#include "../menu_draw.inc"')[0]
            for tag in ("USA", "EUR"):
                top = -2 if overlay == "ovl2" and tag == "EUR" else -1
                with self.subTest(overlay=overlay, tag=tag):
                    run_c(spec, """
#include "ovl2/international_draw.h"
static MenuDrawState state;
static MenuDrawScript scratch;
MenuDrawState *menuDrawState = &state;
MenuDrawScript *menuDrawScript;
static struct { int clearR, clearG, clearB; } clear = {10, 20, 30}, *displayControl = &clear;
int menuCommandLengths[28];
u8 menuCommandConditions[28];
static int links;
#undef addPrim
#define addPrim(slot, p) assert((slot) == state.ot + 15), links++
void runMenuDrawCommands(int index) {
    assert(index == 2 && menuDrawScript->blend == -1);
    assert(scratch.lengths[27] == 3 && scratch.conditional[27] == 1);
}
""", body, """
int main(void) {
    TILE tiles[2];
    u_long ot[16];
    state.ot = ot;
    state.selection = 2;
    menuCommandLengths[27] = 3;
    menuCommandConditions[27] = 1;
    assert(drawMenuList((long)tiles) == (long)(tiles + 2));
    assert(links == 2 && tiles[0].y0 == TOP && tiles[1].y0 == 511);
    assert(tiles[0].w == 320 && tiles[1].h == 4 && tiles[1].b0 == 30);
}
""", flags=("-DREGION_" + tag, f"-DTOP={top}"), display=False)

    def test_international_menu_tim(self):
        tim = (ROOT / "src/international/ovl2/menu_tim.c").read_text()
        for tag, extra_sync in (("USA", 1), ("EUR", 0)):
            with self.subTest(tag=tag):
                run_c("""
#include "psyq/libgpu.h"
/* The original calls pass addresses in PSX words. Use host-width words here. */
#define s32 long
#define u32 unsigned long
static s32 packed = 0x1A7A6C55, raw = 0x10, unknown = 9, scratch[8];
static s32 *images[] = {&packed, &packed, &unknown, &raw};
static s32 **relocateOffsetList(void *p) { return images; }
static void *allocResidentBytes(int n) { assert(n == 4 || n == 32); return scratch; }
static int syncs, clears, uploads, rewinds;
static void setResidentArenaCursor(u32 p) { assert(p == (u32)scratch); rewinds++; }
static void uploadTim(void *p) {
    assert(p == (uploads < 2 ? &scratch[uploads] : &raw));
    uploads++;
}
void *decodeUlz(const void *src, void *p) {
    assert(src == &packed);
    return (s32 *)p + 1;
}
int ClearImage2(RECT *r, u_char red, u_char g, u_char b) {
    assert(r && !red && !g && !b);
    return ++clears;
}
int DrawSync(int mode) { assert(mode == 0); return ++syncs; }
void uploadTimAt(u_long *p, short x, short y, short cx, short cy) {
    assert(p == (u_long *)scratch && x == 4 && y == -3 && cx == 7 && cy == 8);
    uploads++;
}
#include "ovl2/international_storage.h"
""", tim[tim.index("#define ULZ_MAGIC"):tim.index("extern MenuTimBatch menuTimStorage;")],
              "extern MenuTimBatch *menuTimBatch;", tim[tim.index("void initMenuTimBatch("):], """
static MenuTimBatch state;
MenuTimBatch *menuTimBatch = &state;
int main(void) {
    RECT clear = {0};
    s32 count = 4;
    initMenuTimBatch(&count, 0, 3);
    assert(!stepMenuTimBatch() && state.next == 3);
    assert(uploads == 2 && !rewinds && !syncs);
#ifdef REGION_USA
    assert(state.parity == 1);
#endif
    assert(stepMenuTimBatch());
    assert(uploads == 3 && rewinds == 1 && syncs == 1 + EXTRA_SYNC);
    initMenuTimBatch(&count, 0, 4);
    uploads = 0;
    assert(stepMenuTimBatch());
    assert(uploads == 3 && rewinds == 2 && syncs == 2 + 2 * EXTRA_SYNC);
    uploadMenuTim(images, 3, 32, 0, 0);
    uploadMenuTimAt(images, 0, 32, &clear, 4, -3, 7, 8, 1);
    assert(uploads == 5 && clears == 1 && rewinds == 4 && syncs == 3 + 2 * EXTRA_SYNC);
}
""", flags=("-DREGION_" + tag, f"-DEXTRA_SYNC={extra_sync}"), display=False)

    def test_international_card_ports(self):
        folder = ROOT / "src/international/ovl2"
        ports = (folder / "card_ports.c").read_text()
        directory = (folder / "card_directory.c").read_text()
        for tag, offset in (("USA", 0x131C), ("EUR", 0x121C)):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_card.h"
#include "psyq/kernel.h"
#include <string.h>
#include <stdio.h>
MenuSaveState state, *menuSaveState = &state;
static char menuCardDirectoryPattern[] = "bu%1d0:*.*";
static int result, opened, closed, port;
static int card_open(char *path, unsigned mode) {
    assert(path == state.saveFilePaths[port] && mode == 0x10200);
    ++opened;
    return result;
}
static int card_close(int fd) {
    assert(fd == result && state.fileDescriptor == result);
    ++closed;
    return 0;
}
static struct DIRENTRY *firstfile(char *path, struct DIRENTRY *entry) {
    assert(!strcmp(path, port ? "bu10:*.*" : "bu00:*.*"));
    strcpy(entry->name, "test");
    entry->size = 8193;
    return entry;
}
static struct DIRENTRY *nextfile(struct DIRENTRY *entry) { return 0; }
#define open card_open
#define close card_close
""", definition(ports, "int resetMenuCardPorts(void)"),
                      definition(ports, "int stopMenuCardPollingAndCheckIdle(void)"),
                      definition(directory, "int scanMenuCardDirectory(int port)"),
                      definition(directory, "int stepSaveFileCreation(int port)"), """
int main(void) {
    assert(__builtin_offsetof(MenuSaveState, pollingEnabled) == EXPECTED);
    assert(__builtin_offsetof(MenuSaveState, pollingPort) == EXPECTED + 0x2B8);
    for (port = 0; port < 2; ++port) {
        assert(resetMenuCardPorts() == 1 && state.pollingEnabled);
        assert(!stepSaveFileCreation(port) && !state.pollingEnabled);
        assert(opened == port && closed == port);
        state.pollStep[0] = 0;
        assert(scanMenuCardDirectory(port) == -1);
        state.pollStep[1] = 0;
        assert(scanMenuCardDirectory(port) == 13);
        assert(state.directoryEntryCount[port] == 1);
        assert(!strcmp(state.directoryNames[port][0], "test"));
        state.pollStep[0] = state.pollStep[1] = 0;
        result = port ? -1 : 7;
        assert(stepSaveFileCreation(port) == (port ? -1 : 1));
        assert(state.pollingEnabled && state.pollStep[0] && state.pollStep[1]);
        assert(opened == port + 1 && closed == opened);
    }
    return 0;
}
""", flags=("-DREGION_" + tag, f"-DEXPECTED={offset}"), display=False)

    def test_international_card_polling(self):
        src = (ROOT / "src/international/ovl2/card_ports.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_card.h"
MenuSaveState state, *menuSaveState = &state;
static int pending = -1, clears, loads, channel, descriptor, closed, opened;
static int TestEvent(unsigned handle) {
    assert(handle < 7);
    if (pending != (int)handle)
        return 0;
    pending = -1;
    return 1;
}
static void _card_info(int port) { channel = port; }
static void _card_clear(int port) { assert(port == channel); ++clears; }
static void _card_load(int port) { assert(port == channel); ++loads; }
static int open(char *path, unsigned flags) {
    assert(path == state.saveFilePaths[channel >> 4] && flags == 0x8001);
    ++opened;
    return descriptor;
}
static void close(int fd) { assert(fd == descriptor); ++closed; }
""", src[src.index("int resetMenuCardPorts"):src.index("void openMenuCardEvents")], """
int main(void) {
    for (int i = 0; i < 7; i++)
        state.events[i] = i;
    resetMenuCardPorts();
    for (int i = 0; i < 2; i++) {
        assert(state.pollingPort == i && getMenuCardPortStatus(i) == 5);
        updateMenuCardPortPolling();
        assert(channel == i * 16 && state.infoPollCountdown == 300);
        pending = 0;
        updateMenuCardPortPolling();
        updateMenuCardPortPolling();
        assert(clears == i + 1 && state.infoPollCountdown == 1000);
        pending = 4;
        updateMenuCardPortPolling();
        assert(state.pollStep[i] == 5 && state.infoPollCountdown == 999);
        updateMenuCardPortPolling();
        assert(loads == i + 1);
        pending = 0;
        updateMenuCardPortPolling();
        updateMenuCardPortPolling();
        descriptor = i ? -1 : 8;
        updateMenuCardPortPolling();
        assert(opened == i + 1 && closed == opened);
        assert(getMenuCardPortStatus(i) == (i ? 0x0C : 0x1C));
    }
    state.pollStep[0] = 4;
    state.infoPollCountdown = 2;
    updateMenuCardPortPolling();
    assert(state.pollStep[0] == 1 && state.infoPollCountdown == -1 && loads == 2);
    state.pollStep[0] = 3;
    state.pollEventResult[0] = 2;
    updateMenuCardPortPolling();
    assert(!state.fileOpenSucceeded[0] && getMenuCardPortStatus(0) == 1);
    assert(state.pollRetryCount[0] == 1 && state.pollingPort == 1);
    state.statusReady[0] = 1;
    assert(getMenuCardPortStatus(0) == 0);
    state.infoOrClearResult[0] = 1;
    assert(getMenuCardPortStatus(0) == 6);
    state.infoOrClearResult[0] = 0;
    state.loadResult[0] = 3;
    assert(getMenuCardPortStatus(0) == 4);
    state.loadResult[0] = 9;
    assert(getMenuCardPortStatus(0) == 0x20);
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_international_card_records(self):
        folder = ROOT / "src/international/ovl2"
        save = (folder / "card_save.c").read_text()
        transfer = (folder / "card_transfer.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_card.h"
#include <string.h>
static MenuSaveState state;
MenuSaveState *menuSaveState = &state;
static GameDisplayState display;
static DisplayControl control, *displayControl = &control;
static MenuRecords records;
#undef MENU_RECORDS
#define MENU_RECORDS (&records)
#undef strcpy
#undef sprintf
#define DISPLAY (&display)
static int mono, mixes, pending, resets, writes, reads, closes;
void setStreamMono(s32 value) { mono = value; }
void applyStreamMix(void) { ++mixes; }
int stopMenuCardPollingAndCheckIdle(void) { return 1; }
int resetMenuCardPorts(void) { ++resets; return 1; }
int pollMenuCardEvent(int port, int step) { return pending; }
static int open(char *path, unsigned flags) {
    assert(path == state.saveFilePaths[1] && (flags == 0x8001 || flags == 0x8002));
    return 7;
}
static void close(int fd) { assert(fd == 7); ++closes; }
static void write(int fd, void *p, int n) {
    assert(p == &state && fd == 7 && n == __builtin_offsetof(MenuSaveState, events));
    ++writes;
}
static void read(int fd, void *p, int n) {
    assert(p == &state && fd == 7 && n == __builtin_offsetof(MenuSaveState, events));
    ++reads;
}
""", definition(save, "void initMenuSaveAccount("),
                      definition(save, "void initMenuCardPaths("),
                      definition(save, "void restoreMenuSaveLanguage("),
                      save[save.index("void unpackMenuSaveAccount("):save.index("int stepCardFormat(")],
                      transfer[transfer.index("static inline int menuSaveChecksum"):], """
int main(void) {
    initMenuCardPaths();
#ifdef REGION_USA
    assert(sizeof(CardHeader) == 0x280 && !strcmp(state.saveFilePaths[1], "bu10:BASLUS-00972AC3NA"));
#else
    assert(sizeof(CardHeader) == 0x180 && !strcmp(state.saveFilePaths[1], "bu10:BESCESP02066AC3PAL"));
#endif
    assert(sizeof(MenuSaveAccount) == 0x424 && sizeof(MenuSaveSlot) == 0x12C);
    assert(__builtin_offsetof(MenuRecords, lastRank) == 0x3F0);
    display.profiles[5].buttons[30] = 0x700;
    initMenuSaveAccount(&state.account);
    assert(state.account.profiles[5].buttons[19] == 0x700);
    assert(state.account.cdVolume == 0xCC);
    display.missionSlot = 42;
    display.stageEntryId = 14;
    display.difficulty = 3;
    display.input.flags = 5;
    display.languageId = 8;
    display.audioFlags = 1;
    display.radarMapDisabled = 1;
    control.screenX = -5;
    records.slotEntryFlags[63] = records.stageEntryFlags[1] = records.stageOptionFlags[15] = 1;
    records.bestFrames[2][59] = 123;
    records.bestRank[3][59] = 4;
    records.lastRank[0] = 3;
    records.lastRank[59] = 7;
    records.totalMissionFrames = 2000;
    packMenuSaveAccount(5);
    packMenuSaveSlot(5);
    assert(state.slots[5].packedLastRank[29] == 0x70);
    assert(state.slots[5].packedLastRank[0] == 3 && state.slots[5].stageEntryBits[7] == 128);
    assert(state.account.stageOptionBits[1] == 128 && state.account.stageEntryBits[0] == 2);
    memset(&display, 0, sizeof(display));
    memset(&records, 0, sizeof(records));
    control.screenX = 0;
    unpackMenuSaveAccount();
    unpackMenuSaveSlot(5);
    assert(display.profiles[5].buttons[30] == 0x700 && control.screenX == -5);
    assert(display.missionSlot == 42 && display.stageEntryId == 14 && display.difficulty == 3);
    assert(display.input.flags == 5 && display.radarMapDisabled == 1 && mono && mixes == 1);
    assert(records.totalMissionFrames == 2000 && records.slotEntryFlags[63]);
    assert(records.lastRank[0] == 3 && records.lastRank[59] == 7);
    assert(records.stageEntryFlags[1] && records.stageOptionFlags[15]);
    assert(records.bestFrames[2][59] == 123 && records.bestRank[3][59] == 4);
    display.menuModeFlags = 1;
    restoreMenuSaveLanguage();
    assert(!display.languageId);
    display.menuModeFlags = 0;
    restoreMenuSaveLanguage();
    assert(display.languageId == 8);
    display.vsyncTick = 1234;
    pending = -1;
    assert(!stepMenuCardWrite(1, 1) && writes == 1 && closes == 0);
    pending = 0;
    assert(stepMenuCardWrite(1, 1) == 1 && writes == 1 && closes == 1 && resets == 1);
    assert(records.saveId == 1234 && recoverMenuSaveAccount() == 1);
    state.account.languageId = 9;
    assert(recoverMenuSaveAccount() == 2 && state.account.languageId == 8);
    state.slots[2].flags = 1;
    state.slots[5].frames = 100;
    assert(stepMenuCardRead(1, 0) == 1 && reads == 1 && closes == 2);
    assert(!getOccupiedMenuSlot(2) && !getOccupiedMenuSlot(6));
    assert(getOccupiedMenuSlot(5)->frames == 2000);
    records.saveId++;
    assert(stepMenuCardRead(1, 0) == 3);
#ifdef REGION_USA
    assert(resets == 2);
#else
    assert(resets == 1);
#endif
    state.account.languageId++;
    state.backupAccount.saveId++;
    assert(stepMenuCardRead(1, 0) == 2);
    records.bestFrames[2][59] = 456;
    records.bestRank[3][59] = 5;
    state.account.packedRanks[0][0] = 0x12;
    records.bestRank[0][0] = 1;
    mergeMenuSaveRecords();
    assert(records.bestRank[0][0] == 1 && records.bestRank[0][1] == 1);
    assert(records.bestFrames[2][59] == 123 && records.bestRank[3][59] == 5);
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_international_control_bindings(self):
        root = ROOT / "src/international/ovl2"
        bindings = (root / "menu_bindings.c").read_text()
        buttons = (root / "menu_buttons.c").read_text()
        options = (root / "menu_control_options.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_controls.h"
#define DISPLAY gameDisplayState
#define PAGE (&controls)
static MenuControls controls;
static int label, list;
static int playGameSample(int id) { return id; }
static void setMenuEntryValue(int n, int value) {}
static void setMenuDrawValue(int n, int value) {}
static void setMenuDrawOffset(int n, int x, int y) {}
static void selectMenuDrawList(int n) { list = n; }
static void clearMenuLabels(void) { label = -1; }
static void enableMenuLabel(int n, int v) { label = n; }
""", bindings[bindings.index("u8 menuControlActions[21] ="):bindings.index("MenuControlIcon menuControlIconFrames")],
                      definition(bindings, "void storeMenuBindings("),
                      definition(bindings, "void applyMenuControlProfile("),
                      definition(buttons, "int closeMenuButtonVariant("),
                      definition(options, "void drawMenuControlOptions("),
                      definition(options, "int stepMenuControlOptions("),
                      definition(options, "int beginMenuAxisEdit("), """
int main(void) {
    PadProfile *p = context.profiles;
    for (int i = 0; i < 20; i++)
        assert(menuControlBindings[menuControlActions[i]] == i + 11);
    for (int i = 0; i < 15; i++)
        controls.buttons[i] = 20;
    controls.button = 2;
    controls.buttonChoice = controls.buttons[4] = 7;
    controls.axes[0] = 6;
    controls.axes[1] = 0;
    controls.axes[2] = 8;
    controls.axes[3] = 12;
    controls.alternateSlide = 1;
    assert(closeMenuButtonVariant() == 0 && controls.buttons[4] == 7);
    assert(closeMenuButtonVariant() == 32 && controls.buttons[4] == 20);
    assert(controls.axes[0] == 12 && controls.axes[2] == 8 && controls.buttons[2] == 7);
    controls.low[1] = 17;
    controls.high[1] = 228;
    controls.sensitivity = 1;
    controls.options = 7;
    context.padInput[0].axes[1] = 133;
    p[2].options.values[1].pad[0] = 23;
    applyMenuControlProfile();
    assert(p[1].buttons[28] == 16 && p[2].buttons[28] == 16);
    assert(p[1].flags == 24 && p[2].flags == 24 && (context.input.flags & 4));
    assert(p[1].options.axis[0] == 3 && p[1].options.axis[4] == 0);
    assert(p[1].options.values[1].sensitivity == 32 && p[2].options.values[1].sensitivity == 76);
    assert(p[1].options.values[1].pad[0] == 17 && p[1].options.values[1].pad[1] == 133);
    assert(p[1].options.values[1].pad[2] == 228 && p[2].options.values[1].pad[0] == 23);
    controls.profile = 1;
    p[4].options.values[0].pad[0] = 51;
    applyMenuControlProfile();
    assert(p[4].options.values[0].pad[0] == 51 && p[4].options.values[1].pad[1] == 133);
    assert(beginMenuAxisEdit() == 1 && list == 21);
    controls.profile = 2;
    assert(beginMenuAxisEdit() == 2 && list == 21);
    controls.selection = 1;
    context.input.pressed = 4;
    assert(stepMenuControlOptions() == 2);
    context.input.pressed = 8;
    assert(stepMenuControlOptions() == 2);
    controls.selection = 2;
    context.input.pressed = 2;
    context.input.deviceKind = 16;
    assert(stepMenuControlOptions() == 0 && controls.selection == 5);
#ifdef REGION_USA
    assert(label == 55);
#else
    assert(label == 54);
#endif
    context.input.pressed = 1;
    assert(stepMenuControlOptions() == 0 && controls.selection == 2);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_option_pages(self):
        root = ROOT / "src/international/ovl2"
        options = (root / "menu_options.c").read_text()
        screen = (root / "menu_screen.c").read_text()
        settings = (root / "menu_settings.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#define DISPLAY gameDisplayState
static DisplayControl ctl, *displayControl = &ctl;
static int menuOptionIndex, menuOptionStep, menuOptionBrowsing, menuOptionOffset;
static int menuOptionLabels[5], menuOptionSlides[6];
static int menuScreenPhase, menuPreviousX, menuPreviousY;
static int menuLanguageFlash, menuLanguageOriginal, menuLanguageRow, menuLanguagePhase;
static int values[13];
int GetODE(void) { return 1; }
static int playGameSample(int id) { return id; }
static void setMenuDrawOffset(int n, int x, int y) {}
static void setMenuDrawValue(int n, int v) { values[n] = v; }
static void clearMenuLabels(void) {}
static void enableMenuLabel(int n, int v) {}
static void setMenuClearColor(int r, int g, int b) {}
static void selectMenuDrawList(int list) {}
""", definition(options, "int chooseMenuOption("),
                      definition(screen, "void resetMenuScreenItems("),
                      definition(screen, "int beginMenuScreen("),
                      definition(screen, "int adjustMenuScreen("),
                      settings[settings.index("int menuLanguageItems[5] ="):],
                      definition(settings, "\nvoid resetMenuGameItems("),
                      definition(settings, "void resetMenuLanguageItems("),
                      definition(settings, "int beginMenuLanguage("),
                      definition(settings, "int chooseMenuLanguage("), """
int main(void) {
    menuOptionStep = 1;
    context.input.pressedOrRepeat = 1;
    assert(chooseMenuOption() == 1 && menuOptionStep == 0);
#ifdef REGION_USA
    assert(menuOptionIndex == 3);
    ctl.screenY = 0;
#else
    assert(menuOptionIndex == 4);
    ctl.screenY = 16;
#endif
    context.input.pressedOrRepeat = 2;
    assert(chooseMenuOption() == 1 && menuOptionIndex == 0);
    assert(beginMenuScreen() == 2);
    menuScreenPhase = 2;
    context.input.pressedOrRepeat = 10;
    assert(!adjustMenuScreen() && ctl.screenX == 1 && (ctl.requestFlags & 2));
#ifdef REGION_USA
    assert(ctl.screenY == 1);
#else
    assert(ctl.screenY == 16);
#endif
    context.input.pressedOrRepeat = 0;
    context.input.pressed = 32;
    assert(!adjustMenuScreen() && ctl.screenX == 0 && ctl.screenY == menuPreviousY);
    context.languageId = 2;
    assert(beginMenuLanguage() == 2 && menuLanguageRow == 1);
    menuLanguagePhase = 3;
    menuLanguageRow = 3;
    assert(!chooseMenuLanguage() && context.languageId == 2 && menuLanguagePhase == 6);
    menuLanguagePhase = 3;
    context.input.pressed = 16;
    assert(!chooseMenuLanguage() && context.languageId == 4 && menuLanguagePhase == 5);
    assert(!chooseMenuLanguage() && values[4] == 1 && values[12] == 2);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_rewards(self):
        src = (ROOT / "src/international/ovl2/menu_rewards.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c(src[src.index('#include "ovl2/international_menu.h"'):src.index("#define PAGE")], """
static MenuRecords fixture;
#undef MENU_RECORDS
#define MENU_RECORDS (&fixture)
static MenuPage12 state;
MenuPage12 *menuPage12 = &state;
MenuMissionTable menuMissions;
MenuAircraft menuAircraftTable[21];
MenuLoadout menuLoadouts[21];
""", src[src.index("#define PAGE"):src.index("void requestMenuRewardImage(")], """
int main(void) {
    menuMissions.data.rows[0].index = menuMissions.data.rows[1].index = 1;
    menuMissions.data.rows[0].group = menuMissions.data.rows[1].group = 3;
    menuAircraftTable[0] = (MenuAircraft){.id = 5, .group = 3, .points = 3};
    menuAircraftTable[1] = (MenuAircraft){.id = 6, .group = 3, .points = 4};
    fixture.lastRank[1] = 1;
    collectMenuGroupAircraft(1);
    assert(state.count == 1 && state.aircraft[0] == 0);
    applyMenuAircraftUnlocks();
    assert(fixture.stageEntryFlags[5] && fixture.slotEntryFlags[5]);
    menuLoadouts[1] = (MenuLoadout){.id = 5, .guns = 1, .missiles = 1,
                                    .gunIds = {3}, .missileIds = {4}};
    applyMenuOptionUnlocks(18);
    assert(fixture.stageOptionFlags[3] && fixture.stageOptionFlags[10]);
    assert(fixture.stageOptionFlags[13] && !fixture.stageOptionFlags[11]);
    state.count = 0;
    state.mode = 1;
    fixture.stageEntryFlags[5] = fixture.slotEntryFlags[5] = 0;
    fixture.bestRank[1][1] = 1;
    collectMenuGroupAircraft(1);
    assert(!state.count);
    fixture.bestRank[0][1] = 2;
    context.menuModeFlags = 8;
    context.difficulty = 2;
    collectMenuAircraftUnlocks(99, 1);
    assert(state.count == 1 && fixture.stageEntryFlags[5] && !fixture.slotEntryFlags[5]);
    assert(fixture.stageOptionFlags[12]);
#ifdef REGION_USA
    assert(fixture.flags == 4);
#else
    assert(fixture.flags == 3);
#endif
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_build_mission_list(self):
        src = (ROOT / "src/international/ovl2/menu_mission_list.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ace3/structs.h"
#include "ovl2/international_card.h"
#include "ovl2/international_pages.h"
static GameDisplayState context;
static char *gameDisplayState = (char *)&context;
static MenuPage5 page, *menuPage5 = &page;
static MenuRecords recordsForTest;
#undef MENU_RECORDS
#define MENU_RECORDS (&recordsForTest)
static int calls;
static int menuMissionSlot(int mission) {
    ++calls;
    assert(mission == calls);
    return mission + 3;
}
""", src[src.index("#define PAGE"):src.index("int drawMenuMissionList(")],
                      src[src.index("int resetMenuMissionList("):src.index("int showMenuMissionList(")], """
int main(void) {
    context.missionSlot = 39;
    recordsForTest.bestRank[0][0] = recordsForTest.bestRank[1][37] = 1;
    recordsForTest.bestRank[3][2] = 1;
    assert(resetMenuMissionList() == 1 && buildMenuMissionList() == 2);
    assert(calls == 36 && !page.count && !page.index);

    calls = 0;
    recordsForTest.bestRank[0][1] = 1;
    recordsForTest.bestRank[1][9] = recordsForTest.bestRank[0][9] = 3;
    recordsForTest.bestRank[2][36] = 4;
    resetMenuMissionList();
    assert(buildMenuMissionList() == 2 && calls == 36);
    assert(page.count == 3 && page.index == 2);
    assert(page.missions[0] == 1 && page.missions[1] == 9 && page.missions[2] == 36);

    calls = 0;
    context.missionSlot = 0;
    for (int i = 1; i <= 36; i++)
        recordsForTest.bestRank[i % 3][i] = 1;
    resetMenuMissionList();
    assert(buildMenuMissionList() == 2 && calls == 36);
    assert(page.count == 36 && page.index == 0);
    for (int i = 0; i < 36; i++)
        assert(page.missions[i] == i + 1);
    return 0;
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_common_menu_resource_slots(self):
        src = (ROOT / "src/international/ovl2/menu_load.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_menu.h"
#include "ovl2/international_storage.h"
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
static MenuLoad load, *menuLoad = &load;
static s32 bank[13], *resources[13], *images[13][1];
#define SLOT resources
static int icons, labels, batches;
static s32 **relocateOffsetList(void *list) {
    if (list == resources)
        return resources;
    return images[(s32 *)list - bank];
}
static void copyMenuCardIcons(s32 *a, s32 *b) {
    assert(a == resources[12] && b == resources[11]);
    icons++;
}
static void bindMenuLabels(s32 *rows, s32 *text) {
    assert(rows == resources[8] && text == resources[7]);
    labels++;
}
void initMenuTimBatch(s32 *list, int bytes, int perFrame) {
    assert(list == resources[10] && bytes == 0x10000 && perFrame == 10);
    batches++;
}
""", definition(src, "int initCommonMenuAssets("), """
int main(void) {
    for (int i = 0; i < 13; i++)
        resources[i] = bank + i;
    assert(initCommonMenuAssets() == 1);
    assert(icons == 1 && labels == 1 && batches == 1);
    assert(load.common == resources && frame.labelText == resources[7]);
    assert(frame.controlProfileTims == images[6] && frame.missionTims == images[0]);
    assert(frame.aircraftLargeTims == images[1] && frame.aircraftSmallTims == images[2]);
    assert(frame.controlTimBatch == resources[4] && frame.optionTimBatch == resources[5]);
    return 0;
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_international_mission_list_input(self):
        src = (ROOT / "src/international/ovl2/menu_mission_list.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_menu.h"
#include "ovl2/international_pages.h"
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
static MenuPage5 state, *menuPage5 = &state;
static int image, cue, labels[11];
int menuMissionSlot(int mission) { return mission + 3; }
static int playGameSample(int id) { return cue = id; }
void uploadMenuTim(s32 **src, int id, int x, RECT *area, int mode) { image = id; }
void setMenuDrawValue(int id, int value) { labels[id] = value; }
static int drawMenuMissionList(int p, u_long *ot, u8 *missions, int count, int i) { return p; }
""", src[src.index("#define PAGE"):src.index("int drawMenuMissionList(")],
                      definition(src, "int chooseMenuMission("),
                      definition(src, "int acceptMenuMission("), """
int main(void) {
    state.count = 6;
    state.index = 2;
    state.missions[5] = 9;
    context.input.pressed = 512;
    assert(!chooseMenuMission());
    assert(state.index == 5 && image == 8 && cue == 61);
    assert(labels[7] == 2 && labels[8] == 1 && !labels[9] && !labels[10]);
#ifdef REGION_USA
    assert(state.flash == 29);
#else
    assert(state.flash == 24);
#endif
    context.input.pressed = 32;
    assert(chooseMenuMission() == 2 && cue == 59);
    assert(acceptMenuMission() == 4 && !context.missionSlot);
    context.input.pressed = 16;
    assert(chooseMenuMission() == 2 && cue == 60);
    assert(acceptMenuMission() == 4 && context.missionSlot == 12);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_equipment(self):
        src = (ROOT / "src/international/ovl2/menu_equipment.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include "ovl2/international_card.h"
#include "ovl2/international_equipment.h"
static MenuRecords records;
#undef MENU_RECORDS
#define MENU_RECORDS (&records)
#undef strcpy
#undef sprintf
static MenuPage2 state;
MenuPage2 *menuPage2 = &state;
static MenuWeapon menuGuns[7], menuMissiles[8];
static int cues;
static int menuMissionIndex(int slot) { return slot; }
static int playGameSample(int cue) { assert(cue == 61); return ++cues; }
static void updateMenuWeaponArrows(int gun, int missile) {}
""", src[src.index("#define PAGE"):src.index("void stepMenuWeaponLabels")],
                      definition(src, "void scaleMenuWeaponBars("),
                      definition(src, "int chooseMenuWeapons("),
                      definition(src, "int acceptMenuWeapons("), """
int main(void) {
    context.missionSlot = 19;
    buildMenuAircraftList();
    assert(context.stageEntryId == 17 && state.available[17]);
    context.missionSlot = 16;
    buildMenuAircraftList();
    assert(context.stageEntryId == 18 && state.available[18]);
    context.missionSlot = 1;
    records.slotEntryFlags[17] = records.slotEntryFlags[18] = 1;
    records.slotEntryFlags[6] = records.stageEntryFlags[2] = 1;
    buildMenuAircraftList();
    assert(!state.available[17] && !state.available[18] && context.stageEntryId == 6);
    context.menuModeFlags = 16;
    buildMenuAircraftList();
    assert(!state.available[6] && context.stageEntryId == 2);
    state.frame = 25;
    state.flags = 1;
    state.from.stats[0] = 50;
    state.target.stats[0] = 19;
    stepMenuAircraftStats();
    assert(state.current.stats[0] == 35 && state.frame == 26);
    state.frame = 50;
    stepMenuAircraftStats();
    assert(state.current.stats[0] == 19 && !state.frame && !(state.flags & 1));
    state.enabled[0][0] = state.enabled[0][2] = state.enabled[0][4] = 1;
    menuGuns[2].id = 2;
    menuGuns[2].bars[0] = 12;
    context.input.pressed = 8;
    assert(!chooseMenuWeapons() && state.selection[0] == 2 && cues == 2);
    assert(state.motion[0] == 5 && state.next[0].bars[0] == 192);
    state.blend[0] = 5;
    stepMenuWeaponStats();
    assert(state.weapon[0].id == 2 && state.weapon[0].bars[0] == 96);
    state.scroll[0] = 3;
    context.input.pressed = 4;
    assert(!chooseMenuWeapons() && !state.selection[0] && cues == 3);
    assert(state.motion[0] == 3 && state.scroll[0] == 7);
    state.selection[0] = 6;
    state.selection[1] = 2;
    assert(acceptMenuWeapons() == 4 && !context.gunId);
    assert(context.primaryWeaponId == 1 && context.alternateWeaponId == 3);
    state.selection[1] = 6;
    assert(acceptMenuWeapons() == 4 && context.alternateWeaponId == 5);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_menu_exits(self):
        pages = ROOT / "src/international/ovl2"
        two = (pages / "menu_page2.c").read_text()
        five = (pages / "menu_page5.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c('#include "ovl2/international_menu.h"',
                      two[two.index('#include "ovl2/international_equipment.h"'):two.index("int initMenuPage2(")],
                      '#include "ovl2/international_pages.h"',
                      five[five.index("extern MenuPage5"):five.index("int initMenuPage5(")],
                      definition(two, "int stepMenuPage2("),
                      definition(five, "int stepMenuPage5("), """
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
static MenuPage2 two;
MenuPage2 *menuPage2 = &two;
static MenuPage5 five;
MenuPage5 *menuPage5 = &five;
static int result, visits, started, retracted, stopped;
static int handler(void) { return result; }
static MenuPageStep handlers[] = {handler};
MenuPageStep *menuPage2Handlers[] = {handlers};
MenuPageStep *menuPage5Handlers[] = {handlers};
void startMenuPathSprites(void) { started++; }
void retractMenuPathSprites(void) { retracted++; }
void resetMenuTrack(void) { stopped++; }
void stepMenuAircraftStats(void) { visits++; }
int drawMenuEquipment(int p, u_long *ot) { return p + 1; }
void stepMenuAircraftImage(void) {}
void stepMenuWeaponStats(void) {}
void stepMenuWeaponLabels(void) {}
int drawMenuPanel(int p, int row, int active) { assert(row == 0 && active); return p + 2; }
int main(void) {
    result = 5;
    assert(stepMenuPage2() == 0 && two.step == 1 && visits == 1 && !stopped);
    two.step = 0;
    result = 4;
    assert(stepMenuPage2() == 0x100 && stopped == 1 && !retracted);
    result = 16;
    assert(stepMenuPage2() == 0x200 && stopped == 2 && visits == 1);
    five.flags = 1;
    result = 4;
    assert(stepMenuPage5() == 0x100 && !started);
    five.flags = 0;
    assert(stepMenuPage5() == 0x200 && frame.packet == 5);
#ifdef REGION_USA
    assert(started == 1 && retracted == 1);
#else
    assert(!started && !retracted);
#endif
    return 0;
}
""", flags=("-DREGION_" + tag,), display=False)

    def test_international_card_page_dispatch(self):
        src = (ROOT / "src/international/ovl2/menu_card_page.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c(src[src.index('#include "ovl2/international_card_page.h"'):src.index("int (*menuPage9Steps")], """
static MenuCardPage state;
MenuCardPage *menuCardPage = &state;
static int closed, polls, result;
static int handler(void) { return result; }
static MenuPageStep handlers[] = {handler};
MenuPageStep *menuCardHandlers[] = {handlers};
void initMenuSaveState(s32 *a, s32 *b) { assert(!a && !b); }
void enableMenuCardEvents(void) {}
void clearMenuLabels(void) {}
void updateMenuCardPortPolling(void) { polls++; }
int getMenuCardPortStatus(int port) { assert(!port); return 7; }
void setSmallMenuEntryValue(int i, int value) { assert(value == (i == 1 ? 192 : -192)); }
void closeMenuCardEventHandles(void) { closed++; }
int main(void) {
    const int codes[] = {1, 0x40, 2, 0x100, 0x10, 4, 0x80, 0x20};
    const int phase[] = {0, 0, 1, -1, 3, 2, 18, 0};
    context.vsyncTick = 3;
    for (int i = 0; i < 8; i++) {
        context.menuModeFlags = i == 1 ? 8 : i == 2 ? 16 : 0;
        assert(initMenuCardPage() == 1 && state.flags == (i == 1 || i == 2));
        result = codes[i];
        assert(stepMenuCardPage() == (i == 7 ? 0x100 : 0));
        assert(state.phase == phase[i] && state.step == (i == 0 ? 1 : i == 1 ? 2 : 0));
        assert(state.status[0] == 7 && polls == i + 1 && closed == (i == 7));
    }
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_card_slot_display_and_errors(self):
        src = (ROOT / "src/international/ovl2/menu_card_steps.c").read_text()
        for tag in ("USA", "EUR"):
            with self.subTest(tag=tag):
                run_c("""
#include <stdio.h>
#include <string.h>
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_card_page.h"
static MenuCardPage state;
MenuCardPage *menuCardPage = &state;
static MenuFrame frame;
MenuFrame *menuFrame = &frame;
MenuMissionTable menuMissions;
static MenuSaveSlot save;
static int ranks[47], labels[22], sound;
static char clockText[80];
static MenuSaveSlot *getOccupiedMenuSlot(int slot) { return slot == 2 ? &save : 0; }
void setMenuDrawValue(int i, int value) { ranks[i] = value; }
static void enableMenuLabel(int i, int value) { labels[i] = value; }
static void playGameSample(int i) { sound = i; }
int drawMenuText(int font, char *text, u_long *ot, int packet, int x, int y, int color) {
    assert(font == 5 && color == 0x808080);
    if (!packet) {
        assert(x == 100 && y == 274 && text == menuMissions.data.rows[5].name);
    } else {
        assert(x == 150 && y == 326);
        strcpy(clockText, text);
    }
    return packet + 1;
}
""", src[src.index("#define DISPLAY"):src.index("int beginMenuCardFade")],
                      definition(src, "void showMenuSlotRanks("),
                      definition(src, "void drawMenuSlotDetails("),
                      definition(src, "int waitMenuCardWriteError("), """
int main(void) {
    menuMissions.data.rows[5].name = "test";
    save.missionSlot = 5;
    save.difficulty = 2;
    save.packedLastRank[0] = 0x42;
    save.packedLastRank[1] = 0x13;
    save.packedLastRank[18] = 7;
    showMenuSlotRanks(2);
    assert(ranks[1] == 2 && ranks[3] == 1 && ranks[6] == 2);
    assert(ranks[11] == 4 && ranks[12] == 3 && ranks[13] == 1 && ranks[46] == 7);
    showMenuSlotRanks(4);
    for (int i = 11; i <= 46; i++) assert(!ranks[i]);
    drawMenuSlotDetails(4);
    assert(labels[15] && !frame.packet);
    save.frames = 108025;
    drawMenuSlotDetails(2);
    assert(frame.packet == 2 && labels[14] && !labels[12] && labels[21]);
    context.input.pressed = 32;
#ifdef REGION_USA
    assert(!strcmp(clockText, "1:00:01"));
    assert(waitMenuCardWriteError() == 16 && !sound);
#else
    assert(!strcmp(clockText, "1:12:01"));
    assert(waitMenuCardWriteError() == 4 && sound == 59);
#endif
    state.status[0] = 4;
    context.input.pressed = 0;
    assert(waitMenuCardWriteError() == 0);
    context.input.pressed = 32;
    assert(waitMenuCardWriteError() == 4 && sound == 59);
    return 0;
}
""", flags=("-DREGION_" + tag,))

    def test_international_menu_trail_voices(self):
        src = (ROOT / "src/ovl2/menu_effects.c").read_text()
        fade = definition(src, "static inline void setMenuTrailVoices(")
        functions = [definition(src, "void " + name + "(") for name in (
            "initMenuTrailVoices", "setMenuTrailState", "startMenuTrail", "fadeMenuTrailVoices",
            "retractMenuTrailAndStopVoices", "setMenuPathSpriteState",
        )]
        for region in ("USA", "EUR"):
            with self.subTest(region=region):
                run_c("""
#include "ovl2/structs.h"
static MenuEffectState effect;
static char *menuEffects = (char *)&effect;
static int cue, samples, voices, level, frames;
static int playGameSample(int sample) {
    assert(sample == cue++);
    return 17 + samples++;
}
static int setGameVoiceLevelTarget(unsigned id, int value, int ticks) {
    assert(id == 17 + voices % 5 && value == level && ticks == frames);
    ++voices;
    return 0;
}
""", fade, *functions, """
int main(void) {
    cue = 0x5D;
    initMenuTrailVoices();
    assert(voices == 5 && samples == 5 && effect.menuVoiceIndices[4] == 21);
    level = 100;
    frames = 60;
    startMenuTrail();
    assert(effect.ringState == 1 && voices == 10 && samples == 6);
    effect.ringTransitionSteps = 9;
    frames = 10;
    setMenuTrailState(2);
    assert(!effect.ringTransitionSteps && voices == 15 && samples == 6);
    level = 0;
    frames = 60;
    retractMenuTrailAndStopVoices();
    assert(effect.ringState == 3 && voices == 20 && samples == 7);
    cue = 0x62;
    level = 100;
    setMenuTrailState(1);
    level = 0;
    setMenuTrailState(3);
    setMenuTrailState(0);
    assert(voices == 30 && samples == 9 && !effect.ringState);
    level = 30;
    frames = 10;
    fadeMenuTrailVoices(level, frames);
    assert(voices == 35 && samples == 9 && !effect.ringState);
    effect.spriteTransitionSteps = 6;
    setMenuPathSpriteState(2);
    assert(effect.spriteState == 2 && !effect.spriteTransitionSteps);
    return 0;
}
""", flags=("-DREGION_" + region,), display=False)

    def test_international_replay_and_streams(self):
        replay = (ROOT / "src/ace3/object_tasks.c").read_text()
        scene = (ROOT / "src/ace3/mission_scenes.c").read_text()
        saved = replay[replay.index("static struct {\n    u16 ticks;"):replay.index("} savedDebrief;") + len("} savedDebrief;")]
        for region in ("USA", "EUR"):
            with self.subTest(region=region):
                run_c(saved, """
u8 activeMissionId;
static MissionPhaseState phase, *missionPhaseState = &phase;
static SceneObject player, *sceneObjectSlots[] = { &player };
static s32 objectSlotFlags[] = { 0x800 };
static int calculateMissionRank(void) { return 2; }
""", definition(replay, "void initDebriefReplay(void)\n{"),
                      definition(replay, "void finishDebriefReplay(void)\n{"),
                      definition(replay, "void recordDebriefEvent("),
                      definition(scene, "void selectStageStream(int mission, int slot)\n{"), """
int main(void) {
    const int save[] = {39, 58, 34}, resume[] = {58, 59, 54};
#ifdef REGION_USA
    const int extra[] = {1, 9, 13, 14, 43, 45, 47};
#endif
    ReplayData *p = &context.replay;
    context.missionSlot = 3;
    for (int i = 0; i < 3; ++i) {
        activeMissionId = save[i];
        phase.frames.word = 0x12348000 + i;
        p->samples = 300 + i;
        p->count = 6 + i;
        finishDebriefReplay();
        assert(p->rank == 2);
        activeMissionId = 3;
        initDebriefReplay();
        assert(!p->count && !p->samples && !p->frames.ticks);
        assert(p->path[0][0] == 128 && p->path[0][1] == 128);
        finishDebriefReplay();
        activeMissionId = resume[i];
        p->path[0][0] = 11;
        initDebriefReplay();
        assert(p->rank == 4 && p->mission == 3 && p->nextMissionSlot == 3);
        assert(p->frames.ticks == 0x8000 + i && phase.frames.word == 0x8000 + i);
        assert(p->samples == 300 + i && p->count == 6 + i && p->path[0][0] == 11);
    }
    activeMissionId = 17;
    initDebriefReplay();
    player.flags = 0x80;
    player.objectTypeId = 0x3F;
    p->frames.ticks = 89;
    for (int i = 0; i < 3; ++i) recordDebriefEvent(0);
    assert(!p->count);
    recordDebriefEvent(0);
    assert(p->count == 1 && p->events[0].time == 2);
    for (int i = 0; i < 2; ++i) {
        player.objectTypeId = 0x40 + i;
        recordDebriefEvent(0);
        assert(p->events[1 + i].id == 0x72 + i);
    }
    activeMissionId = 33;
    player.objectTypeId = 0x15;
    recordDebriefEvent(0);
    assert(phase.opponentScore == 1 && p->events[3].color == 1);
    for (int i = 0; i < 60; ++i) {
        int expected = i == 46 ? 1 : (i == 54 || i == 59) ? 2 : 0;
#ifdef REGION_USA
        for (int j = 0; j < 7; ++j)
            if (i == extra[j]) expected = 4 + j;
#endif
        selectStageStream(i, 3);
        assert(context.menuStreamIndex == expected);
    }
    return 0;
}
""", flags=("-DREGION_" + region,))

    def test_mission_dispatch(self):
        source = (ROOT / "src/ace3/mission_scenes.c").read_text()
        # Without a priority flag, only the listed routes initialize both outputs.
        callbacks = """
static MissionPhaseState mission, *missionPhaseState = &mission;
static int state, arg, change_route;
static const char *events;

static void event(char id) { assert(*events == id); ++events; }
void requestSceneChange(s32 a, s32 b) { event('S'); state = a; arg = b; }
void setMissionTransitionCameraMode(void) { event('P'); }
void selectStageMovie(int a, int b) { event('A'); assert(a == 9 && b == 3); }
int selectStageStream(int a, int b) { event('B'); assert(a == 9 && b == 1); return 0; }
void finishDebriefReplay(void) { event('F'); }
int resetFlightSounds(void) {
    event('R');
    if (change_route) mission.route = 0;
    return 0;
}
"""
        run_c(callbacks, definition(source, "void dispatchNextMissionScene(void)\n{"), """
typedef struct { int state, arg; const char *events; } Transition;
static const Transition routes[] = {
    [0] = {2, 2, "S"},          [1] = {0x10, 3, "AS"},
    [2] = {0x4000, 1, "BS"},    [3] = {0x400, 4, "S"},
    [4] = {0x1000000, 0, "BFRS"},
    [5] = {0x2000000, 0, "FRS"},
    [9] = {0x800000, 0, "FRS"},
};

static void check(int flags, int route, int replay) {
    int bit = flags & 1 ? 1 : flags & 2 ? 2 : flags & 4;
    Transition want;
    if (bit == 1) want = (Transition){0x80, 0, "S"};
    else if (bit == 2) want = (Transition){0x100000, 0, "S"};
    else if (bit == 4) want = (Transition){0x200000, 0, "PS"};
    else if (route <= 9 && routes[route].events) want = routes[route];
    else return;

    events = want.events;
    mission.nextPhase = 2;
    mission.movieSlot = 3;
    mission.guidanceVariant = 4;
    mission.streamSlot = 1;
    mission.currentPhase = 99;
    mission.dispatchCount = flags;
    mission.route = route;
    mission.pendingFlags = flags;
    context.missionSlot = 9;
    context.replay.nextMissionSlot = replay;
    context.stageEntryId = context.returnSceneIndex = 0;
    context.gunId = context.primaryWeaponId = context.alternateWeaponId = 0;
    dispatchNextMissionScene();

    int restore = !bit && route == 5;
    int special = restore && replay == 54 && !change_route;
    assert(!*events && state == want.state && arg == want.arg);
    assert(mission.dispatchCount == (flags + 1) % 256 && mission.pendingFlags == (flags ^ bit));
    assert(mission.route == (change_route ? 0 : route));
    assert(mission.currentPhase == (!bit && route == 0 ? 2 : 99));
    assert(context.returnSceneIndex == (!bit && route == 4 ? 3 : 0));
    assert(context.missionSlot == (restore ? replay : 9));
    assert(context.stageEntryId == (special ? 25 : 0));
    assert(context.gunId == (special ? 5 : 0));
    assert(context.primaryWeaponId == special && context.alternateWeaponId == special);
}

int main(void) {
    for (int flags = 0; flags < 256; ++flags)
        for (int route = 0; route < 256; ++route)
            check(flags, route, 54);
    check(0, 5, 12);
    change_route = 1;
    check(0, 5, 54);
}
""", flags=("-Wno-sometimes-uninitialized",))


if __name__ == "__main__":
    unittest.main()
