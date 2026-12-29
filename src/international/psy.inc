#include "psyq/libapi.h"

/* The high bit marks the end of each group. A zero group ends the stream. */
u8 *decodePsyStream(const u8 *src, u8 *dst) {
    int high;
    int bits = *src++;
    int mask = (1 << bits) - 1;
    int maxLength = 1 << (16 - bits);
    u8 flags;
    int literal;
    int pair;
    int distance;
    int length;
    u8 *copy;
    int i;

group:
    flags = *src++;
    if (flags == 0) {
        goto done; /* FAKE(goto): keep the flag reload at the top and the return after the copy loop. */
    }
    for (;;) {
        literal = flags & 1;
        if ((flags >>= 1) == 0) {
            goto group;
        }
        if (literal) {
            *dst++ = *src++;
        } else {
            high = *src++;
            pair = *src++ | (high << 8);
            distance = pair & mask;
            if (distance == 0) {
                distance = mask + 1;
            }
            copy = dst - distance;
            length = pair >> bits;
            if (length == 0) {
                length = maxLength;
            }
            for (i = 0; i < length; i++) {
                *dst++ = *copy++;
            }
        }
    }
done:
    return dst;
}

u32 sumPsyWords(const u32 *words, int count) {
    u32 sum = 0;
    int i;

    for (i = 0; i < count; i++) {
        sum += *words++;
    }
    return sum;
}

typedef struct {
    u32 magic;
    u32 checksum;
    u32 end;
    u32 packedSize;
    u32 imageSize;
    u32 streamOffset;
    u32 reserved;
    struct EXEC exec;
    u32 imageSum;
} PsyHeader;

/* The on-disc sizes count bytes, including the header for the file
 * checksum. Each sum rounds its byte count up to the next word. */
int startPsyExecutable(u32 *file) {
    PsyHeader *header = (PsyHeader *)file;
    struct EXEC *exec;
    u8 *dst;

    if (header->magic != 0x592D5350) {
        return 0;
    }
    if (sumPsyWords(file, (header->packedSize + 3) >> 2)) {
        return 0;
    }
    exec = &header->exec;
    dst = (u8 *)exec->t_addr;
    if (decodePsyStream((u8 *)(file + (header->streamOffset >> 2)), dst) != dst + header->imageSize) {
        return 0;
    }
    if (sumPsyWords((u32 *)dst, (header->imageSize + 3) >> 2) != header->imageSum) {
        return 0;
    }
    exec->s_addr = 0x801FFFF0;
    exec->s_size = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(exec, 1, 0);
    return 1;
}
