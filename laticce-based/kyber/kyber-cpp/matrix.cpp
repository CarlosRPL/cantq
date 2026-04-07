#include "matrix.h"
#include "poly.h"
#include "prng.h"

void polyvec_inner(Poly result, const PolyVec a, const PolyVec b) {
      Poly acc = {};
      Poly tmp;
      for (int i = 0; i < K; i++) {
          poly_mul(tmp, a[i], b[i]);
          poly_add(acc, acc, tmp);
    }
      memcpy(result, acc, sizeof(Poly));
}
 void matrix_vec_mul(PolyVec result, const PolyMatrix M, const PolyVec v) {
    for (int i = 0; i < K; i++)
        polyvec_inner(result[i], M[i], v);
}
 void matrix_T_vec_mul(PolyVec result, const PolyMatrix M, const PolyVec v) {
    for (int i = 0; i < K; i++) {
        // coluna i de M = linha i de M^T
        PolyVec col_i;
        for (int j = 0; j < K; j++)
            memcpy(col_i[j], M[j][i], sizeof(Poly));
        polyvec_inner(result[i], col_i, v);
    }
}
 void generate_A(PolyMatrix A, uint32_t seed) {
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < K; j++) {
            uint32_t s = derive(seed, (uint32_t)(i * 100 + j));
            for (int c = 0; c < N; c++) {
                s = derive(s, c);
                A[i][j][c] = (int16_t)(s % Q);
            }
        }
    }
}
