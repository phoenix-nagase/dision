#ifndef PSYQ_CTYPE_H
#define PSYQ_CTYPE_H

/* Only indices 0 through 127 have known character classes. The original
 * case and output routines can index past them with a high-bit byte. */
extern unsigned char asciiClassTable[];
#define asciiFlags (asciiClassTable + 1)

enum {
    ASCII_UPPER = 1,
    ASCII_LOWER = 2,
    ASCII_DIGIT = 4,
    ASCII_SPACE = 8,
    ASCII_PUNCT = 16,
    ASCII_CONTROL = 32,
    ASCII_HEX_LETTER = 64
};

#endif
