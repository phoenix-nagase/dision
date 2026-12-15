/* claude-sonnet-5-5, round 1 of 4: size differs: retail 32, built 28 (3 word(s) differ word by word) (retail has 4 byte(s) of padding a */
#include "common.h"

extern unsigned char *D_801948D8;

void SpuGetVoiceEnvelope(int voice, unsigned short *env)
{
    *env = *(unsigned short *)(D_801948D8 + (voice << 4) + 0xC);
}
