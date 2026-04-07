#ifndef COMPRESS_H
#define COMPRESS_H

#include "types.h"

// comprime polinômio
void compress_poly(int16_t out[N], const Poly p, int d);

// descomprime polinômio
void decompress_poly(Poly out, const int16_t in[N], int d);

#endif
