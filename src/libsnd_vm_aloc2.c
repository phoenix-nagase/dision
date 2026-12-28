#include "common.h"
#include "vab.h"

extern u32 zeroEnvelopeHistory[16];

/* ALIAS: the last two halfwords of bootVoiceState. The sample
 * address lookup uses both fields through the same pointer. */
typedef struct {
    s16 sample;
    u16 voice;
} SampleSelection;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SampleSelection) == 4, "sample selection");
_Static_assert(__builtin_offsetof(VmState, sample) + __builtin_offsetof(SampleSelection, voice)
               == __builtin_offsetof(VmState, voice), "voice follows sample");
#endif

void _SsVmDoAllocate(void)
{
    int i;
    s16 offset;
    /* FAKE(asm): Sign-extend the register offset through a0. */
    register int shift __asm__("$4");
    SampleSelection *selection;
    u16 *tone;
    int delta;
    u16 word;
    /* FAKE(asm): Keep the first ADSR register address in a1. */
    register u16 *dest __asm__("$5");
    u16 adsr2;
    s16 release;
    /* FAKE(asm): Assemble the release halfword in v1. */
    register u16 value __asm__("$3");
    /* FAKE(asm): Address the ADSR pair through v0. */
    register u16 *pair __asm__("$2");

    offset = bootVoiceState.voice * 8;
    soundVoices[(s16)bootVoiceState.voice].envelopeLevel = 0x7FFF;
    for (i = 0; i < 16; i++)
        zeroEnvelopeHistory[i] &= ~(1u << (s16)bootVoiceState.voice);

    /* The final two halfwords of each program hold paired sample addresses. */
    selection = (SampleSelection *)&bootVoiceState.sample;
    if ((selection->sample & 1) > 0)
        ((u16 *)voiceRegisters)[offset + 3] =
            ((u16 *)&selectedPrograms[(selection->sample - 1) / 2])[6];
    else
        ((u16 *)voiceRegisters)[offset + 3] =
            ((u16 *)&selectedPrograms[(selection->sample - 1) / 2])[7];
    voiceDirty[(s16)selection->voice] |= 8;

    /* FAKE(asm): Publish the sample address before selecting the tone. */
    __asm__ volatile("" : : : "memory");
    shift = (unsigned)offset << 16;
    delta = shift >> 15;
    tone = (u16 *)((bootVoiceState.index * 16 + bootVoiceState.tone) *
                   sizeof(VmTone) + (unsigned long)selectedTones);
    word = tone[8];
    /* FAKE(asm): Load ADSR1 before forming the base in a1. */
    __asm__ ("" : : "r"(word) : "$5");
    dest = (u16 *)voiceRegisters + 4;
    *(u16 *)((u8 *)voiceRegisters + 8 + delta) = word;

    adsr2 = tone[9];
    release = (adsr2 & 31) + voiceReleaseOffset;
    adsr2 &= 0xFFE0;
    if (release >= 32)
        release = 31;
    value = release | adsr2;
    /* FAKE(asm): Finish ADSR2 before adding the byte offset. */
    __asm__ ("" : "=r"(dest) : "0"(dest), "r"(value));
    pair = (u16 *)((u8 *)dest + delta);
    pair[1] = value;
    voiceDirty[(s16)bootVoiceState.voice] |= 0x30;
}
