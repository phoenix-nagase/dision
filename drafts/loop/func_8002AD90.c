/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'CdControlB' [-Werror,-Wi */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

int D_800BCBA8;

int func_8002AD90(int mode, char *buf, char *dest)
{
    unsigned char result[8];

    do {
    } while (!CdControlB(2, buf, (char *)(D_800BCBA8 + 0x28)));
    do {
    } while (!CdRead(mode, dest, 0x80));
    CdReadSync(0, result);
    return 1;
}
