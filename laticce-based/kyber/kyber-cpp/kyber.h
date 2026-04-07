#ifndef KYBER_H
#define KYBER_H

#include "compress.h"
#include "encode.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "types.h"
#include "matrix.h"
#include "sample.h"
#include "prng.h"
#include "poly.h"

// gera chaves
void kyber_keygen(PublicKey &pk, SecretKey &sk,
                  uint32_t seed_a, uint32_t seed_sk);

// cifra
void kyber_encrypt(Ciphertext &ct, const PublicKey &pk,
                   const uint8_t *bits, int nbits,
                   uint32_t seed_r);

// decifra
void kyber_decrypt(uint8_t *bits_out, int nbits,
                   const SecretKey &sk, const Ciphertext &ct);

#endif
