#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

unsigned char *memchr(unsigned char *s, int c, int n);

/* memchr: first byte equal to c within n bytes of s, else 0. */
unsigned char *memchr(unsigned char *s, int c, int n) {
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    n--;
    for (; n >= 0; n--) {
        if (*s++ == (unsigned char)c) {
            return s - 1;
        }
    }
    return 0;
}
