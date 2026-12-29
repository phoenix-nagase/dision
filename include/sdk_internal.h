#ifndef SDK_INTERNAL_H
#define SDK_INTERNAL_H

/* Types of the SDK libraries' own objects, which the SDK's headers do not
   declare: only the units that hold library code include this. */

#include "types.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include <psyq/libgte.h>
#include <psyq/libgpu.h>

/* Written as a whole word but read a byte at a time: the storage is a word
   and the byte read takes its low end. */
typedef union {
    int word;
    unsigned char byte;
} WordByte;

/* Formatting initializes the first ten bytes and clears the rest. */
typedef struct {
    u32 status, size;
    u16 next;
    u8 rest[22];
} CardFormatEntry;

extern CardFormatEntry cardFormatEntries[15];
extern int cardReplacementSectors[20];
extern u8 cardFormatFrame[128];

extern CdlCB cdSyncHandler;
extern CdlCB cdReadyHandler;
extern int cdDebugLevel;

/* CD_cw reaches the count for a command 0x100 bytes past its reset flag. */
typedef struct {
    int resetsReady[32];
    int ackHasStatus[32];
    int parameterCount[32];
} CdCommandInfo;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(CdCommandInfo, ackHasStatus) == 0x80, "CD acknowledge flags");
_Static_assert(__builtin_offsetof(CdCommandInfo, parameterCount) == 0x100, "CD parameter counts");
_Static_assert(sizeof(CdCommandInfo) == 0x180, "CD command tables");
#endif
extern WordByte cdDriveStatus;
extern int cdStatusExtra;
extern int cdLidOpenCount;
extern int isoCachedDirectory;
extern int isoCachedLidCount;
extern CdlLOC cdLastPosition;
extern u8 cdLastMode;
extern u8 cdLastCommand;

/* CD_init prints the address of this BIOS diagnostic table. */
typedef struct CdBiosDebug {
    volatile unsigned char *interrupts;
    char *syncResult;
    u8 *lastCommand;
    WordByte *driveStatus;
    CdlLOC *lastPosition;
    const char *revision;
} CdBiosDebug;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CdBiosDebug) == 0x18, "CD BIOS diagnostic pointers");
_Static_assert(sizeof(CdlLOC) == 4, "CD location transfer");
#endif

/* Four bytes read one at a time (an unaligned little-endian word). */
typedef struct {
    unsigned char b[4];
} B4;

/* LIBSPU keeps one extra entry for the unallocated tail. */
typedef struct {
    u32 address;
    u32 size;
} SpuBlock;

#define SPU_BLOCK_FREE 0x80000000U
#define SPU_BLOCK_TAIL 0x40000000U
#define SPU_BLOCK_ADDRESS 0x0FFFFFFFU

extern int spuBlockLimit;
extern int spuLastBlock;
extern SpuBlock *spuBlocks;

/* LIBPAD port record. PadChkMtap indexes these with a 0xF0 stride. */
typedef struct {
    u8 count;
    u8 pad1[3];
    u8 *indices;
} PadCombination;

typedef struct PadVsync {
    void *link;
    int (*handler)(void);
    int (*poll)(void);
    int reserved;
} PadVsync;
extern PadVsync padVsync;

/* SIO0 at 0x1F801040. Transfer data one byte at a time. */
typedef struct {
    u8 data, pad1[3];
    u16 status, pad6;
    u16 mode, control, padC, baud;
} PadSerial;


extern int padWaitFrames[2];
extern unsigned int padRC2Start;
extern unsigned int padRC2Timeout;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PadVsync, reserved) == 12, "pad reserved word");
_Static_assert(sizeof(PadVsync) == 16, "pad interrupt record");
_Static_assert(__builtin_offsetof(PadVsync, handler) == 4, "pad handler");
_Static_assert(__builtin_offsetof(PadVsync, poll) == 8, "pad poll");
#endif

struct PadStateInternal {
    u16 *modes;
    u8 *actuators;
    PadCombination *combinations;
    struct PadStateInternal *slots;
    struct PadStateInternal *field10;
    void (*send)(struct PadStateInternal *);
    int (*receive)(struct PadStateInternal *);
    char pad1C[4];
    u8 *alignment;
    u8 parameter;
    char pad25[3];
    u8 *actData;
    u8 *commandData;
    u8 *directBuffer;
    union {
        u32 word;
        u8 bytes[4];
        struct {
            u8 actLength, length, command, pad37;
        } boot;
        struct {
            u8 actLength, receivedLength, length, command;
        } game;
    } commandState;
    u8 latchedCommand;
    u8 field39;
    char pad3A[2];
    u8 *status;
    u8 *txBuffer;
    u8 rxIndex, txCount;
    u8 phase, index, subIndex;
    u8 state;
    u8 failureCount, pad4B;
    int field4C;
    u8 field50;
    u8 mode[2];
    u8 sameMode;
    char pad54[3];
    u8 actMask[6];
    u8 mapping[6];
    u8 actInfo[0x80];
    u8 modeCount, modeOffset, padE5;
    u16 modeId;
    u8 id, actuatorCount, combinationCount;
    u8 fieldEB;
    union {
        u32 boot;
        struct { u16 bytes, previous; } game;
    } combinationBytes;
};

typedef struct PadStateInternal PadPort;
extern int (*padSerialSteps[5])(PadPort *);
void setRC2wait(unsigned int);
int _padClrIntSio0(void);
void _padWaitRXready(void);
int _padSioRW(PadPort *, int);
int _padSioRW2(PadPort *, int);
void _padSetAct(PadPort *, u8 *, int);
int _padSetActAlign(PadPort *, u8 *);
int _padSetMainMode(PadPort *, int, int);

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PadPort, commandData) == 0x2C, "command pointer");
_Static_assert(__builtin_offsetof(PadPort, commandState.boot.command) == 0x36, "boot command");
_Static_assert(__builtin_offsetof(PadPort, commandState.game.command) == 0x37, "game command");
_Static_assert(__builtin_offsetof(PadPort, phase) == 0x46, "command phase");
_Static_assert(__builtin_offsetof(PadPort, txBuffer) == 0x40, "pad transmit buffer");
_Static_assert(__builtin_offsetof(PadPort, rxIndex) == 0x44, "pad receive index");
_Static_assert(__builtin_offsetof(PadPort, txCount) == 0x45, "pad transmit count");
_Static_assert(__builtin_offsetof(PadPort, actMask) == 0x57, "direct actuator mask");
_Static_assert(__builtin_offsetof(PadPort, actInfo) == 0x63, "actuator information");
_Static_assert(sizeof(PadPort) == 0xF0, "pad port stride");
_Static_assert(__builtin_offsetof(PadPort, field50) == 0x50, "serial gate");
_Static_assert(__builtin_offsetof(PadPort, id) == 0xE8, "port id");
_Static_assert(__builtin_offsetof(PadPort, combinationBytes.game.previous) == 0xEE, "reply comparison");
_Static_assert(__builtin_offsetof(PadPort, mode) == 0x51, "mode bytes");
_Static_assert(__builtin_offsetof(PadPort, mapping) == 0x5D, "mapping bytes");
_Static_assert(__builtin_offsetof(struct PadStateInternal, slots) == 0xC, "pad slots");
_Static_assert(__builtin_offsetof(struct PadStateInternal, status) == 0x3C, "pad status");
_Static_assert(sizeof(PadCombination) == 8, "pad combination stride");
_Static_assert(sizeof(struct PadStateInternal) == 0xF0, "pad port stride");
_Static_assert(__builtin_offsetof(struct PadStateInternal, id) == 0xE8, "pad id");
#endif

/* libgpu's table of driver routines (SYS.OBJ): the RCS stamp of sys.c, then
   the routines the library dispatches through, in the SDK's order. The
   library queues most work as addque2(routine, param, size, arg). */
typedef struct {
    const char *version;
    void (*addque)(int (*)(), unsigned long *, int);
    int (*addque2)(); /* Queues both int-returning transfers and void cwc. */
    int (*clr)(RECT *, u_long);
    void (*ctl)(unsigned int);
    int (*cwb)(unsigned int *, int);
    void (*cwc)(void *);
    int (*drs)(RECT *, u_long *);
    int (*dws)(RECT *, u_long *);
    /* SYS registers this as the channel 2 handler. The assembly also
       leaves 1 or the queue depth in v0, unused by the direct callers. */
    DmaHandler exeque;
    int (*getctl)(int);
    int (*otc)(); /* ClearOTagR passes u_long *, the target takes unsigned int *. */
    int (*param)(int);
    int (*reset)(int);
    int (*status)(void);
    int (*sync)(int);
} GpuDriver;

/* libetc's interrupt state (INTR.OBJ). */
typedef struct {
    unsigned short started;
    unsigned short inInterrupt;
    void (*handlers[11])(void);
    unsigned short enMask;
    unsigned short saveMask;
    int savePcr;
    int jmpbuf[12];
    int stack[1024];
} IntrEnv;

/* LIBETC INTR.OBJ installs the DMA and VSync entries during start. */
typedef struct {
    const char *revision;
    DmaSetter setDma;
    InterruptSetter setIntr;
    IntrEnv *(*start)(void);
    IntrEnv *(*stop)(void);
    void *vsync; /* VSyncCallback and VSyncCallbacks use different call forms. */
    IntrEnv *(*restart)(void);
    IntrEnv *env;
} IntrDispatch;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(IntrEnv, inInterrupt) == 2, "interrupt flag");
_Static_assert(__builtin_offsetof(IntrEnv, handlers) == 4, "interrupt handlers");
_Static_assert(__builtin_offsetof(IntrEnv, enMask) == 0x30, "interrupt mask");
_Static_assert(__builtin_offsetof(IntrEnv, jmpbuf) == 0x38, "saved context");
_Static_assert(__builtin_offsetof(IntrEnv, stack) == 0x68, "interrupt stack");
_Static_assert(sizeof(IntrEnv) == 0x1068, "interrupt environment");

_Static_assert(__builtin_offsetof(IntrDispatch, revision) == 0x00, "dispatch revision");
_Static_assert(__builtin_offsetof(IntrDispatch, setDma) == 0x04, "dispatch setDma");
_Static_assert(__builtin_offsetof(IntrDispatch, setIntr) == 0x08, "dispatch setIntr");
_Static_assert(__builtin_offsetof(IntrDispatch, start) == 0x0C, "dispatch start");
_Static_assert(__builtin_offsetof(IntrDispatch, stop) == 0x10, "dispatch stop");
_Static_assert(__builtin_offsetof(IntrDispatch, vsync) == 0x14, "dispatch vsync");
_Static_assert(__builtin_offsetof(IntrDispatch, restart) == 0x18, "dispatch restart");
_Static_assert(__builtin_offsetof(IntrDispatch, env) == 0x1C, "dispatch env");
_Static_assert(sizeof(IntrDispatch) == 0x20, "interrupt dispatch");
#endif

/* A polyline is terminated by this word rather than by its length alone. */
#define GPU_POLYLINE_END 0x55555555

/* libgpu draw queue entry: the function, its parameter, the callback data
   and a copy of the packet (64 entries in each program). */
typedef struct GpuQueue {
    int (*func)();
    unsigned long *param;
    int cbdata;
    unsigned long buf[21];
} GpuQueue;

/* An object of a TMD file, in the table after its header: where its
   vertices, normals and primitives start (offsets from the table) and how
   many there are of each, and its scale. */
typedef struct {
    int vert_top;
    int n_vert;
    int normal_top;
    int n_normal;
    int prim_top;
    int n_prim;
    int scale;
} TmdObject;

/* A primitive packet of a TMD file, as the TMD reader takes it apart: the
   header word (lengths, flags, mode), then by type the colours, texture
   coordinates with the palette and texture page, and the normal and vertex
   indices. Members are named after the reader's debug labels: F flat, G one
   colour or normal per vertex, T textured, 3 or 4 vertices, L lit (with
   normals). */
typedef union {
    unsigned int id;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, vert1, vert2;
    } f3l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, norm1, vert1, norm2, vert2;
    } g3l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad;
        u_short norm0, vert0, vert1, vert2;
    } ft3l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad;
        u_short norm0, vert0, norm1, vert1, norm2, vert2;
    } gt3l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, pad;
    } f3;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_short vert0, vert1, vert2, pad;
    } g3;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, pad1;
    } ft3;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_short vert0, vert1, vert2, pad1;
    } gt3;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, vert1, vert2, vert3, pad;
    } f4l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } g4l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_short norm0, vert0, vert1, vert2, vert3, pad2;
    } ft4l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } gt4l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, vert3;
    } f4;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_char r3, g3, b3, p3;
        u_short vert0, vert1, vert2, vert3;
    } g4;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, vert3;
    } ft4;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_char r3, g3, b3, p3;
        u_short vert0, vert1, vert2, vert3;
    } gt4;
} TmdPacket;

/* The DMA interrupt register (DICR, 0x1F8010F4) by bytes: byte 2 holds the
   channels' interrupt enables (bit n for channel n) and the master enable,
   which libcd's stream code changes a channel at a time. */
typedef struct {
    unsigned char ctl[2];
    unsigned char enable;
    unsigned char flags;
} DmaDicrBytes;

unsigned short _spu_note2pitch(unsigned short center, unsigned short centerFine,
                              unsigned short note, unsigned short fine);
int _spu_pitch2note(unsigned short center, unsigned short centerFine, unsigned short pitch);

/* A zero mask writes the entire register bank. */
typedef struct {
    u32 mask;
    u16 values[32];
} SpuReverbRegisters;

void _spu_setReverbAttr(SpuReverbRegisters *attr);

struct SpuReverbState {
    int mode;
    short left;
    short right;
    int delay;
    int feedback;
};

/* One voice's registers in the SPU (16 bytes each from 0x1F801C00, libspu's
   _spu_RXX): volumes, pitch, start address, envelope settings, the
   envelope's current volume and the loop address. */
typedef struct {
    unsigned short vol_left;
    unsigned short vol_right;
    unsigned short pitch;
    unsigned short addr;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned short envx;
    unsigned short loop_addr;
} SpuVoiceRegs;

/* An ISO 9660 path table record, as libcd's CD_newmedia walks the path
   table: the name's length, the extended attribute length, the directory's
   first sector (little-endian, unaligned), its parent's number and the
   name, padded to an even length. */
typedef struct {
    unsigned char name_len;
    unsigned char ext_len;
    B4 extent;
    unsigned char parent[2];
    char name[2];
} IsoPathRec;

/* An ISO 9660 directory record, as libcd's CD_cachefile walks a directory's
   sector: its length, the extended attribute length, the file's first sector
   and size (both-endian; libcd reads the little-endian halves, unaligned),
   the date, flags, unit size, gap, volume number, and the name. */
typedef struct {
    unsigned char len;
    unsigned char ext_len;
    B4 extent;
    B4 extent_be;
    B4 size;
    B4 size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap;
    unsigned char vol_seq[4];
    unsigned char name_len;
    char name[1];
} IsoDirRec;

/* libgpu's state (SYS.OBJ), one record that ResetGraph clears: the GPU
   type _reset reports, whether the command queue is used, the debug level,
   the reverse flag, the frame buffer's size, the draw-sync callback's
   pending flag and the callback, and the current drawing and display
   environments. */
typedef struct {
    unsigned char type;
    unsigned char que;
    unsigned char debug;
    unsigned char reverse;
    short w;
    short h;
    volatile int drawsync_pending;
    void (*drawsync_cb)(void);
    DRAWENV drawenv;
    volatile DISPENV dispenv;
} GpuEnv;

/* An entry of libcd's directory cache, one per path table record, as
   CD_newmedia fills it: the directory's number (counting from 1), its
   parent's number, its first sector and its name. */
typedef struct {
    int id;
    int parent;
    int extent;
    signed char name[32];
} CdIsoDir;

typedef struct {
    CdlFILE files[64];
    CdIsoDir dirs[128];
    u_long sector[512];
} CdIsoCache;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GpuQueue) == 96, "draw queue stride");
_Static_assert(__builtin_offsetof(GpuQueue, buf) == 12, "inline packet");
_Static_assert(sizeof(CdlFILE) == 24, "file stride");
_Static_assert(sizeof(CdIsoDir) == 44, "directory stride");
_Static_assert(__builtin_offsetof(CdIsoCache, dirs) == 0x600, "directory cache");
_Static_assert(__builtin_offsetof(CdIsoCache, sector) == 0x1C00, "sector buffer");
_Static_assert(sizeof(CdIsoCache) == 0x2400, "ISO cache extent");
#endif

/* libcd's timeout alarm (BIOS.OBJ): the VSync count to give up at, a
   polling count, and the name of the waiting function. */
typedef struct CdAlarm {
    int time;
    int count;
    char *name;
} CdAlarm;

/* The boot library pauses synchronously. The game saves an additional
   word before the callback slots while the Pause command is in flight. */
typedef struct CdReadState {
    volatile int nsector;
    u_long * volatile addr;
    u_long * volatile buf;
    volatile int mode;
    volatile int sectsize;
    volatile int remain;
    volatile int ltime;
    int start;
    volatile int pos;
    CdlCB volatile oldsync;
    CdlCB volatile oldready;
    DmaHandler volatile olddata;
    u_char * volatile result;
} CdReadState;

typedef struct CdReadState45 {
    volatile int nsector;
    u_long * volatile addr;
    u_long * volatile buf;
    volatile int mode;
    volatile int sectsize;
    volatile int remain;
    volatile int ltime;
    int start;
    volatile int pos;
    volatile int pausing;
    CdlCB volatile oldsync;
    CdlCB volatile oldready;
    DmaHandler volatile olddata;
    u_char * volatile result;
} CdReadState45;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CdReadState) == 0x34, "boot CD read state");
_Static_assert(sizeof(CdReadState45) == 0x38, "game CD read state");
_Static_assert(__builtin_offsetof(CdReadState, oldsync) == 0x24, "boot saved sync");
_Static_assert(__builtin_offsetof(CdReadState45, oldsync) == 0x28, "game saved sync");
#endif

/* Root counter register block, with 16 bytes per channel. */
typedef struct {
    volatile u16 count;
    u8 pad02[2];
    s16 mode;
    u8 pad06[2];
    volatile s16 target;
    u8 pad0A[6];
} RCntRegs;

#endif /* SDK_INTERNAL_H */
