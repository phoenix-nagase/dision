#ifndef PSYQ_LIBPRESS_H
#define PSYQ_LIBPRESS_H

#include "types.h"
#include "psyq/libetc.h"

/* Prototypes, as the SDK declares them. */
extern int DecDCTBufSize(u_int *bs);
extern void DecDCTReset(int mode);
extern void DecDCTin(u_int *buf, int mode);
extern DmaHandler DecDCTinCallback(DmaHandler func);
extern int DecDCTinSync(int mode);
extern void DecDCTout(u_int *buf, int size);
extern DmaHandler DecDCToutCallback(DmaHandler func);
extern int DecDCToutSync(int mode);
extern void DecDCTvlc(u_int *bs, u_int *buf);
extern int DecDCTvlc2(u_int *bs, u_int *buf, u_short *table);
extern int DecDCTvlcSize2(int size);
extern void DecDCTvlcBuild(u_short *table);

#endif /* PSYQ_LIBPRESS_H */
