#include "common.h"

u8 *selectedVabHeader;
u8 *selectedTones;
s8 voiceLimit;
#ifdef REGION_INTERNATIONAL
int vabResetWord;
#endif

/* GCC allocates tentative definitions in first declaration order. Check
 * the types after the definitions so the reset word follows the limit. */
#include "vab.h"
