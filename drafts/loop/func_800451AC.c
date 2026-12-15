/* z-ai/glm-5.3-flash, round 5 of 7: 5 word(s) differ */
#include "common.h"

typedef struct { short m[3][3]; } MATRIX;
typedef struct { long vx, vy, vz; } VECTOR;

extern void func_80030778(VECTOR *v1, VECTOR *v2);
extern void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);

int func_800451AC(VECTOR *a, VECTOR *b, VECTOR *c)
{
    MATRIX m;
    int pad[2];

    func_80030778((VECTOR *)((int *)a + 4), (VECTOR *)&m);
    ApplyMatrixLV(&m, b, c);

    c->vx += a->vx;
    c->vy += a->vy;
    c->vz += a->vz;

    return 0;
}
