/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern u8 D_800BBC34[];

void DecDCTvlcBuild(unsigned short *vlc)
{
    int d = 0;
    u8 *p = D_800BBC34;
    u8 *q = (u8 *)vlc;
    int c;
    int i;

    do {
        c = *p++;
        c &= 0xFF;
        if ((unsigned)c < 0xF0) {
            if (d != 0) {
                while (c >= 0) {
                    *q = *(q - d);
                    q++;
                    c--;
                }
            } else {
                while (c >= 0) {
                    *q = *p++;
                    q++;
                    c--;
                }
            }
        } else {
            if (c == 0xF0) {
                d = 0;
            } else {
                d = ((c << 8) | *p++) - 0xF0FF;
            }
        }
    } while (d != 0xF00);
    for (i = 4; i <= 0x87FF; i++) {
        vlc[i] ^= vlc[i - 4];
    }
}
