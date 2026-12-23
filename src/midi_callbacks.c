#include "common.h"

/* The boot sequence reader calls the first five slots. The remaining
 * SDK slots are guest addresses with no established boot handlers. */
typedef struct {
    void (*noteOn)(s16, s16, u8, u8);
    void (*programChange)(s16, s16, u8);
    void (*pitchBend)(s16, s16);
    void (*metaEvent)(s16, s16, u8);
    void (*controlChange)(s16, s16, u8);
    u32 otherControls[12];
    u32 dataEntry[20];
} MidiCallbacks;

#if defined(__clang__) && __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(MidiCallbacks, controlChange) == 0x10, "control dispatch");
_Static_assert(__builtin_offsetof(MidiCallbacks, dataEntry) == 0x44, "data entry dispatch");
_Static_assert(sizeof(MidiCallbacks) == 0x94, "MIDI callback storage");
#endif

MidiCallbacks SsFCALL;
