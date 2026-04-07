#include "compress.h"

 void compress_poly(int16_t out[N], const Poly p, int d) {
    for (int i = 0; i < N; i++) {
        // round((2^d / Q) * p[i]) mod 2^d
        int32_t num = ((int32_t)p[i] << d);
        out[i] = (int16_t)((num + Q / 2) / Q) & ((1 << d) - 1);
    }
}

 void decompress_poly(Poly out, const int16_t in[N], int d) {
    for (int i = 0; i < N; i++) {
        // round((Q / 2^d) * in[i])
        int32_t num = (int32_t)in[i] * Q;
        out[i] = (int16_t)((num + (1 << (d - 1))) >> d);
    }
}
