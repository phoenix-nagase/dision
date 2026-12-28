#include "common.h"
#include "psyq/libspu.h"
#include "sdk_internal.h"

extern volatile unsigned short *spuRegs;
/* ALIAS: mode is the first word of spuReverbState.
 * FAKE(asm): CDK reloads it directly before indexing each preset. */
extern volatile int observedMode __asm__("spuReverbState");
extern int spuReverbStartUnits;
extern struct SpuReverbState spuReverbState;
extern int spuReverbStarts[10];
extern SpuReverbRegisters spuReverbPresets[10];
extern void _spu_FsetRXX(int, unsigned int, int);
extern int _SpuIsInAllocateArea_(u32);
extern long SpuClearReverbWorkArea(long);

long SpuSetReverbModeParam(SpuReverbDepth *arg)
{
    SpuReverbDepth *attr = arg;
    SpuReverbRegisters regs;
    /* FAKE(asm): the PSX zero register supplies independent flag clears. */
    register int zero __asm__("$0");
    int enabled, changed, delay, feedback, clear;
    u32 mask;
    int all;
    int mode, i;
    /* FAKE(asm): partial updates copy the preset with a1 and a0. */
    register u8 *out __asm__("$5");
    /* FAKE(asm): descending byte count in a0. */
    register int n __asm__("$4");
    int preset;
    u8 *to, *from;

    /* FAKE(asm): read the architectural constant without an extra move. */
    __asm__ ("" : "=r"(zero));
    enabled = zero;
    changed = zero;
    delay = zero;
    clear = 0;
    mask = attr->mask;
    feedback = zero;
    all = mask == 0;
    regs.mask = 0;

    if (all || (mask & 1)) {
        mode = attr->mode;
        if (mode & 0x100) {
            mode &= ~0x100;
            clear = 1;
        }
        if ((u32)mode >= 10 || _SpuIsInAllocateArea_(spuReverbStarts[mode]))
            return -1;
        changed = 1;
        observedMode = mode;
        preset = observedMode;
        spuReverbStartUnits = spuReverbStarts[preset];
        to = (u8 *)&regs;
        from = (u8 *)&spuReverbPresets[preset];
        for (i = sizeof(regs) - 1; i != -1; i--)
            *to++ = *from++;
        switch (spuReverbState.mode) {
        case 7:
            spuReverbState.delay = spuReverbState.feedback = 127;
            break;
        case 8:
            spuReverbState.feedback = 0;
            spuReverbState.delay = 127;
            break;
        default:
            spuReverbState.feedback = 0;
            spuReverbState.delay = 0;
            break;
        }
    }

    if (all || (mask & 8)) {
        switch (spuReverbState.mode) {
        case 7:
        case 8:
            delay = 1;
            if (!changed) {
                out = (u8 *)&regs;
                n = sizeof(regs) - 1;
                from = (u8 *)&spuReverbPresets[observedMode];
                for (; n != -1; n--)
                    *out++ = *from++;
                regs.mask = 0x0C011C00;
            }
            spuReverbState.delay = ((SpuReverbParam *)attr)->delay;
            regs.values[10] = (spuReverbState.delay << 13) / 127 - regs.values[0];
            regs.values[11] = (spuReverbState.delay << 12) / 127 - regs.values[1];
            regs.values[12] = regs.values[13] + (spuReverbState.delay << 12) / 127;
            regs.values[16] = regs.values[17] + (spuReverbState.delay << 12) / 127;
            regs.values[26] = regs.values[28] + (spuReverbState.delay << 12) / 127;
            regs.values[27] = regs.values[29] + (spuReverbState.delay << 12) / 127;
            break;
        }
    }

    if (all || (mask & 16)) {
        switch (spuReverbState.mode) {
        case 7:
        case 8:
            feedback = 1;
            if (!changed) {
                if (!delay) {
                    out = (u8 *)&regs;
                    n = sizeof(regs) - 1;
                    from = (u8 *)&spuReverbPresets[observedMode];
                    for (; n != -1; n--)
                        *out++ = *from++;
                    regs.mask = 0x80;
                } else {
                    regs.mask |= 0x80;
                }
            }
            spuReverbState.feedback = ((SpuReverbParam *)attr)->feedback;
            regs.values[7] = spuReverbState.feedback * 0x8100 / 127;
            break;
        }
    }

    if (changed) {
        enabled = (spuRegs[0xD5] >> 7) & 1;
        if (enabled)
            spuRegs[0xD5] &= ~0x80;
        /* FAKE(goto): CDK places the mute stores after the depth-only path. */
        goto silence;
    }
    if (all || (mask & 2)) {
        spuRegs[0xC2] = attr->left;
        spuReverbState.left = attr->left;
    }
    if (all || (mask & 4)) {
        spuRegs[0xC3] = attr->right;
        spuReverbState.right = attr->right;
    }
    goto finish;

silence:
    spuRegs[0xC2] = 0;
    spuRegs[0xC3] = 0;
    spuReverbState.left = 0;
    spuReverbState.right = 0;

finish:
    if (changed || delay || feedback)
        _spu_setReverbAttr(&regs);
    if (clear)
        SpuClearReverbWorkArea(spuReverbState.mode);
    if (changed) {
        _spu_FsetRXX(0xD1, spuReverbStartUnits, 0);
        if (enabled)
            spuRegs[0xD5] |= 0x80;
    }
    return 0;
}
