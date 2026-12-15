/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 40 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern void _padCmdParaMode();
extern void _padSendAtLoadInfo();
extern void (*D_800B4688)();

int func_8009E464(u8 *p)
{
    if (*(u8 *)(*(u32 *)(p + 0x3C)) == 0xF3) {
        if (*(u8 *)(p + 0xE8) == 0) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (*(u8 *)(p + 0x46) == 0xFF)
            goto call0;
        if (*(u8 *)(p + 0x49) == 2)
            D_800B4688(p);
    }

    switch (*(u8 *)(p + 0x46)) {
    case 0:
        return 0;
    case 1:
        _padCmdParaMode(p, 1);
        return 0;
    case 0xFE:
    call0:
        _padCmdParaMode(p, 0);
        return 0;
    case 0xFF:
        return 0;
    default:
        {
            void (*fp)(u8 *);
            fp = *(void (**)(u8 *))(p + 0x14);
            if (fp != 0)
                fp(p);
            else
                _padSendAtLoadInfo(p);
            return 0;
        }
    }
}
