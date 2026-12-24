#include "common.h"
#include "vab.h"
#include "midi_track.h"

extern short bootSequenceNumber[];

int _SsVmSetSeqVol(short sequence, u16 left, u16 right, int unused)
{
    short i;
    MidiTrack *track;
    VmTone *tone;
    int volume, toneIndex;
    u32 lvol, rvol;
    u8 pan;
    u16 l, r;

    track = sequenceTracks[sequence & 255] + ((sequence & 0xFF00) >> 8);
    track->left = left;
    track->right = right;
    if ((u16)track->left >= 127)
        track->left = 127;
    if ((u16)track->right >= 127)
        track->right = 127;

    for (i = 0; i < voiceLimit; i++) {
        if (voiceExclusionMask & (1 << i))
            continue;
        if (soundVoices[i].sequence != sequence)
            continue;
        if (soundVoices[i].bank != track->bank)
            continue;
        _SsVmVSetUp(soundVoices[i].bank, soundVoices[i].toneGroup);
        volume = soundVoices[i].volume * track->gainTable[soundVoices[i].trackGainIndex] / 127;
        lvol = selectedVabHeader[24] * 0x3FFF * volume / (127 * 127);
        toneIndex = soundVoices[i].toneGroup * 16 + soundVoices[i].tone;
        tone = (VmTone *)(toneIndex * sizeof(VmTone) + (unsigned long)selectedTones);
        rvol = lvol * selectedPrograms[soundVoices[i].program].volume * tone->volume / (127 * 127);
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
        pan = selectedPrograms[soundVoices[i].program].pan;
        if (pan < 64)
            r = r * pan / 63;
        else
            l = l * (127 - pan) / 63;
        pan = soundVoices[i].pan;
        if (pan < 64)
            r = r * pan / 63;
        else
            l = l * (127 - pan) / 63;
        if (voiceMono == 1) {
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
    MidiTrack *tracks = sequenceTracks[sequence & 0xFF];

    bootSequenceNumber[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    *left = tracks->left;
    *right = tracks->right;
    return bootSequenceNumber[0];
}

int _SsVmGetSeqLVol(int sequence)
{
    MidiTrack *tracks = sequenceTracks[sequence & 0xFF];

    bootSequenceNumber[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->left;
}

int _SsVmGetSeqRVol(int sequence)
{
    MidiTrack *tracks = sequenceTracks[sequence & 0xFF];

    bootSequenceNumber[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->right;
}

void _SsVmSeqKeyOff(short sequence)
{
    u8 ch;

    for (ch = 0; ch < voiceLimit; ch++) {
        if (!(voiceExclusionMask & (1 << ch)) && soundVoices[ch].sequence == sequence) {
            bootVoiceIndex = ch;
            _SsVmKeyOffNow(0);
        }
    }
}
