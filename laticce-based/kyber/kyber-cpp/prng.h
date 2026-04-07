#ifndef PRNG_H
#define PRNG_H

#include <stdint.h>

uint32_t derive(uint32_t seed, uint32_t idx);

#endif
