#include "common.h"
#include "midi_track.h"
#include "vab.h"

void _SsVmDoAllocate(void);
void vmNoiseOn(u8);
u16 note2pitch2(u16, u16);
void _SsVmKeyOnNow(int, u16);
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

    if (soundManagerBusy == 1)
        return -1;
    soundManagerBusy = 1;
    if ((u16)ch >= SOUND_VOICES || _SsVmVSetUp(bank, prog)) {
        soundManagerBusy = 0;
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
    bootVoiceState.progVol = selectedPrograms[prog].volume;
    bootVoiceState.progPan = selectedPrograms[prog].pan;
    bootVoiceState.count = selectedPrograms[prog].tones;
    toneIndex = bootVoiceState.index * 16 + bootVoiceState.tone;
    t = (VmTone *)(toneIndex * sizeof(VmTone) + (unsigned long)selectedTones);
    bootVoiceState.priority = t->priority;
    bootVoiceState.sample = t->sample;
    bootVoiceState.vol = t->volume;
    bootVoiceState.tpan = t->pan;
    bootVoiceState.center = t->center;
    bootVoiceState.shift = t->shift;
    bootVoiceState.mode = t->mode;
    if (bootVoiceState.sample == 0) {
        soundManagerBusy = 0;
        return -1;
    }
    bootVoiceState.voice = ch;
    soundVoices[ch].sequence = 33;
    soundVoices[ch].bank = bank;
    index = bootVoiceState.index;
    soundVoices[ch].program = prog;
    soundVoices[ch].toneGroup = index;
    soundVoices[ch].sample = bootVoiceState.sample;
    toneId = bootVoiceState.tone;
    soundVoices[ch].note = note;
    soundVoices[ch].keyState = 1;
    soundVoices[ch].f2 = 0;
    soundVoices[ch].tone = toneId;
#ifdef REGION_INTERNATIONAL
    soundVoices[ch].f36 = (s8)(u8)bootVoiceState.volume;
#endif
    _SsVmDoAllocate();
    if (bootVoiceState.sample == 255)
        vmNoiseOn(ch);
    else
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    soundManagerBusy = 0;
    return ch;
}

int SsUtKeyOffV(s16 ch)
{
    int result;

    if (soundManagerBusy == 1) {
        result = -1;
    } else {
        soundManagerBusy = 1;
        if ((u16)ch >= SOUND_VOICES) {
            soundManagerBusy = 0;
            result = -1;
        } else {
            bootVoiceIndex = ch;
            _SsVmKeyOffNow(0);
            soundManagerBusy = 0;
            result = 0;
        }
    }
    return result;
}
