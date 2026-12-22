#include "common.h"
#include "vab.h"
#include "midi_track.h"

extern unsigned int D_801946B8;
extern short D_801CEBEC[];
extern u8 *D_801CEBCC;
extern s16 D_801CEBC0;

int _SsVmSetSeqVol(short sequence, u16 left, u16 right, int unused)
{
    short i;
    MidiTrack *track;
    VmTone *tone;
    int volume, toneIndex;
    u32 lvol, rvol;
    u8 pan;
    u16 l, r;

    track = (MidiTrack *)D_801CDB48[sequence & 255] + ((sequence & 0xFF00) >> 8);
    track->left = left;
    track->right = right;
    if ((u16)track->left >= 127)
        track->left = 127;
    if ((u16)track->right >= 127)
        track->right = 127;

    for (i = 0; i < D_801CEBD4; i++) {
        if (D_801946B8 & (1 << i))
            continue;
        if (soundVoices[i].sequence != sequence)
            continue;
        if (soundVoices[i].f18 != track->bank)
            continue;
        _SsVmVSetUp(soundVoices[i].f18, soundVoices[i].f12);
        volume = soundVoices[i].f8 * track->f60[soundVoices[i].fC] / 127;
        lvol = D_801CEBCC[24] * 0x3FFF * volume / (127 * 127);
        toneIndex = soundVoices[i].f12 * 16 + soundVoices[i].f16;
        tone = (VmTone *)(toneIndex * sizeof(VmTone) + (unsigned long)D_801CEBD0);
        rvol = lvol * D_801CEBC4[soundVoices[i].f14].volume * tone->volume / (127 * 127);
        lvol = rvol * (u16)track->left / 127;
        rvol = rvol * (u16)track->right / 127;
        pan = tone->pan;
        if (pan < 64) {
            l = lvol;
            r = rvol * pan / 63;
        } else {
            l = lvol * (127 - pan) / 63;
            r = rvol;
        }
        pan = D_801CEBC4[soundVoices[i].f14].pan;
        if (pan < 64)
            r = r * pan / 63;
        else
            l = l * (127 - pan) / 63;
        pan = soundVoices[i].fA;
        if (pan < 64)
            r = r * pan / 63;
        else
            l = l * (127 - pan) / 63;
        if (D_801CEBC0 == 1) {
            if (l < r)
                l = r;
            else
                r = l;
        }
        l = l * l / 0x3FFF;
        r = r * r / 0x3FFF;
        ((u16 *)voiceRegisters)[i * 8] = l;
        ((u16 *)voiceRegisters)[i * 8 + 1] = r;
        voiceDirty[i] |= 3;
    }
    return sequence;
}

int _SsVmGetSeqVol(int sequence, short *left, short *right)
{
    MidiTrack *tracks = (MidiTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    *left = tracks->left;
    *right = tracks->right;
    return D_801CEBEC[0];
}

int _SsVmGetSeqLVol(int sequence)
{
    MidiTrack *tracks = (MidiTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->left;
}

int _SsVmGetSeqRVol(int sequence)
{
    MidiTrack *tracks = (MidiTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->right;
}

void _SsVmSeqKeyOff(short sequence)
{
    u8 ch;

    for (ch = 0; ch < D_801CEBD4; ch++) {
        if (!(D_801946B8 & (1 << ch)) && soundVoices[ch].sequence == sequence) {
            D_801CEBF0 = ch;
            _SsVmKeyOffNow(0);
        }
    }
}
