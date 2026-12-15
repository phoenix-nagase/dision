/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 7 word(s) differ */
#include "common.h"

typedef struct {
    int x;
    int y;
    int z;
} TransVec;

typedef struct {
    char pad[0x14];
    TransVec t;
} TransMat;

TransMat *TransMatrix(TransMat *m, TransVec *v)
{
    m->t = *v;
    return m;
}
