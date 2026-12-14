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

unsigned char *memcpy(unsigned char *d, unsigned char *s, int n);

/* memcpy-like: copies n bytes and returns dst (0 if dst is null). */
unsigned char *memcpy(unsigned char *d, unsigned char *s, int n) {
    unsigned char *r;
    if (d == 0) {
        return 0;
    }
    r = d;
    if (n > 0) {
        do {
            *d++ = *s++;
            n--;
        } while (n > 0);
    }
    return r;
}
