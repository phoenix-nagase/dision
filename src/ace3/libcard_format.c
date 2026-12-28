#include "common.h"
#include "psyq/libapi.h"
#include "sdk_internal.h"

extern char *bzero(char *, int);

static inline void checksum(void)
{
    u8 *ptr = cardFormatFrame;
    unsigned char x = 0;
    int i;

    for (i = 126; i >= 0; i--)
        x ^= *ptr++;
    *ptr = x;
}

static inline int submit(int chan, int block)
{
    _new_card();
    if (_card_write(chan, block, cardFormatFrame) != 1)
        return 0;
    while (!(_card_status(chan >> 4) & 1))
        ;
    return 1;
}

/* The attempt limit survives, but every path exits on the first try. */
static inline int writeHeader(int chan, int block)
{
    u8 *ptr = cardFormatFrame;
    unsigned char x = 0;
    int i;
    int attempt = 0;

    /* FAKE(asm): CDK keeps the attempt and checksum zeros independent. */
    __asm__ ("" : "=r"(attempt) : "0"(attempt));
    __asm__ ("" : "=r"(x) : "0"(x));
    for (i = 126; i >= 0; i--)
        x ^= *ptr++;
    *ptr = x;
    if (attempt < 8)
        return submit(chan, block);
    return 0;
}

static inline int readHeader(int chan, int expected)
{
    _new_card();
    if (_card_read(chan, 0, cardFormatFrame) != expected)
        return 0;
    while (!(_card_status(chan >> 4) & 1))
        ;
    return 1;
}

static inline int load(int chan, int expected)
{
    _new_card();
    if (_card_load(chan) != expected)
        return 0;
    while (!(_card_status(chan >> 4) & 1))
        ;
    return 1;
}

int _card_format(int chan)
{
    int i;

    for (i = 0; i < 15; i++) {
        bzero((char *)cardFormatFrame, 128);
        bzero((char *)&cardFormatEntries[i], 32);
        cardFormatEntries[i].status = 0xA0;
        cardFormatEntries[i].size = 0;
        cardFormatEntries[i].next = 0xFFFF;
        __builtin_memcpy(cardFormatFrame, &cardFormatEntries[i], 32);
        {
            int ok;
            /* FAKE(asm): retain the sector in s1 across the checksum. */
            register int block __asm__("$17") = i + 1;
            int eligible;

            /* FAKE(asm): keep the first-attempt guard separate from the success code. */
            __asm__ ("" : "=r"(eligible) : "0"(1));
            checksum();
            /* FAKE(goto): retail joins both results at the caller's status test. */
            if (!eligible)
                goto skipDirectory;
            ok = submit(chan, block);
checkDirectory:
            if (ok != 1)
                return 0;
            continue;
skipDirectory:
            ok = 0;
            /* FAKE(asm): preserve the second path to the status test. */
            __asm__ ("" : "=r"(ok) : "0"(ok));
            goto checkDirectory;
        }
    }
    for (i = 0; i < 20; i++) {
        cardReplacementSectors[i] = -1;
        bzero((char *)cardFormatFrame, 128);
        __builtin_memcpy(cardFormatFrame, &cardReplacementSectors[i], 4);
        {
            int ok;
            /* FAKE(asm): retain the sector in s2 across the checksum. */
            register int block __asm__("$18") = i + 16;
            int eligible;

            /* FAKE(asm): keep the first-attempt guard separate from the success code. */
            __asm__ ("" : "=r"(eligible) : "0"(1));
            checksum();
            /* FAKE(goto): retail joins both results at the caller's status test. */
            if (!eligible)
                goto skipReplacement;
            ok = submit(chan, block);
checkReplacement:
            if (ok != 1)
                return 0;
            continue;
skipReplacement:
            ok = 0;
            /* FAKE(asm): preserve the second path to the status test. */
            __asm__ ("" : "=r"(ok) : "0"(ok));
            goto checkReplacement;
        }
    }
    bzero((char *)cardFormatFrame, 128);
    cardFormatFrame[0] = 'M';
    cardFormatFrame[1] = 'C';
    {
        /* FAKE(asm): carry the successful result in s0 to the next call. */
        register int ok __asm__("$16") = writeHeader(chan, 0);
        u8 *buf;

        /* FAKE(asm): check the inlined result before the read. */
        __asm__ ("" : "=r"(ok) : "0"(ok));
        if (ok != 1)
            return 0;

        buf = cardFormatFrame;
        /* FAKE(asm): materialize the read buffer separately after bzero. */
        __asm__ ("" : "=r"(buf) : "0"(buf));
        bzero((char *)buf, 128);
        ok = readHeader(chan, ok);
        /* FAKE(asm): retain the read result for the load request. */
        __asm__ ("" : "=r"(ok) : "0"(ok));
        if (ok != 1)
            return 0;
        return load(chan, ok);
    }
}
