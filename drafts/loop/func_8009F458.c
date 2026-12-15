/* claude-sonnet-5-5, round 1 of 4: size differs: retail 448, built 464 (73 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B47C4;
extern unsigned short D_800B47DC;
extern char D_80024A14[];
extern char D_80024A34[];
extern char D_80024A48[];

void func_8009F458(unsigned short *a, unsigned int size)
{
    unsigned int saved;
    int n, i, cnt;

    D_800B47C4[0x1A6 / 2] = D_800B47DC;
    saved = D_800B47C4[0x1AE / 2] & 0x7FF;
    _spu_Fw1ts();
    if (size != 0) {
        do {
            n = 0x40;
            if (size < 0x41)
                n = size;
            for (i = 0; i < n; i += 2) {
                D_800B47C4[0x1A8 / 2] = *a++;
            }
            D_800B47C4[0x1AA / 2] = (D_800B47C4[0x1AA / 2] & 0xFFCF) | 0x10;
            _spu_Fw1ts();
            cnt = 0;
            if (D_800B47C4[0x1AE / 2] & 0x400) {
                for (;;) {
                    cnt++;
                    if (cnt >= 0xF01) {
                        printf(D_80024A14, D_80024A34);
                        break;
                    }
                    if (!(D_800B47C4[0x1AE / 2] & 0x400))
                        break;
                }
            }
            size -= n;
            _spu_Fw1ts();
            _spu_Fw1ts();
        } while (size != 0);
    }
    D_800B47C4[0x1AA / 2] = D_800B47C4[0x1AA / 2] & 0xFFCF;
    cnt = 0;
    if ((D_800B47C4[0x1AE / 2] & 0x7FF) != (saved & 0xFFFF)) {
        for (;;) {
            cnt++;
            if (cnt >= 0xF01) {
                printf(D_80024A14, D_80024A48);
                break;
            }
            if ((D_800B47C4[0x1AE / 2] & 0x7FF) == (saved & 0xFFFF))
                break;
        }
    }
}
