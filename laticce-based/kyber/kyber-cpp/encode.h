#ifndef ENCODE_H
#define ENCODE_H

#include "types.h"
#include "poly.h"
// bits → polinômio
void encode_message(Poly out, const uint8_t *bits, int nbits);

// polinômio → bits
void decode_message(uint8_t *bits, const Poly p, int nbits);

// utilidades
void bytes_para_bits(uint8_t *bits, const uint8_t *data, int nbytes);
void bits_para_bytes(uint8_t *data, const uint8_t *bits, int nbytes);

#endif
