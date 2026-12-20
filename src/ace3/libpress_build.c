#include "common.h"
#include "psyq/libpress.h"

extern u8 vlcTableStream[];

/* The built-in stream expands to 0x8800 halfwords. Each run uses the
 * current distance until another control byte selects a new one. */
void DecDCTvlcBuild(u_short *table)
{
    int distance = 0;
    u8 *src = vlcTableStream;
    u8 *out = (u8 *)table;
    int control;
    int i;

    do {
        int token = *src++;
        control = token & 0xFF;
        if ((unsigned)control < 0xF0) {
            if (distance != 0) {
                while (control >= 0) {
                    *out = *(out - distance);
                    out++;
                    control--;
                }
            } else {
                while (control >= 0) {
                    *out = *src++;
                    out++;
                    control--;
                }
            }
        } else if (control == 0xF0) {
            distance = 0;
        } else {
            distance = ((control << 8) | *src++) - 0xF0FF;
        }
    } while (distance != 0xF00);

    for (i = 4; i < 0x8800; i++) {
        table[i] ^= table[i - 4];
    }
}
