#ifndef PSYQ_LIBETC_H
#define PSYQ_LIBETC_H

#include "types.h"

typedef void (*InterruptHandler)(void);
typedef InterruptHandler (*InterruptSetter)(int, InterruptHandler);
extern InterruptHandler InterruptCallback(int channel, InterruptHandler handler);

typedef void (*DmaHandler)(void);
typedef DmaHandler (*DmaSetter)(int, DmaHandler);
extern DmaHandler DMACallback(int channel, DmaHandler handler);

/* Prototypes, as the SDK declares them. */
/* Callers save full words. The interrupt mask port itself is 16 bits. */
extern int SetIntrMask(int value);
extern int CheckCallback(void);
extern int GetVideoMode(void);
extern void PadInit(int mode);
extern u_int PadRead(int id);
extern void PadStop(void);
extern int ResetCallback(void);
extern int RestartCallback(void);
extern int SetVideoMode(int mode);
extern int StopCallback(void);
extern int VSync(int mode);
extern int VSyncCallback(void (*f)(void));

#endif /* PSYQ_LIBETC_H */
