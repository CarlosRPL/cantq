#ifndef TYPES_H
#define TYPES_H
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "params.h"

typedef int16_t Poly[N];
typedef Poly PolyVec[K];
typedef PolyVec PolyMatrix[K];

typedef struct {
    uint32_t semente;
    PolyVec t;
} PublicKey;

typedef struct {
    PolyVec s;
} SecretKey;

typedef struct {
    int16_t u[K][N];
    int16_t v[N];
} Ciphertext;

#endif
