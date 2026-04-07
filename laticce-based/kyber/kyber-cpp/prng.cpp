#include "prng.h"

 uint32_t rotl(uint32_t x, int r) {
    return (x << r) | (x >> (32 - r));
}

 uint32_t derive(uint32_t seed, uint32_t idx) {
    uint32_t x = seed;
    uint32_t y = idx;
    uint32_t z = 0x9E3779B9;
    uint32_t w = 0xBB67AE85;

    for (int i = 0; i < 4; i++) {
        x += y; w ^= x; w = rotl(w, 16);
        z += w; y ^= z; y = rotl(y, 12);
        x += y; w ^= x; w = rotl(w, 8);
        z += w; y ^= z; y = rotl(y, 7);
    }

    return x ^ y ^ z ^ w;
}
