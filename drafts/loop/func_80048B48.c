/* z-ai/glm-5.3-flash, round 6 of 7: size differs: retail 148, built 168 (36 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

typedef struct {
    short tag;
    unsigned char a;
    unsigned char b;
    short c;
} Rec;

extern unsigned char *D_800BCF1C;
extern Rec *D_800BCEE0;
extern int func_8005E460(int, int, int);

int func_80048B48(void)
{
    Rec *r;
    int i;

    for (i = 0; i < 0x20; i++) {
        r = &D_800BCEE0[D_800BCF1C[i]];
        while (r->tag != 0) {
            func_8005E460(r->a, r->b, r->c);
            r++;
        }
    }
    return 0;
}
