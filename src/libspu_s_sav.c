#include "common.h"
#include "psyq/libspu.h"

extern int spuEnvironment;
extern volatile int spuRequestMask;
extern volatile unsigned short spuBufferedRegisterBase[];
extern volatile unsigned short *spuRegs;

int _SpuSetAnyVoice(int mode, int voice, int low, int high)
{
    /* FAKE(asm): the shared high-first read takes its base in a0. */
    register volatile unsigned short *base __asm__("$4");
    unsigned int mask;
    unsigned int upper;
    unsigned int lower;
    /* FAKE(asm): hold the voice bits in a1 until the base selection. */
    register int argument __asm__("$5") = voice;
    unsigned int current;
    int buffered;

    /* FAKE(asm): Save mode before the environment load. */
    __asm__ ("" : : "r"(mode) : "memory");
    buffered = spuEnvironment & 1;
    /* FAKE(asm): Move the mask in the branch delay slot and free a0. */
    __asm__ ("" : "=r"(argument) : "0"(argument), "r"(buffered) : "$4");
    mask = argument;

    if (buffered) {
        base = spuBufferedRegisterBase;
    } else {
        base = spuRegs;
    }
    /* FAKE(asm): Keep the two register reads on the common path. */
    __asm__ ("" : "=r"(base) : "0"(base));
    upper = base[high];
    /* FAKE(asm): Read the upper half before computing the lower address. */
    __asm__ ("" : : : "memory");
    lower = base[low];
    upper = (upper & 0xFF) << 16;

    /* FAKE(asm): Compute the two offsets again in each update path. */
    __asm__ ("" : "=r"(low), "=r"(high) : "0"(low), "1"(high) : "memory");
    /* FAKE(asm): Finish the shift before loading the shared one into t3. */
    __asm__ ("" : "=r"(upper) : "0"(upper) : "$11");
    current = lower | upper;
    switch (mode) {
    case 1:
        if (spuEnvironment & 1) {
            spuBufferedRegisterBase[low] |= mask;
            spuBufferedRegisterBase[high] |= (mask >> 16) & 0xFF;
            spuRequestMask |= 1 << ((low - 0xC6) >> 1);
        } else {
            spuRegs[low] |= mask;
            spuRegs[high] |= (mask >> 16) & 0xFF;
        }
        current |= mask & 0xFFFFFF;
        break;
    case 0:
        if (spuEnvironment & 1) {
            spuBufferedRegisterBase[low] &= ~mask;
            spuBufferedRegisterBase[high] &= ~((mask >> 16) & 0xFF);
            spuRequestMask |= 1 << ((low - 0xC6) >> 1);
        } else {
            spuRegs[low] &= ~mask;
            spuRegs[high] &= ~((mask >> 16) & 0xFF);
        }
        current &= ~(mask & 0xFFFFFF);
        break;
    case 8:
        if (spuEnvironment & 1) {
            spuBufferedRegisterBase[low] = mask;
            spuBufferedRegisterBase[high] = (mask >> 16) & 0xFF;
            spuRequestMask |= 1 << ((low - 0xC6) >> 1);
        } else {
            spuRegs[low] = mask;
            spuRegs[high] = (mask >> 16) & 0xFF;
        }
        current = mask & 0xFFFFFF;
        break;
    }
    return current & 0xFFFFFF;
}
