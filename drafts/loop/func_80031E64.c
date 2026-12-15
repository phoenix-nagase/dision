/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'func_80038C28' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

typedef struct {
    int pad[2];
    u8 *arr[1];
} D_800BCEAC_t;

D_800BCEAC_t *D_800BCEAC;

void func_80031E64(int idx)
{
    func_80054EBC(D_800BCEAC->arr[idx]);
    func_80038C28();
}
