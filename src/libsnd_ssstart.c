#include "common.h"
#include "psyq/libetc.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_ssstart", func_8012D718);

extern void func_8012D718(int);

void SsStart(void)
{
    func_8012D718(1);
}

void SsStart2(void)
{
    func_8012D718(0);
}

extern InterruptHandler soundTickCallbacks[2];
extern int D_8019470C;

void func_8012D988(void)
{
    if (soundTickCallbacks[1])
        soundTickCallbacks[1]();
    soundTickCallbacks[0]();
}

void func_8012D9D4(void)
{
    if (D_8019470C == 0) {
        D_8019470C = 1;
    } else {
        D_8019470C = 0;
        soundTickCallbacks[0]();
    }
}
