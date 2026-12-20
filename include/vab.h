#ifndef VAB_H
#define VAB_H

/* Boot program LIBSND state. The bank opener owns the slot transitions. */
enum { VAB_FREE = 0, VAB_READY = 1, VAB_PENDING = 2, VAB_SLOTS = 16 };

extern unsigned char vabState[];
extern unsigned int vabBodySize[];
extern unsigned short vabCount;
extern unsigned int vabSpuAddress[];

typedef int (*VabAllocator)(int size, int address, int bank);
extern int _SsVabOpenHeadWithMode(unsigned char *, short, VabAllocator, int);
extern void _spu_setInTransfer(int);

#endif
