#ifndef VAB_H
#define VAB_H

#include "types.h"
#include "region.h"

/* Boot program LIBSND state. The bank opener owns the slot transitions. */
enum { VAB_FREE = 0, VAB_READY = 1, VAB_PENDING = 2, VAB_SLOTS = 16 };

extern unsigned char vabState[];
extern unsigned int vabBodySize[];
extern unsigned short vabCount;
extern unsigned int vabSpuAddress[];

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

/* The selection view starts at bank. Key-off addresses voice directly. */
extern VmState bootVoiceState;

typedef int (*VabAllocator)(int size, int address, int bank);
extern int _SsVabOpenHeadWithMode(unsigned char *, short, VabAllocator, int);
extern void _spu_setInTransfer(int);

/* One VAB program record. Index selects a group of 16 tones. */
typedef struct {
    u8 tones, volume, f2, f3, pan, pad5[3], index, pad9[7];
} VmProgram;

extern VmProgram *vabProgramTables[VAB_SLOTS];
extern u8 *vabHeaders[VAB_SLOTS];
extern u16 voiceReleaseOffset;
extern u8 *vabToneTables[VAB_SLOTS];
extern s16 voiceMono;
#ifdef REGION_INTERNATIONAL
/* Cleared at voice initialization and again before checking the VAB magic. */
extern int vabResetWord;
#endif
extern s16 vabProgramLimit;
extern VmProgram *selectedPrograms;
extern u8 *selectedVabHeader;
extern u8 *selectedTones;
extern s8 voiceLimit;
extern unsigned int voiceExclusionMask;
int _SsVmVSetUp(short, short);

/* International adds one halfword per voice. Allocation and key-on use
 * the same field offsets, with 56 bytes between successive envelopes. */
enum { SOUND_VOICES = 24 };
typedef struct {
    s16 sample, f2, pitch;
    u16 envelopeLevel;
    s16 volume;
    u8 pan, padB;
    s16 trackGainIndex, note;
    s16 sequence, toneGroup, program, tone, bank;
    u8 pad1A[3], keyState;
    s16 f1E, f20, f22, f24, f26;
    u8 pad28[2];
    s16 f2A, f2C, f2E, f30, f32, f34;
#ifdef REGION_INTERNATIONAL
    s16 f36;
#endif
} SoundVoice;

extern SoundVoice soundVoices[SOUND_VOICES];
extern u16 bootVoiceIndex;
extern void _SsVmKeyOffNow(int);
extern u16 pendingKeyOnLow;
extern u16 pendingKeyOnHigh;
extern u16 voiceReverbLow;
extern u16 voiceReverbHigh;
extern u16 pendingNoiseLow;
extern u16 pendingNoiseHigh;
extern u16 pendingKeyOffLow;
extern u16 pendingKeyOffHigh;
extern u8 voiceDirty[SOUND_VOICES];
extern u16 voiceRegisters[SOUND_VOICES][8];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(VmState) == 26, "selection extent");
_Static_assert(__builtin_offsetof(VmState, bank) == 1, "selection bank");
_Static_assert(__builtin_offsetof(VmState, note) == 2, "pitch view");
_Static_assert(__builtin_offsetof(VmState, index) == 7, "program index");
_Static_assert(__builtin_offsetof(VmState, sequence) == 20, "sequence selector");
_Static_assert(__builtin_offsetof(VmState, sample) == 22, "sample identifier");
_Static_assert(__builtin_offsetof(VmState, voice) == 24, "current voice");
#ifdef REGION_INTERNATIONAL
_Static_assert(__builtin_offsetof(SoundVoice, f36) == 54, "extra voice halfword");
_Static_assert(sizeof(SoundVoice) == 56, "voice stride");
#else
_Static_assert(sizeof(SoundVoice) == 54, "voice stride");
#endif
_Static_assert(__builtin_offsetof(SoundVoice, sequence) == 16, "sequence selector");
_Static_assert(__builtin_offsetof(SoundVoice, f34) == 52, "voice field 34");
#endif

#endif
