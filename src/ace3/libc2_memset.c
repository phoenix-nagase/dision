#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void *memset(unsigned char *s, int c, int n);

/* memset-like: fills n bytes with c and returns s (0 if s is null or n <= 0). */
void *memset(unsigned char *s, int c, int n) {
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
