#ifndef OVL3_FUNCTIONS_H
#define OVL3_FUNCTIONS_H

/* Prototypes of the functions of overlay 3 (ACE.BPB entry 3). */

#include "structs.h"

extern void func_8002C6A8(void *, void (*)(s32));
extern void func_8002C928(int, int, int, int, void *);
void func_8011B328(St_8011B328 *);
void func_8011B39C(Ovl3Records *);
extern void ovl3UploadImages(void);
extern void func_8011C100(void *);
extern int func_8011C2A0(void);
u_long *func_8011D474(struct S_800BD054 *s, u_long *cursor, u_long *ot, int start);
u_long *func_8011D59C(struct S_800BD054 *, u_long *, u_long *);

#endif /* OVL3_FUNCTIONS_H */
