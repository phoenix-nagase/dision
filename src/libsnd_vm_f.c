#include "common.h"
#include "vab.h"
#include "psyq/libspu.h"

extern void SpuGetVoiceEnvelope(int, short *);
extern int SpuSetNoiseVoice(int, int);
extern unsigned long SpuSetReverbVoice(long, unsigned long);
#ifdef REGION_INTERNATIONAL
extern unsigned long SpuGetReverbVoice(void);
extern unsigned long SpuGetNoiseVoice(void);
#endif
extern u32 zeroEnvelopeIndex;
extern u32 zeroEnvelopeHistory[16];
extern s8 skipSilentVoiceCleanup;
extern u16 pendingKeyOnLow, pendingKeyOnHigh, voiceReverbLow, voiceReverbHigh;
extern u16 pendingNoiseLow, pendingNoiseHigh, pendingKeyOffLow, pendingKeyOffHigh;
extern void (*D_801CEA90)(int);
extern void (*D_801CE908)(int);

void _SsVmFlush(void)
{
    int i;
    u32 silent;
    int offset;
    short *env;
    int one;
    u32 *hist;
    int pos;
    /* FAKE(asm): keep byte offsets independent of the voice number. */
    register int zero __asm__("$0");
    SpuVoiceAttr attr;
#ifdef REGION_INTERNATIONAL
    int mask;
    u32 bits, preserve;
#endif

    zeroEnvelopeIndex = (zeroEnvelopeIndex + 1) & 15;
    zeroEnvelopeHistory[zeroEnvelopeIndex] = 0;
    i = 0;
    if (voiceLimit > 0) {
        /* FAKE(asm): start the envelope byte offset from the hardware zero. */
        __asm__ ("" : "=r"(zero));
        hist = zeroEnvelopeHistory;
        one = 1;
        env = (short *)&soundVoices[0].envelopeLevel;
        offset = zero;
        do {
            SpuGetVoiceEnvelope(i, env);
            if (((SoundVoice *)((u8 *)soundVoices + offset))->envelopeLevel == 0)
                hist[zeroEnvelopeIndex] |= one << i;
            env += sizeof(SoundVoice) / sizeof(*env);
            offset += sizeof(SoundVoice);
            i++;
        } while (i < voiceLimit);
    }

    /* FAKE(asm): the callback scan also clears s1 independently of s0. */
    __asm__ ("" : "=r"(zero));
    if (!skipSilentVoiceCleanup) {
        silent = -1;
        for (i = 0; i < 15; i++)
            silent &= zeroEnvelopeHistory[i];
        for (i = 0; i < voiceLimit; i++) {
            if (silent & (1 << i)) {
                if ((s8)soundVoices[i].keyState == 2) {
                    short low, high;
                    if (i < 16) {
                        low = 1 << i;
                        high = 0;
                    } else {
                        low = 0;
                        high = 1 << (i - 16);
                    }
                    SpuSetNoiseVoice(0, ((high & 255) << 16) | low);
                }
                soundVoices[i].keyState = 0;
            }
        }
    }
    i = 0;
    pos = zero;
    pendingKeyOnLow &= ~pendingKeyOffLow;
    pendingKeyOnHigh &= ~pendingKeyOffHigh;
    for (; i < SOUND_VOICES; pos += sizeof(SoundVoice), i++) {
        if (((SoundVoice *)((u8 *)soundVoices + pos))->f1E)
            D_801CEA90(i);
        if (((SoundVoice *)((u8 *)soundVoices + pos))->f2A)
            D_801CE908(i);
    }
    for (i = 0; i < SOUND_VOICES; i++) {
        attr.mask = 0;
        attr.voice = 1 << i;
        if (voiceDirty[i] & 1) {
            attr.mask |= 3;
            attr.volume.left = ((u16 *)voiceRegisters)[i * 8 + 0];
            attr.volume.right = ((u16 *)voiceRegisters)[i * 8 + 1];
        }
        if (voiceDirty[i] & 4) {
            attr.mask |= 0x10;
            attr.pitch = ((u16 *)voiceRegisters)[i * 8 + 2];
        }
        if (voiceDirty[i] & 8) {
            attr.mask |= 0x80;
            attr.addr = ((u16 *)voiceRegisters)[i * 8 + 3] << 3;
        }
        if (voiceDirty[i] & 16) {
            attr.mask |= 0x60000;
            attr.adsr1 = ((u16 *)voiceRegisters)[i * 8 + 4];
            attr.adsr2 = ((u16 *)voiceRegisters)[i * 8 + 5];
        }
        if (attr.mask)
            SpuSetVoiceAttr(&attr);
        voiceDirty[i] = 0;
    }
    SpuSetKey(0, ((pendingKeyOffHigh & 255) << 16) | pendingKeyOffLow);
    SpuSetKey(1, ((pendingKeyOnHigh & 255) << 16) | pendingKeyOnLow);
#ifdef REGION_INTERNATIONAL
    /* Leave the voices above the sequence manager's limit untouched. */
    mask = 0xFFFFFF >> (SOUND_VOICES - voiceLimit);
    preserve = ~mask;
    bits = (((u32)voiceReverbHigh << 16) | voiceReverbLow) & mask;
    SpuSetReverbVoice(8, bits | (SpuGetReverbVoice() & preserve));
    bits = (((u32)pendingNoiseHigh << 16) | pendingNoiseLow) & mask;
    SpuSetNoiseVoice(8, bits | (SpuGetNoiseVoice() & preserve));
#else
    SpuSetReverbVoice(8, ((voiceReverbHigh & 255) << 16) | voiceReverbLow);
    SpuSetNoiseVoice(8, ((pendingNoiseHigh & 255) << 16) | pendingNoiseLow);
#endif
    pendingKeyOffLow = 0;
    pendingKeyOffHigh = 0;
    pendingKeyOnLow = 0;
    pendingKeyOnHigh = 0;
    pendingNoiseLow = 0;
    pendingNoiseHigh = 0;
}
