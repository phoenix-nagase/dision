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
        source = (ROOT / "src/international/psy.c").read_text()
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
        source = (ROOT / "src/ace3/game_800399D4.c").read_text()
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
                      definition(source, "void updateTargetHud(void)\n{"), check,
                      flags=("-D" + release,))

    def test_stream_deadline(self):
        source = (ROOT / "src/ace3/game_80028848.c").read_text()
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
        source = (ROOT / "src/ace3/game_8002A2C0.c").read_text()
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
        source = (ROOT / "src/ace3/game_8002A2C0.c").read_text()
        tables = (ROOT / "src/ace3/tracked_voices.c").read_text().replace('#include "common.h"', '')
        helpers = """
static TrackedSlot trackedSlots[4];
static Unk800BCE4C object, *sceneObjectSlots[] = {&object};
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
        source = (ROOT / "src/ace3/game_80028848.c").read_text()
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
        source = (ROOT / "src/ovl1/game_800CC5D8.c").read_text()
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
    context.f39C = context.f95A = 9;
    context.menuRecordBlock.reopenFlags = 3;
    updateAccountNameConfirmation();
    assert(!resets && !profiles && !sample);
    context.input.pressed = 0x10;
    updateAccountNameConfirmation();
    assert(!strcmp(context.playerName, "AC") && menu.page == 2);
    assert(resets == 1 && sample == 0x59 && context.menuRecordBlock.reopenFlags == 2);
#ifdef REGION_JPN
    assert(profiles == 1 && context.input.flags == 0x11);
    assert(context.f39C == 1 && context.f95A == 0);
#else
    assert(!profiles && context.input.flags == 0x14);
    assert(context.f39C == 9 && context.f95A == 9);
#endif
}
"""
        for release in ("REGION_JPN", "REGION_JPN1"):
            with self.subTest(release=release):
                run_c(helpers, update, check, flags=("-D" + release,))

    def test_map_intro_input(self):
        source = (ROOT / "src/ovl2/game_800FE1E8.c").read_text()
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
        source = (ROOT / "src/ovl4/game_800CE0C0.c").read_text()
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

    def test_regional_rendering(self):
        source = (ROOT / "src/ace3/game_8005F124.c").read_text()
        packets = source[source.index("typedef struct {"):source.index("extern AxisFilter")]
        fixtures = """
static Unk800BCE54_28 camera;
static StageScene scene = {.activeCamera = &camera}, *stageScene = &scene;
static Unk800BCE4C objects[32], *sceneObjectSlots[32], *extendedSceneObjects[32];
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
    Unk80067380 entries[7];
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
    Unk80063E4C hud = {.groundY = 8192};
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
                      definition(source, "Unk80067380 *appendExtendedSceneObjects("),
                      definition(source, "int countBallisticFallFrames("),
                      definition(source, "void drawBallisticImpactMarker("), check,
                      flags=(f"-DREGION_{region}", f"-DCENTER={center}", f"-DINTL={intl}"))

    def test_international_hud_name(self):
        src = (ROOT / "src/ace3/game_800399D4.c").read_text()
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

    def test_camera_offsets(self):
        source = (ROOT / "src/ace3/game_80068454.c").read_text()
        globals_c = """
static StageScene stage, *stageScene = &stage;
static Unk800BCE54_28 camera;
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

    def test_mission_dispatch(self):
        source = (ROOT / "src/ace3/game_80032518.c").read_text()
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
        run_c(callbacks, definition(source, "void dispatchNextMissionScene("), """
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
    context.stageEntryId = context.f3A0 = 0;
    context.gunId = context.primaryWeaponId = context.alternateWeaponId = 0;
    dispatchNextMissionScene();

    int restore = !bit && route == 5;
    int special = restore && replay == 54 && !change_route;
    assert(!*events && state == want.state && arg == want.arg);
    assert(mission.dispatchCount == (flags + 1) % 256 && mission.pendingFlags == (flags ^ bit));
    assert(mission.route == (change_route ? 0 : route));
    assert(mission.currentPhase == (!bit && route == 0 ? 2 : 99));
    assert(context.f3A0 == (!bit && route == 4 ? 3 : 0));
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
