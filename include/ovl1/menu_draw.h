#ifndef OVL1_MENU_DRAW_H
#define OVL1_MENU_DRAW_H

#include "ovl1/structs.h"

extern u8 menuGlyphWidths3[96];
extern u8 menuGlyphWidths4[96];
extern MenuDiscCheck *menuDiscCheck;
extern s32 (*menuDrawFilters[4])(void);

/* The dispatcher consumes the opcode. Each writer returns the next opcode. */
typedef void *(*MenuCommandHandler)(void *, u_long *, Unk800DD9DC_20 *);
extern MenuCommandHandler menuCommandHandlers[7];
extern Ovl1Handler menuPageCallbacks[32];

void *appendMenuTile(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *appendMenuSprite(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *appendMenuTexturePageMode(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *appendMenuTexturedQuad(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *appendMenuDrawArea(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *setMenuDrawState(void *command, u_long *ot, Unk800DD9DC_20 *o);
void *appendMenuLine(void *command, u_long *ot, Unk800DD9DC_20 *o);

#endif
