#ifndef OVL3_FUNCTIONS_H
#define OVL3_FUNCTIONS_H

/* Prototypes of the functions of overlay 3 (ACE.BPB entry 3). */

#include "structs.h"

extern void requestStreamReset(void *, void (*)(s32));
void initCreditsMarker(St_8011B328 *);
void initCreditsPictures(Ovl3Records *);
extern void ovl3UploadImages(void);
extern void initCreditsStreamState(void *);
extern void markCreditsStreamComplete(s32 unused);
u_long *drawCreditsStreamEntry(struct MovieStreamState *s, u_long *cursor, u_long *ot, int start);
u_long *drawCreditsPictureTiles(struct MovieStreamState *, u_long *, u_long *);

#endif /* OVL3_FUNCTIONS_H */
