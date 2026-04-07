#ifndef MATRIX_H
#define MATRIX_H

#include "types.h"

// produto interno de vetores de polinômios
void polyvec_inner(Poly result, const PolyVec a, const PolyVec b);

// M × v
void matrix_vec_mul(PolyVec result, const PolyMatrix M, const PolyVec v);

// M^T × v
void matrix_T_vec_mul(PolyVec result, const PolyMatrix M, const PolyVec v);

// gera matriz A determinística
void generate_A(PolyMatrix A, uint32_t seed);

#endif
