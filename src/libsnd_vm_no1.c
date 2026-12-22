#include "common.h"
#include "vab.h"
#include "midi_track.h"

extern u8 *D_801CEBCC;
extern s16 D_801CEBC0;
extern u16 D_801CE3D0, D_801CE3D2, D_801CE3D4, D_801CE3D6;
extern u16 D_801CE3D8, D_801CE3DA, D_801CEAD8, D_801CEADA;

extern int SpuSetNoiseClock(int);
extern unsigned int D_801946B8;

void vmNoiseOn(u8 ch)
{
    u32 pan, lvol, rvol, left, right;
    int low, high, master;
    short i;
    u32 voice;
    MidiTrack *track;

    track = (MidiTrack *)D_801CDB48[bootVoiceState.sequence & 255] + ((bootVoiceState.sequence & 0xFF00) >> 8);
    master = D_801CEBCC[24] * 0x3FFF;
    lvol = bootVoiceState.volume * master / (127 * 127);
    rvol = lvol * bootVoiceState.progVol * bootVoiceState.vol / (127 * 127);
    lvol = rvol;
    if (bootVoiceState.sequence != 33) {
        lvol = rvol * (u16)track->left / 127;
        rvol = rvol * (u16)track->right / 127;
    }
    pan = bootVoiceState.tpan;
    if (pan < 64) {
        left = lvol;
        right = rvol * pan / 63;
    } else {
        left = lvol * (127 - pan) / 63;
        right = rvol;
    }
    pan = bootVoiceState.progPan;
    if (pan < 64)
        right = right * pan / 63;
    else
        left = left * (127 - pan) / 63;
    pan = bootVoiceState.pan;
    if (pan < 64)
        right = pan * right / 63;
    else
        left = left * (127 - pan) / 63;
    if (D_801CEBC0 == 1) {
        if (left < right)
            left = right;
        else
            right = left;
    }
    if (bootVoiceState.sequence != 33) {
        left = left * left / 0x3FFF;
        right = right * right / 0x3FFF;
    }
    voice = ch;
    SpuSetNoiseClock((bootVoiceState.note - bootVoiceState.center) & 63);
    voiceRegisters[voice][1] = right;
    voiceRegisters[voice][0] = left;
    voiceDirty[voice] |= 3;
    if (voice < 16) {
        low = 1 << voice;
        high = 0;
    } else {
        low = 0;
        high = 1 << (voice - 16);
    }
    soundVoices[ch].f4 = 10;
    for (i = 0; i < D_801CEBD4; i++) {
        if (!(D_801946B8 & (1 << i)))
            soundVoices[i].f1D &= 1;
    }
    soundVoices[ch].f1D = 2;
    D_801CE3D0 |= low;
    D_801CE3D2 |= high;
    D_801CEAD8 &= ~D_801CE3D0;
    D_801CEADA &= ~D_801CE3D2;
    if (bootVoiceState.mode & 4) {
        D_801CE3D4 |= low;
        D_801CE3D6 |= high;
    } else {
        D_801CE3D4 &= ~low;
        D_801CE3D6 &= ~high;
    }
    D_801CE3D8 = low;
    D_801CE3DA = high;
}
