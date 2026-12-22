#include "common.h"
#include "vab.h"
#include "midi_track.h"

extern u8 *D_801CEBCC;
extern s16 D_801CEBC0;
extern u16 D_801CE3D0, D_801CE3D2, D_801CE3D4, D_801CE3D6;
extern u16 D_801CE3D8, D_801CE3DA, D_801CEAD8, D_801CEADA;

void _SsVmKeyOnNow(int unused, u16 pitch)
{
    u32 pan, lvol, rvol, left, right;
    int low, high, master;
    u16 offset;
    MidiTrack *track;

    offset = (s16)bootVoiceState.voice * 8;
    master = D_801CEBCC[24] * 0x3FFF;
    lvol = bootVoiceState.volume * master / (127 * 127);
    rvol = lvol * bootVoiceState.progVol * bootVoiceState.vol / (127 * 127);
    track = (MidiTrack *)D_801CDB48[bootVoiceState.sequence & 255] + ((bootVoiceState.sequence & 0xFF00) >> 8);
    lvol = rvol;
    if (bootVoiceState.sequence != 33) {
        lvol = rvol * (u16)track->left / 127;
        rvol = rvol * (u16)track->right / 127;
    }
    pan = (u8)bootVoiceState.tpan;
    if (pan < 64) {
        left = lvol;
        right = rvol * pan / 63;
    } else {
        left = lvol * (127 - pan) / 63;
        right = rvol;
    }
    pan = (u8)bootVoiceState.progPan;
    if (pan < 64)
        right = right * pan / 63;
    else
        left = left * (127 - pan) / 63;
    pan = (u8)bootVoiceState.pan;
    if (pan < 64)
        right = right * pan / 63;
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
    ((u16 *)voiceRegisters)[offset + 2] = pitch;
    ((u16 *)voiceRegisters)[offset] = left;
    ((u16 *)voiceRegisters)[offset + 1] = right;
    voiceDirty[(s16)bootVoiceState.voice] |= 7;
    soundVoices[(s16)bootVoiceState.voice].f4 = pitch;
    if ((s16)bootVoiceState.voice < 16) {
        low = 1 << (s16)bootVoiceState.voice;
        high = 0;
    } else {
        low = 0;
        high = 1 << ((s16)bootVoiceState.voice - 16);
    }
    if (bootVoiceState.mode & 4) {
        D_801CE3D4 |= low;
        D_801CE3D6 |= high;
    } else {
        D_801CE3D4 &= ~low;
        D_801CE3D6 &= ~high;
    }
    D_801CE3D8 &= ~low;
    D_801CE3DA &= ~high;
    D_801CE3D0 |= low;
    D_801CE3D2 |= high;
    D_801CEAD8 &= ~D_801CE3D0;
    D_801CEADA &= ~D_801CE3D2;
}
