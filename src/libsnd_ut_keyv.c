#include "common.h"
#include "vab.h"

typedef struct {
    u8 priority, mode, volume, pan, center, shift, pad[16];
    s16 sample;
    u8 rest[8];
} VmTone;
typedef struct {
    s8 count, bank, note, fine, volume, pan, prog, index;
    s8 f8, f9, progVol, progPan, tone, vol, tpan, priority;
    s8 center, shift, mode, pad;
    s16 sequence, sample;
    u16 voice;
} VmState;
extern int D_801CDB3C;
void _SsVmDoAllocate(void);
void vmNoiseOn(u8);
u16 note2pitch2(u16, u16);
void _SsVmKeyOnNow(int, u16);
/* The selection view starts at bank. Key-off addresses voice directly. */
extern VmState bootVoiceState;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(VmProgram) == 16, "program stride");
_Static_assert(sizeof(VmTone) == 32, "tone stride");
_Static_assert(__builtin_offsetof(VmTone, sample) == 22, "sample number");
_Static_assert(__builtin_offsetof(VmState, voice) == 24, "voice selector");
#endif

s16 SsUtKeyOnV(short ch, short bank, short prog, short tone, short note, short fine, short left, short right)
{
    VmTone *t;
    s16 index, toneId;
    s16 toneIndex;

    if (D_801CDB3C == 1)
        return -1;
    D_801CDB3C = 1;
    if ((u16)ch >= SOUND_VOICES || _SsVmVSetUp(bank, prog)) {
        D_801CDB3C = 0;
        return -1;
    }
    bootVoiceState.sequence = 33;
    bootVoiceState.note = note;
    bootVoiceState.fine = fine;
    bootVoiceState.tone = tone;
    if (left == right) {
        bootVoiceState.pan = 64;
        bootVoiceState.volume = left;
    } else if (left > right) {
        bootVoiceState.pan = right * 64 / left;
        bootVoiceState.volume = left;
    } else {
        bootVoiceState.pan = 127 - left * 64 / right;
        bootVoiceState.volume = right;
    }
    bootVoiceState.progVol = D_801CEBC4[prog].volume;
    bootVoiceState.progPan = D_801CEBC4[prog].pan;
    bootVoiceState.count = D_801CEBC4[prog].tones;
    toneIndex = bootVoiceState.index * 16 + bootVoiceState.tone;
    t = (VmTone *)(toneIndex * sizeof(VmTone) + (unsigned long)D_801CEBD0);
    bootVoiceState.priority = t->priority;
    bootVoiceState.sample = t->sample;
    bootVoiceState.vol = t->volume;
    bootVoiceState.tpan = t->pan;
    bootVoiceState.center = t->center;
    bootVoiceState.shift = t->shift;
    bootVoiceState.mode = t->mode;
    if (bootVoiceState.sample == 0) {
        D_801CDB3C = 0;
        return -1;
    }
    bootVoiceState.voice = ch;
    soundVoices[ch].sequence = 33;
    soundVoices[ch].f18 = bank;
    index = bootVoiceState.index;
    soundVoices[ch].f14 = prog;
    soundVoices[ch].f12 = index;
    soundVoices[ch].f0 = bootVoiceState.sample;
    toneId = bootVoiceState.tone;
    soundVoices[ch].fE = note;
    soundVoices[ch].f1D = 1;
    soundVoices[ch].f2 = 0;
    soundVoices[ch].f16 = toneId;
    _SsVmDoAllocate();
    if (bootVoiceState.sample == 255)
        vmNoiseOn(ch);
    else
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    D_801CDB3C = 0;
    return ch;
}

int SsUtKeyOffV(s16 ch)
{
    int result;

    if (D_801CDB3C == 1) {
        result = -1;
    } else {
        D_801CDB3C = 1;
        if ((u16)ch >= SOUND_VOICES) {
            D_801CDB3C = 0;
            result = -1;
        } else {
            D_801CEBF0 = ch;
            _SsVmKeyOffNow(0);
            D_801CDB3C = 0;
            result = 0;
        }
    }
    return result;
}
