#include "common.h"
#include "vab.h"
#include "midi_track.h"

void _SsVmKeyOnNow(int unused, u16 pitch)
{
    u32 pan, lvol, rvol, left, right;
    int low, high, master;
    u16 offset;
    MidiTrack *track;

    offset = (s16)bootVoiceState.voice * 8;
    master = selectedVabHeader[24] * 0x3FFF;
    lvol = bootVoiceState.volume * master / (127 * 127);
    rvol = lvol * bootVoiceState.progVol * bootVoiceState.vol / (127 * 127);
    track = sequenceTracks[bootVoiceState.sequence & 255] + ((bootVoiceState.sequence & 0xFF00) >> 8);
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
    if (voiceMono == 1) {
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
    soundVoices[(s16)bootVoiceState.voice].pitch = pitch;
    if ((s16)bootVoiceState.voice < 16) {
        low = 1 << (s16)bootVoiceState.voice;
        high = 0;
    } else {
        low = 0;
        high = 1 << ((s16)bootVoiceState.voice - 16);
    }
    if (bootVoiceState.mode & 4) {
        voiceReverbLow |= low;
        voiceReverbHigh |= high;
    } else {
        voiceReverbLow &= ~low;
        voiceReverbHigh &= ~high;
    }
    pendingNoiseLow &= ~low;
    pendingNoiseHigh &= ~high;
    pendingKeyOnLow |= low;
    pendingKeyOnHigh |= high;
    pendingKeyOffLow &= ~pendingKeyOnLow;
    pendingKeyOffHigh &= ~pendingKeyOnHigh;
}
