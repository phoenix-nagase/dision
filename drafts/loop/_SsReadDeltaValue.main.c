/* claude-sonnet-5-5, round 3 of 6: 44 word(s) differ */
#include "common.h"

typedef struct {
    unsigned char *p;
    char pad[0x84];
    int v;
    char pad2[0x20];
} SeqS;

extern SeqS *D_801CDB48[];

int _SsReadDeltaValue(short a, short b)
{
    SeqS *s;
    unsigned int c;
    unsigned int byte;

    s = D_801CDB48[a] + b;
    c = *s->p++;

    if (c == 0)
        return 0;

    if (c & 0x80) {
        c &= 0x7F;
        do {
            byte = *s->p++;
            c = (c << 7) + (byte & 0x7F);
        } while (byte & 0x80);
    }
    s->v += c * 10;
}
