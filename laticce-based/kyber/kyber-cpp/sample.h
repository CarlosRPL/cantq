#ifndef SAMPLE_H
#define SAMPLE_H

#include "types.h"

// gera um polinômio com ruído pequeno
void sample_small(Poly out, uint32_t seed, uint32_t idx);

// gera vetor de polinômios
void sample_small_vec(PolyVec out, uint32_t seed, uint32_t base_idx);

#endif
