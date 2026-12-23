#ifndef PSYQ_CTYPE_H
#define PSYQ_CTYPE_H

/* Only indices 0 through 127 have known character classes. The original
 * case and output routines can index past them with a high-bit byte. */
extern unsigned char asciiFlags[];

enum {
    ASCII_UPPER = 1,
    ASCII_LOWER = 2,
    ASCII_DIGIT = 4
};

#endif
