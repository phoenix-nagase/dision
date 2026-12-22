#include "common.h"
#include "midi_track.h"

MidiTrack *sequenceTracks[32];

/* Cleared by _SsInit. The CDK object would emit this as COMMON. */
unsigned int soundInitRows[32][16];
