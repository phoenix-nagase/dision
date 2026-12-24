#include "common.h"
#include "ace3/structs.h"

FlightAudio flightAudio;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(FlightAudio) == 16, "flight audio state");
_Static_assert(__builtin_offsetof(FlightAudio, throttle) == 8, "throttle offset");
_Static_assert(__builtin_offsetof(FlightAudio, retainedPitchRate) == 12, "last signed input");
#endif
