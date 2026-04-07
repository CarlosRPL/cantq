#ifndef POLY_H
#define POLY_H

#include "types.h"

int16_t mod_q(int32_t x);
void poly_add(Poly r, const Poly a, const Poly b);
void poly_sub(Poly r, const Poly a, const Poly b);
void poly_mul(Poly r, const Poly a, const Poly b);

#endif
