#include "common.h"
#include "vab.h"

int useVabAddress(int size, int address, int bank);

short SsVabOpenHeadSticky(u8 *header, short bank, int address)
{
    return _SsVabOpenHeadWithMode(header, bank, useVabAddress, address);
}

short SsVabFakeHead(u8 *header, short bank, int address)
{
    return _SsVabOpenHeadWithMode(header, bank, useVabAddress, address);
}

int useVabAddress(int size, int address, int bank)
{
    return address;
}

extern int _spu_getInTransfer(void);

typedef struct {
    u32 magic;
    int version;
    u8 pad8[10];
    u16 programs, tones, samples;
    u8 pad18[8];
} VabHeader;

/* ALIAS: the opener writes the whole index word. VmProgram reads its low byte. */
typedef struct {
    u8 tones, pad1[7];
    int index;
    u16 even, odd;
} VabProgram;

int _SsVabOpenHeadWithMode(u8 *header, short bank, VabAllocator allocate, int address)
{
    int i;
    /* FAKE(asm): use the hardwired zero for three independent counts. */
    register int zero __asm__("$0");
    short id = VAB_SLOTS;
    u8 *cursor;
    VabHeader *head;
    VabProgram *program;
    u8 samples;
    u32 size, base;
    u32 lengths[256];
    u32 *out;

    if (_spu_getInTransfer() == 1)
        return -1;
    _spu_setInTransfer(1);
    if (bank >= VAB_SLOTS) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (bank == -1) {
        for (i = 0; i < VAB_SLOTS; i++) {
            if (vabState[i] == VAB_FREE) {
                vabState[i] = VAB_READY;
                id = i;
                vabCount++;
                break;
            }
        }
    } else if (vabState[bank] == VAB_FREE) {
        vabState[bank] = VAB_READY;
        id = bank;
        vabCount++;
    }
    if (id >= VAB_SLOTS) {
        _spu_setInTransfer(0);
        return -1;
    }
    cursor = header;
    /* FAKE(asm): Separate the moving cursor in a3 from the header in a0. */
    __asm__ ("" : "=r"(cursor) : "0"(cursor));
    vabHeaders[id] = cursor;
    head = (VabHeader *)header;

    cursor += sizeof(VabHeader);
#ifdef REGION_INTERNATIONAL
    vabResetWord = 0;
#endif
    if ((head->magic >> 8) != 0x564142) {
        vabState[id] = VAB_FREE;
        _spu_setInTransfer(0);
        vabCount--;
        return -1;
    }
    if ((head->magic & 255) == 'p' && head->version >= 5)
        vabProgramLimit = 128;
    else
        vabProgramLimit = 64;
    if (head->programs > vabProgramLimit) {
        vabState[id] = VAB_FREE;
        _spu_setInTransfer(0);
        vabCount--;
        return -1;
    }
    vabProgramTables[id] = (VmProgram *)cursor;
    program = (VabProgram *)cursor;
    cursor += vabProgramLimit * sizeof(VabProgram);
    i = 0;
    /* FAKE(asm): Set the program counter before clearing the tone index. */
    __asm__ ("" : "=r"(zero) : "r"(i));
    size = zero;

    if (vabProgramLimit > 0) {
        do {
            program[i].index = size;
            if (program[i].tones)
                size++;
        } while (++i < vabProgramLimit);
    }
    /* FAKE(asm): Restart the byte total independently of the sample index. */
    __asm__ ("" : "=r"(zero));
    size = zero;
    i = 0;
    vabToneTables[id] = cursor;
    cursor += head->programs * 512;
    /* FAKE(asm): Advance past the tone blocks before masking the sample count. */
    __asm__ ("" : : "r"(cursor));
    samples = head->samples;
    out = lengths;
    for (; i < 256; i++, out++) {
        if (i <= samples) {
            u16 length = ((u16 *)cursor)[i];
            if (head->version >= 5)
                *out = length << 3;
            else
                *out = length << 2;
            size += *out;
        }
    }
#ifdef REGION_INTERNATIONAL
    /* Round the allocation only. Sample offsets still use the original lengths. */
    size = (size + 63) & ~63u;
#endif
    base = allocate(size, address, id);
    if (base == -1)
        return -1;
    if (base + size > 0x80000) {
        vabState[id] = VAB_FREE;
        _spu_setInTransfer(0);
        vabCount--;
        return -1;
    }
    vabSpuAddress[id] = base;
    /* FAKE(asm): Restart the running end address independently of the index. */
    __asm__ ("" : "=r"(zero));
    size = zero;
    for (i = 0; i <= samples; i++) {
        size += lengths[i];
        if (!(i & 1))
            program[i / 2].even = (base + size) >> 3;
        else
            program[i / 2].odd = (base + size) >> 3;
    }
    vabBodySize[id] = size;
    vabState[id] = VAB_PENDING;
    return id;
}
