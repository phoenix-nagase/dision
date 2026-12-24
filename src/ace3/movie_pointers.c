#include "common.h"
#include "movie_stream.h"

/* The resident allocates StreamDisplay with two five-entry tables.
 * Overlay 3 replaces the pointer with its own larger Ovl3State. */
void *movieDisplayState;
MovieStreamState *movieStreamState;
