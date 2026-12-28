#include "common.h"
#include "vab.h"

/* Pitch views begin at the note and program index in bootVoiceState. */
extern struct {
    s8 note;
    u8 pad[13], center, shift;
} bootPitch;

extern struct {
    s8 programIndex;
    u8 pad[4], tone;
} bootPitchSelection;

extern u16 soundSemitones[12], soundFineSteps[128];
u16 SsPitchFromNote(short, short, u8, u8);

u16 note2pitch(void)
{
#ifdef REGION_INTERNATIONAL
    u8 shift = bootVoiceState.shift;
    if (shift >= 128)
        shift = 127;
    return SsPitchFromNote(bootVoiceState.note, 0, bootVoiceState.center, shift);
#else
    return SsPitchFromNote(bootPitch.note, 0, bootPitch.center, bootPitch.shift);
#endif
}

u16 note2pitch2(u16 note, u16 fine)
{
    short index = bootPitchSelection.programIndex * 16 + (s8)bootPitchSelection.tone;
    u8 *tone = (u8 *)(index * 32 + (unsigned long)selectedTones);
    return SsPitchFromNote(note, fine, tone[4], tone[5]);
}

u16 SsPitchFromNote(short note, short fine, u8 center, u8 shift)
{
    short delta, octave, step;
    unsigned int pitch;

    fine += shift;
    delta = note + fine / 128 - center;
    fine %= 128;
    if (fine < 0) {
        fine += 128;
        delta += fine / 128 - 1;
    }
    octave = delta / 12 - 2;
    step = delta % 12;
    if (step < 0) {
        step += 12;
        octave--;
    }
    pitch = (soundSemitones[step] * soundFineSteps[fine]) >> 16;
    if (octave >= 0) {
        pitch = 0x3FFF;
    } else {
        pitch += 1 << (-octave - 1);
        pitch >>= -octave;
    }
    return pitch;
}
