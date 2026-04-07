#include "sample.h"
#include "prng.h"
#include "poly.h"

 void sample_small(Poly out, uint32_t seed, uint32_t idx) {
    uint32_t s = derive(seed, idx * 999);
    for (int c = 0; c < N; c++) {
        s = derive(s, c);
        uint8_t hi = (s >> 8) & 0xFF;
        uint8_t lo =  s       & 0xFF;
        int bits_a = __builtin_popcount(hi); // conta bits 1
        int bits_b = __builtin_popcount(lo);
        int coef   = bits_a - bits_b;        // range [-8, 8] clampado pelo eta
        // clamp para [-eta, eta]
        if (coef >  ETA) coef =  ETA;
        if (coef < -ETA) coef = -ETA;
        out[c] = (int16_t)mod_q(coef);
    }
}
 
 void sample_small_vec(PolyVec out, uint32_t seed, uint32_t base_idx) {
    for (int i = 0; i < K; i++)
        sample_small(out[i], seed, base_idx + i);
}
 
