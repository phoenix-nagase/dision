#ifndef OVL4_STRUCTS_H
#define OVL4_STRUCTS_H

/* Structures of overlay 4 (ACE.BPB entry 4) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct {
    int f0;
    union {
        u8 cells[25 * 44];
        int words[25 * 11];
    } text;
    u8 column, row, f452, f453;
} Ovl4Text;

#endif /* OVL4_STRUCTS_H */
