#include "psyq/ctype.h"
#include "common.h"
#include "psyq/string.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

GamePadState *gamePadState;

/* Contiguous BSS. Separate .lcomm objects would insert 12 bytes of padding.
 * The formatter writes backwards from the next object's start at 800C1350. */
static struct {
    TextQueue queue;
    char digits[0x44];
} textQueueStorage;

/* comparePadModeLists compares the entire mode list including the terminator. */
short padDevice8Modes[3] = {4, 7, 0};
short padDevice9Modes[3] = {4, 0x300, 0};

TextQueue *textQueue = &textQueueStorage.queue;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(textQueueStorage) == 0xE68, "text and digit storage");
_Static_assert(sizeof(TextQueue) == 0xE24, "glyph queue extent");
#endif
extern PadMotorRecord padMotorRecords[3];
static u32 textCursor;

int printf(const char *fmt, ...);

s32 mapPadIdToDevice(s32 padId)
{
    s32 r = -1;

    switch (padId) {
    case 1:
        r = 3;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 5;
        break;
    case 4:
        r = 1;
        break;
    case 5:
        r = 4;
        break;
    case 6:
        r = 7;
        break;
    case 7:
        r = 6;
        break;
    }
    return r;
}

s32 lookupPadMainMode(s32 device)
{
    s32 i;

    for (i = 0; i < gamePadState->modeMapCount; i++) {
        if (gamePadState->modeMap[i].device == device)
            return gamePadState->modeMap[i].mainMode;
    }
    return 0;
}

s32 lookupPadModeLock(s32 device)
{
    s32 i;

    for (i = 0; i < gamePadState->modeMapCount; i++) {
        if (gamePadState->modeMap[i].device == device)
            return gamePadState->modeMap[i].lock;
    }
    return 0;
}

int padActuatorTriplesDiffer(unsigned char *a0, unsigned char *a1)
{
    if (a0[0] == a1[0] && a0[1] == a1[1] && a0[2] == a1[2])
        return 0;
    return 1;
}

s32 lookupPadMotorBit(u8 *actuator)
{
    u32 i;
    PadMotorRecord *p;

    for (i = 0, p = padMotorRecords; i < 3; i++, p++) {
        if (padActuatorTriplesDiffer(actuator, p->actuator) == 0)
            return p->motorBit;
    }
    return 0;
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GamePadSlot, retry) == 14, "pad retry flag");
#endif

int stepPadSlotSetup(GamePadSlot *slot)
{
    int port;
    int device;
    int mainMode;
    int result;
    u8 alignCount;
    u8 numActs;
    int numModes;
    int state;
    int modeId;
    int extendedId;
    int i;
    int j;
    int count;
    int value;
    short modes[8];
    u8 actuator[3];

    port = slot->id;
    result = 0;
    state = PadGetState(port);
    modeId = PadInfoMode(port, 1, 0);
    extendedId = PadInfoMode(port, 2, 0);
    slot->padState = state;
    if (state == 0) {
        slot->input->setupDevice = 0;
        slot->input->motors = 0;
        slot->input->mode = 0;
        slot->state = 0;
        return result;
    }
    switch (slot->state) {
    case 0:
        if (state == 2) {
            slot->input->setupDevice = mapPadIdToDevice(modeId);
            slot->input->motors = *(u8 *)&gamePadState->mode & 1;
            PadSetAct(port, slot->input->output, 2);
            result = modeId;
            slot->input->mode = extendedId;
            break;
        }
        if (state == 6) {
            numModes = PadInfoMode(port, 4, -1);
            for (i = 7; i >= 0; i--) {
                modes[i] = 0;
            }
            for (i = 0; i < numModes && i < 7; i++) {
                modes[i] = PadInfoMode(port, 4, i);
            }
            device = findDeviceByPadModes(modes);
            mainMode = lookupPadMainMode(device);
            value = lookupPadModeLock(device);
            slot->input->setupDevice = device;
            PadSetMainMode(port, mainMode, value);
            slot->input->motors = 0;
            slot->state = 1;
        }
        break;
    case 1:
        if (state == 6) {
            alignCount = 0;
            slot->actuatorMap[5] = 0xFF;
            slot->actuatorMap[4] = 0xFF;
            slot->actuatorMap[3] = 0xFF;
            slot->actuatorMap[2] = 0xFF;
            slot->actuatorMap[1] = 0xFF;
            slot->actuatorMap[0] = 0xFF;
            numActs = PadInfoAct(port, -1, 0);
            for (i = 0; i < numActs && i < 6; i++) {
                actuator[0] = PadInfoAct(port, i, 1);
                actuator[1] = PadInfoAct(port, i, 2);
                actuator[2] = PadInfoAct(port, i, 3);
                value = lookupPadMotorBit(actuator);
                if (value) {
                    slot->actuatorMap[alignCount++] = i;
                }
                slot->input->motors |= value;
            }
            PadSetActAlign(port, slot->actuatorMap);
            slot->state = 2;
        }
        break;
    case 2:
        if (state == 6) {
            count = 0;
            value = slot->input->motors;
            for (j = 0; j < 6; j++) {
                if ((value >> j) & 1) {
                    count++;
                }
            }
            PadSetAct(port, slot->input->output, count);
            result = modeId;
            slot->input->mode = extendedId;
        }
        break;
    default:
        slot->state = 0;
        return result;
    }
    return result;
}

void decodePadPacket(u16 *packet, GamePadSlot *slot)
{
    PadSample *sample;
    u16 header;
    u16 buttons;
    u16 previous;
    unsigned first;
    u16 second;
    u8 buf[2];

    sample = slot->input;
    header = *packet;
    packet++;
    sample->status = 0;
    if (sample->device == 0 && (~header & 0xFF) == 0xFF) {
        if (!stepPadSlotSetup(slot)) {
            header = 0;
            sample->status = 2;
        }
    } else if (slot->retry != 0) {
        if (!stepPadSlotSetup(slot))
            sample->status = 2;
        else
            slot->retry = 0;
    }
    if ((~header & 0xFF) == 0xFF) {
        header = header >> 8;
        if (sample->device != 0) {
            if (sample->mode != 0) {
                PadGetState(slot->id);
                if (PadInfoMode(slot->id, 2, 0) != sample->mode) {
                    header = 0;
                    sample->status = 4;
                    slot->state = 1;
                    slot->retry = 1;
                }
            }
        }
        sample->device = header;
        buttons = *packet;
        previous = sample->held;
        buttons = ~buttons;
        sample->held = buttons;
        sample->pressed = buttons & ~previous;
        packet++;
        switch (header) {
        case 0x23:
        case 0x53:
        case 0x73:
            first = packet[0];
            second = packet[1];
            sample->axes[0] = first >> 8;
            sample->axes[1] = first & 0xFF;
            sample->axes[2] = (u16)second >> 8;
            sample->axes[3] = second & 0xFF;
            return;
        case 0x12:
            first = packet[0];
            buf[0] = first >> 8;
            buf[1] = first;
            sample->axes[0] = (signed char)buf[0];
            sample->axes[1] = (signed char)buf[1];
            sample->axes[2] = sample->axes[2] + sample->axes[0];
            sample->axes[3] = sample->axes[3] + sample->axes[1];
            return;
        case 0x63:
            first = packet[0];
            second = packet[1];
            sample->axes[3] = 0;
            sample->axes[2] = 0;
            sample->axes[0] = first;
            sample->axes[1] = second;
            return;
        case 0xE3:
            first = packet[0];
            second = packet[1];
            sample->axes[3] = 0;
            sample->axes[2] = first - sample->axes[0];
            sample->axes[0] = first;
            sample->axes[1] = second;
            return;
        case 0x41:
        case 0x43:
        default:
            break;
        }
    } else {
        sample->status = 1;
        if (sample->device != 0)
            sample->status = 8;
        slot->state = 0;
        sample->setupDevice = 0;
        sample->motors = 0;
        sample->output[5] = 0;
        sample->output[4] = 0;
        sample->output[3] = 0;
        sample->output[2] = 0;
        sample->output[1] = 0;
        sample->output[0] = 0;
        sample->f8 = 0;
        sample->mode = 0;
        sample->device = 0;
        sample->pressed = 0;
        sample->held = 0;
    }
    sample->axes[3] = 0;
    sample->axes[2] = 0;
    sample->axes[1] = 0;
    sample->axes[0] = 0;
}

/* A multitap sends a header and four eight-byte packets. On a direct
 * connection invalidate the other three slots so old inputs are cleared. */
void pollGamePads(void)
{
    int i;
    u16 *packet;
    u16 header;

    if (!PadChkVsync())
        return;
    i = 0;

    packet = (u16 *)gamePadState->raw[0];
    header = *packet;
    if ((~header & 0xFF) == 0xFF && (header >> 8) == 0x80) {
        packet++;
        while (i < 4) {
            decodePadPacket(packet, &gamePadState->slots[i++]);
            packet += 4;
        }
    } else {
        decodePadPacket(packet, &gamePadState->slots[i++]);
        packet += 4;
        while (i < 4) {
            *packet = 0xFFFF;
            decodePadPacket(packet, &gamePadState->slots[i++]);
            packet += 4;
        }
    }

    packet = (u16 *)gamePadState->raw[1];
    header = *packet;
    if ((~header & 0xFF) == 0xFF && (header >> 8) == 0x80) {
        packet++;
        while (i < 8) {
            decodePadPacket(packet, &gamePadState->slots[i++]);
            packet += 4;
        }
    } else {
        decodePadPacket(packet, &gamePadState->slots[i++]);
        packet += 4;
        while (i < 8) {
            *packet = 0xFFFF;
            decodePadPacket(packet, &gamePadState->slots[i++]);
            packet += 4;
        }
    }
}

void stopGamePadCommunication(void)
{
    PadStopCom();
}

const char timOpenError[] = "Can't open TIM [%08x]\n";

const char timReadError[] = "Can't read TIM [%08x]\n";

void uploadTimAt(u_long *addr, short x, short y, short clutX, short clutY)
{
    TIM_IMAGE tim;
    RECT rect;

    if (OpenTIM(addr) != 0) {
        printf(timOpenError, *addr);
    }
    if (ReadTIM(&tim) == 0) {
        printf(timReadError, *addr);
    }
    if (tim.caddr != 0) {
        rect = *tim.crect;
        rect.x = clutX;
        rect.y = clutY;
        tim.crect = &rect;
        LoadImage(tim.crect, tim.caddr);
    }
    if (tim.paddr != 0) {
        rect = *tim.prect;
        rect.x = x;
        rect.y = y;
        tim.prect = &rect;
        LoadImage(tim.prect, tim.paddr);
    }
}

void uploadTim(void *tim)
{
    TIM_IMAGE ti;

    if (OpenTIM((u_long *)tim))
        printf(timOpenError, tim);
    if (!ReadTIM(&ti))
        printf(timReadError, tim);
    if (ti.paddr)
        LoadImage(ti.prect, ti.paddr);
    if (ti.caddr)
        LoadImage(ti.crect, ti.caddr);
}

void uploadTimList(void *timList, s32 n)
{
    TIM_IMAGE ti;
    s32 i;

    for (i = 0; i < n; i++) {
        if (OpenTIM(*(u_long **)timList))
            printf(timOpenError, *(u_long **)timList);
        if (!ReadTIM(&ti))
            printf(timReadError, *(u_long **)timList);
        if (ti.paddr)
            LoadImage(ti.prect, ti.paddr);
        if (ti.caddr)
            LoadImage(ti.crect, ti.caddr);
        timList = (u_long **)timList + 1;
    }
}

void *unpackAndUploadTimList(const void *source, s32 *scratch)
{
    void *end = decodeUlz(source, scratch);

    uploadTimList((void *)relocateOffsetList(scratch), *scratch);
    return end;
}

s32 **relocateOffsetList(void *base)
{
    int *a0 = base;
    int *p;
    int n;
    int i;

    p = a0 + 1;
    n = *(unsigned short *)a0;
    for (i = 0; i < n; i++, p++) {
        if ((*p & 0x80000000) == 0) {
            *p += (int)a0;
        }
    }
    return (s32 **)(a0 + 1);
}

int relocateOffsets(int add, int *arr, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (!(*arr & 0x80000000)) {
            *arr += add;
        }
        arr++;
    }
    return add;
}

int computeStridedByteSum(unsigned char *p, int n, int a2) {
    int sum;
    int k;

    p += 4;
    n -= 4;
    sum = 0;
    if (n != 0) {
        k = 0x10001;
        do {
            sum = sum + *p;
            sum = sum + k + n;
            n -= 2;
            p += 2;
        } while (n != 0);
    }
    return sum - a2;
}

void resetResidentArena(s32 base)
{
    gameDisplayState->residentArenaCursor = base;
    gameDisplayState->residentArenaBase = base;
}

void *allocResidentBytes(s32 bytes)
{
    u32 size = bytes;
    u32 old;
    u32 new;

    size += 3;
    size >>= 2;
    old = gameDisplayState->residentArenaCursor;
    new = old + size * 4;
    gameDisplayState->residentArenaCursor = new;
    if (new > 0x801FB700) {
        printf("Error: MemAlloc: Overflow %d bytes (REQ: %d bytes)\n", new - 0x801FB700, size * 4);
        return 0;
    }
    return (void *)old;
}

int peekResidentArena(int bytes)
{
    u32 size = bytes;
    u32 new;

    size += 3;
    size >>= 2;
    new = gameDisplayState->residentArenaCursor;
    new += size * 4;
    if (new > 0x801FB700) {
        printf("Error: MemNoAlloc: Overflow %d bytes (REQ: %d bytes)\n", new - 0x801FB700, size * 4);
        return 0;
    }
    return gameDisplayState->residentArenaCursor;
}

u32 probeResidentArenaLowerBound(u32 size)
{
    u32 new;
    u32 lo;

    size >>= 2;
    new = gameDisplayState->residentArenaCursor;
    lo = gameDisplayState->residentArenaBase;
    new += size * 4;
    if (new < lo) {
        printf("Error: MemFree: Underflow %d bytes (REQ: %d bytes)\n", lo - new, size * 4);
        return 0;
    }
    return gameDisplayState->residentArenaCursor;
}

u32 setResidentArenaCursor(u32 cursor)
{
    u32 p = cursor; /* FAKE(var): set again below; cursor then stays in $a0 up to the branch */
    u32 t = gameDisplayState->residentArenaBase;

    gameDisplayState->residentArenaCursor = p;
    p = cursor;
    if (p < t) {
        printf("Error: MemSet: Underflow %d bytes\n", t - p);
        return 0;
    }
    return p;
}

int residentBytesRemaining(void)
{
    return 0x801FB700 - gameDisplayState->residentArenaCursor;
}

int *copyWordsForward(int *dst, int *src, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return dst;
}

void initTextQueue(void)
{
    TextQueue *g = textQueue;

    textCursor = 0x100010;
    g->palettes[0] = 0x56140000;
    g->palettes[1] = 0x56540000;
    g->count = 0;
    g->palettes[2] = 0x56940000;
    g->paletteIndex = 0;
}

void setTextPalette(s32 paletteIndex)
{
    textQueue->paletteIndex = paletteIndex;
}

int queueText(int x, int y, char *str)
{
    u8 *s = (u8 *)str;
    s32 c = *s++;
    TextQueue *g = textQueue;
    s32 n = g->count;
    TextGlyph *e = &g->glyphs[n];
    s32 clut = g->palettes[g->paletteIndex];
    s32 u;
    s32 v;
    int yh = y << 16;

    while (c != 0) {
        n++;
        if (n >= 0x1C3) {
            n--;
            break;
        }
        c -= 0x20;
        u = c & 0xF;
        v = c >> 4;
        u = u * 4 + u * 2;
        v = (v * 4 + v * 2 + 0x40) << 8;
        e->xy = (x & 0xFFFF) | yh;
        x += 6;
        e->uvClut = u | v | clut;
        e++;
        c = *s++;
    }
    textQueue->count = n;
    return x;
}

int queueDecimal(int x, int y, int value, int flags)
{
    unsigned short width;
    unsigned short i;
    int n;
    int sign;
    char buf[10];
    char *p;
    int q;

    width = flags & 0xFF;
    flags &= 0xF00;
    if (width >= 10)
        return -1;
    p = buf + 9;
    sign = value;
    n = abs(sign);
    i = 0;
    *p = 0;
    buf[8] = '0';
    for (; i < width; i++) {
        p--;
        if (n != 0) {
            q = n / 10;
            *p = n - q * 10 + '0';
            n = q;
        } else if (i != 0) {
            if (flags & 0x400) {
                p++;
                break;
            }
            if (flags & 0x100) *p = '0';
            else *p = ' ';
        }
    }
    if (flags & 0x200) {
        p--;
        if (sign < 0) *p = '-';
        else *p = '+';
    }
    return queueText(x, y, p);
}

typedef struct { char c[16]; } HexDigits;

const HexDigits queueHexDigits = {"0123456789ABCDEF"};

s32 queueHex(int x, int y, int val, int digits)
{
    HexDigits hex = queueHexDigits;
    char buf[12];
    char *p;
    s32 i;

    if (digits >= 10)
        return -1;
    p = buf + 8;
    *p = 0;
    for (i = 0; i < digits; i++) {
        *--p = hex.c[val & 0xF];
        val >>= 4;
    }
    return queueText(x, y, p);
}

u32 *emitTextSprites(u32 *ot, u32 *prim)
{
    TextGlyph *e;
    s32 i;
    s32 n;

    n = textQueue->count;
    e = textQueue->glyphs;
    for (i = 0; i < n; i++) {
        prim[1] = 0x64808080;
        prim[2] = e->xy;
        prim[3] = e->uvClut;
        e++;
        prim[4] = 0x60006;
        *prim = *ot | 0x04000000;
        *ot = ((u32)prim << 8) >> 8;
        prim += 5;
    }
    setlen(prim, 1);
    prim[1] = 0xE1000015;
    addPrim(ot, prim);
    textCursor = 0x100010;
    textQueue->count = 0;
    return prim + 2;
}

/* Both formatters read the o32 argument area immediately after fmt. */
int queueTextAtf(int x, int initialY, char *fmt, ...)
{
    char buf[512];
    char *ap;
    int i;
    int y;
    int count;
    int initialX;
    int start;
    int r;

    y = initialY;
    initialX = x;
    ap = (char *)&fmt + 4;
    count = formatTextBuffer(buf, fmt, ap);
    i = 0;
    start = i;
    for (; i < count; i++) {
        unsigned char c = buf[i];
        switch (c) {
        case '\n':
            buf[i] = 0;
            queueText(x, y, buf + start);
            start = i + 1;
            y += 6;
            x = (short)initialX;
            break;
        case '\t':
            buf[i] = 0;
            r = queueText(x, y, buf + start);
            start = i + 1;
            x += ((((short)((short)(r - x) / 6) + 4) >> 2) << 2) * 6;
            break;
        }
    }
    r = queueText(x, y, buf + start);
    return (r & 0xFFFF) | ((u32)y << 16);
}

int queueTextf(char *fmt, ...)
{
    char buf[512];
    char *ap;
    int len;
    int x, y;
    int i, start;
    unsigned short ret;
    unsigned char c;

    ap = (char *)&fmt + 4;
    x = textCursor & 0xFFFF;
    y = textCursor >> 16;
    len = formatTextBuffer(buf, fmt, ap);
    start = 0;
    for (i = 0; i < len; i++) {
        c = buf[i];
        switch (c) {
        case '\n':
            buf[i] = 0;
            queueText(x, y, buf + start);
            start = i + 1;
            y += 6;
            x = 0x10;
            break;
        case '\t':
            buf[i] = 0;
            ret = (unsigned short)queueText(x, y, buf + start);
            start = i + 1;
            x += ((((ret - x) / 6 + 4) >> 2) << 2) * 6;
            break;
        }
    }
    ret = (unsigned short)queueText(x, y, buf + start);
    textCursor = ret | ((u32)y << 16);
    return textCursor;
}

s32 appendFormatByte(s32 c, u8 **pp)
{
    *(*pp)++ = c;
    return c;
}

char *formatInteger(unsigned long long value, int flags, int precision, int base, int *outLen, char *digits)
{
    char *p = textQueueStorage.digits + sizeof(textQueueStorage.digits);
    int bits;
    int mask;

    switch (base) {
    case 2:
        bits = 1;
        mask = bits;
        break;
    case 8:
        bits = 3;
        mask = 7;
        break;
    case 16:
        bits = 4;
        mask = 15;
        break;
    default:
        bits = 0;
        mask = bits;
        break;
    }

    if (precision) {
        if (flags & 4) {
            if (bits) {
                do {
                    *--p = digits[value & mask];
                    value >>= bits;
                } while (value);
            } else {
                do {
                    unsigned long long q = value / base;
                    unsigned int r = value - q * base;
                    *--p = digits[r];
                    value = q;
                } while (value);
            }
        } else {
            unsigned int v = (unsigned int)value;
            if (bits) {
                do {
                    *--p = digits[v & mask];
                    v >>= bits;
                } while (v);
            } else {
                do {
                    unsigned int q = v / base;
                    unsigned int r = v - q * base;
                    *--p = digits[r];
                    v = q;
                } while (v);
            }
        }
    }

    *outLen = textQueueStorage.digits + sizeof(textQueueStorage.digits) - p;
    return p;
}

s32 writeFormatField(void *out, char *digits, s32 flags, s32 sign, s32 width, s32 precision, s32 length)
{
    int contentWidth;
    int fieldWidth;
    int index;
    int octalPrefix = ((u32)flags >> 9 & 1);
    int hasSign = (sign != 0);

    contentWidth = octalPrefix + (length + hasSign);
    if (flags & 0x180)
        contentWidth += 2;

    fieldWidth = contentWidth;
    if (fieldWidth < precision)
        fieldWidth = precision;

    if (!(flags & 0x60)) {
        for (index = fieldWidth; index < width; index++)
            appendFormatByte(' ', out);
    }

    if (sign != 0) {
        appendFormatByte(sign, out);
    } else if (flags & 0x380) {
        appendFormatByte('0', out);
        if (flags & 0x80)
            appendFormatByte('x', out);
        else if (flags & 0x100)
            appendFormatByte('X', out);
        else if (flags & 0x400)
            appendFormatByte('b', out);
    }

    if ((flags & 0x60) == 0x40) {
        for (index = fieldWidth; index < width; index++)
            appendFormatByte('0', out);
    }

    for (index = contentWidth; index < precision; index++)
        appendFormatByte('0', out);

    for (index = length; index-- > 0;)
        appendFormatByte((u8)*digits++, out);

    if (flags & 0x20) {
        for (index = fieldWidth; index < width; index++)
            appendFormatByte(' ', out);
    }

    return fieldWidth >= width ? fieldWidth : width;
}

extern char nullFormatText[];
unsigned char *memchr(unsigned char *, int, int);

#define ARG(T) (ap = (char *)ap + sizeof(T), ((T *)ap)[-1])
#define ISDIGIT(c) (asciiFlags[c] & ASCII_DIGIT)

s32 appendFormattedText(const char *fmt0, void *ap, void *st)
{
    const u8 *fmt = (const u8 *)fmt0;
    s32 len;
    char buf;
    s32 count = 0;
    s32 c;
    s32 flags;
    s32 width;
    s32 prec;
    s32 sign;
    s32 n;
    s32 d;
    s32 m;
    unsigned long long uv;
    long long sv;
    char *str;
    char *q;

    for (;;) {
        while ((c = *fmt++) != 0 && c != '%') {
            appendFormatByte(c, st);
            count++;
        }
        fmt--;
        if (c == 0)
            return count;
        flags = 0;
        width = 0;
        prec = -1;
        sign = 0;
    again:
        switch (*++fmt) {
        case 0:
            return count;
        case ' ':
            if (sign == 0)
                sign = ' ';
            goto again; /* FAKE(goto): each flag case loops back to the switch for the next format character */
        case '#':
            flags |= 0x10;
            goto again;
        case '+':
            sign = '+';
            goto again;
        case '0':
            if (sign != '-' && prec <= 0)
                flags |= 0x40;
            goto again;
        case 'h':
            flags |= 1;
            goto again;
        case 'l':
            flags |= 2;
            goto again;
        case 'L':
            flags |= 0xC;
            goto again;
        case '.':
            d = *++fmt;
            if (d == '*') {
                n = ARG(s32);
            } else {
                n = 0;
                while (ISDIGIT(d)) {
                    n = n * 10 + (d - '0');
                    d = *++fmt;
                }
                fmt--;
            }
            prec = n;
            goto again;
        case '*':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            if (*fmt == '*') {
                width = ARG(s32);
                if (width >= 0)
                    goto again;
                width = -width;
                flags |= 0x20;
                goto again;
            } else {
                n = 0;
                do {
                    n = n * 10 + (*fmt++ - '0');
                } while (ISDIGIT(*fmt));
                width = n;
                fmt--;
                goto again;
            }
        case '-':
            flags |= 0x20;
            goto again;
        case 'n':
            if (flags & 2)
                *ARG(s32 *) = count;
            else if (flags & 1)
                *ARG(s16 *) = count;
            else
                *ARG(s32 *) = count;
            break;
        case 'X':
            if (flags & 4)
                uv = ARG(unsigned long long);
            else if (flags & 1)
                uv = (u16)ARG(s32);
            else
                uv = ARG(u32);
            if ((flags & 0x10) && uv != 0)
                flags |= 0x100;
            str = formatInteger(uv, flags, prec, 16, &len, "0123456789ABCDEF");
            count += writeFormatField(st, str, flags, 0, width, prec, len);
            break;
        case 'p':
            if (prec == -1)
                prec = 8;
        case 'x':
            if (flags & 4)
                uv = ARG(unsigned long long);
            else if (flags & 1)
                uv = (u16)ARG(s32);
            else
                uv = ARG(u32);
            if ((flags & 0x10) && uv != 0)
                flags |= 0x80;
            str = formatInteger(uv, flags, prec, 16, &len, "0123456789abcdef");
            count += writeFormatField(st, str, flags, 0, width, prec, len);
            break;
        case 'o':
            if (flags & 4)
                uv = ARG(unsigned long long);
            else if (flags & 1)
                uv = (u16)ARG(s32);
            else
                uv = ARG(u32);
            if ((flags & 0x10) && uv != 0)
                flags |= 0x200;
            str = formatInteger(uv, flags, prec, 8, &len, "0123456789abcdef");
            count += writeFormatField(st, str, flags, 0, width, prec, len);
            break;
        case 'b':
            if (flags & 4)
                uv = ARG(unsigned long long);
            else if (flags & 1)
                uv = (u16)ARG(s32);
            else
                uv = ARG(u32);
            if ((flags & 0x10) && uv != 0)
                flags |= 0x400;
            str = formatInteger(uv, flags, prec, 2, &len, "0123456789abcdef");
            count += writeFormatField(st, str, flags, 0, width, prec, len);
            break;
        case 'c':
            buf = ARG(s32);
            count += writeFormatField(st, &buf, flags, 0, width, prec, 1);
            break;
        case 'U':
        case 'Z':
            flags |= 2;
        case 'u':
            if (flags & 4)
                uv = ARG(unsigned long long);
            else if (flags & 1)
                uv = (u16)ARG(s32);
            else
                uv = ARG(u32);
            str = formatInteger(uv, flags, prec, 10, &len, "0123456789abcdef");
            count += writeFormatField(st, str, flags, 0, width, prec, len);
            break;
        case 'D':
        case 'I':
            flags |= 2;
        case 'd':
        case 'i':
            if (flags & 4)
                sv = ARG(long long);
            else if (flags & 1)
                sv = (s16)ARG(s32);
            else
                sv = ARG(s32);
            if (sv < 0) {
                sv = -sv;
                sign = '-';
            }
            str = formatInteger(sv, flags, prec, 10, &len, "0123456789abcdef");
            count += writeFormatField(st, str, flags, sign, width, prec, len);
            break;
        case 's':
            str = ARG(char *);
            if (str == 0)
                str = nullFormatText;
            if (prec < 0) {
                len = strlen(str);
            } else {
                q = (char *)memchr((unsigned char *)str, 0, prec);
                m = prec;
                if (q != 0)
                    m = q - str;
                len = m;
            }
            count += writeFormatField(st, str, flags, 0, width, len, len);
            break;
        default:
            appendFormatByte(*fmt, st);
            count++;
            break;
        }
        fmt++;
    }
}

s32 formatTextBuffer(char *buf, const char *fmt, void *ap)
{
    char *st[2];
    s32 n;

    st[1] = buf;
    st[0] = buf;
    n = appendFormattedText(fmt, ap, st);
    buf[n] = 0;
    return n;
}

void copyPadButtonMap(short *dst, short *src)
{
    int i;

    for (i = 0; i < 0x20; i++)
    {
        *dst++ = *src++;
    }
}

void copyPadAxisOptions(PadAxisOptions *dst, PadAxisOptions *src)
{
    *dst = *src;
}
