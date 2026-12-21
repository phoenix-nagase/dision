#include "common.h"

/* 8002F9AC initializes three channels and two effect states per slot.
 * The last four parameters are read as bytes at even offsets. */
typedef struct {
    u8 samples[3];
    u8 alternate[2];
    u8 levelThreshold;
    s16 distanceLimit;
    u8 counts[4];
    u8 parameters[8];
} TrackedVoicePreset;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TrackedVoicePreset) == 20, "tracked voice preset stride");
#endif

TrackedVoicePreset trackedVoicePresets[] = {
    {{4, 6, 8}, {1, 2}, 16, 1024, {40, 60, 100, 70}, {0, 16, 0, 1, 0, 8, 0, 2}},
    {{91, 91, 8}, {88, 88}, 16, 1024, {40, 60, 100, 70}, {0, 16, 0, 1, 0, 8, 0, 2}},
    {{92, 93, 8}, {1, 2}, 16, 1024, {40, 60, 100, 70}, {0, 16, 0, 1, 0, 8, 0, 2}},
    {{94, 95, 8}, {102, 102}, 16, 1024, {40, 60, 100, 70}, {0, 16, 0, 1, 0, 8, 0, 2}},
    {{96, 97, 8}, {89, 89}, 16, 1024, {40, 60, 100, 70}, {0, 16, 0, 1, 0, 8, 0, 2}},
};

u8 trackedVoiceByType[48] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 4,
    0, 4, 4, 2, 2, 4, 4, 0, 4, 4, 4, 2, 4, 3, 0, 0,
};
