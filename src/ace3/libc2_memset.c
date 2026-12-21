#include "common.h"
#include "psyq/string.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

/* memset-like: fills n bytes with c and returns s (0 if s is null or n <= 0). */
void *memset(void *dst, int c, unsigned int size) {
    unsigned char *s = dst;
    int n = (int)size;
    unsigned char *r;
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    r = s;
    do {
        *s++ = c;
        n--;
    } while (n > 0);
    return r;
}
