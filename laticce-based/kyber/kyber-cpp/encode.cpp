#include "encode.h"

 void encode_message(Poly out, const uint8_t *bits, int nbits) {
    int meio = Q / 2;
    memset(out, 0, sizeof(Poly));
    for (int i = 0; i < N && i < nbits; i++)
        out[i] = bits[i] ? (int16_t)meio : 0;
}
 
 void decode_message(uint8_t *bits, const Poly p, int nbits) {
    int meio = Q / 2;
    for (int i = 0; i < nbits && i < N; i++) {
        int c = mod_q(p[i]);
        // mais perto de q/2 → bit 1, mais perto de 0 ou q → bit 0
        int d0   = c < Q/2 ? c : Q - c;        // distância para 0
        int dmid = c > meio ? c - meio : meio - c; // distância para q/2
        bits[i] = (c > Q/4 && c < 3*Q/4) ? 1 : 0;
    }
}
 void bytes_para_bits(uint8_t *bits, const uint8_t *data, int nbytes) {
    for (int i = 0; i < nbytes; i++)
        for (int b = 7; b >= 0; b--)
            bits[i*8 + (7-b)] = (data[i] >> b) & 1;
}
 
void bits_para_bytes(uint8_t *data, const uint8_t *bits, int nbytes) {
    for (int i = 0; i < nbytes; i++) {
        data[i] = 0;
        for (int b = 0; b < 8; b++)
            data[i] = (data[i] << 1) | bits[i*8 + b];
    }
}
