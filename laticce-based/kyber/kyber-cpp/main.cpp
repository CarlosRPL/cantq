


#include <cstdio>
#include <cstring>
#include <cstdint>

#include "kyber.h"

// ─────────────────────────────────────────────
// Demo
// ─────────────────────────────────────────────
 
int main() {
    printf("Kyber-512 C++ — demo para dispositivos fracos\n\n");
 
    // sementes (em produção: vêm de um RNG seguro)
    uint32_t seed_a  = 0xABCD1234;  // semente pública da rede
    uint32_t seed_sk = 0xDEADBEEF;  // semente privada do receptor
    uint32_t seed_r  = 0xCAFEBABE;  // semente efêmera do remetente
 
    PublicKey pk;
    SecretKey sk;
    kyber_keygen(pk, sk, seed_a, seed_sk);
    printf("[1] Chaves geradas\n");
    printf("    t[0][0..3] = %d %d %d %d\n",
           pk.t[0][0], pk.t[0][1], pk.t[0][2], pk.t[0][3]);
 
    // ── teste bit a bit ──
    printf("\n[2] Teste bit a bit\n");
    for (int bit = 0; bit <= 1; bit++) {
        uint8_t b_in  = (uint8_t)bit;
        uint8_t b_out = 0;
        Ciphertext ct;
        kyber_encrypt(ct, pk, &b_in, 1, seed_r ^ bit);
        kyber_decrypt(&b_out, 1, sk, ct);
        printf("    Enviado: %d  Recebido: %d  %s\n",
               bit, b_out, bit == b_out ? "OK" : "ERRO");
    }
 
    // ── cifra uma string ──
    printf("\n[3] Cifrando string completa\n");
    const char *msg    = "clube de regatas vasco da gama";
    int         nbytes = (int)strlen(msg);
    int         nbits  = nbytes * 8;
 
    // aloca bits em stack (30 bytes × 8 = 240 bits < N=256)
    uint8_t bits_in[N]  = {};
    uint8_t bits_out[N] = {};
    bytes_para_bits(bits_in, (const uint8_t*)msg, nbytes);
 
    Ciphertext ct;
    kyber_encrypt(ct, pk, bits_in, nbits, seed_r);
    kyber_decrypt(bits_out, nbits, sk, ct);
 
    uint8_t msg_rec[64] = {};
    bits_para_bytes(msg_rec, bits_out, nbytes);
 
    printf("    Original : %s\n", msg);
    printf("    Decifrado: %s\n", msg_rec);
    printf("    Integro? : %s\n",
           memcmp(msg, msg_rec, nbytes) == 0 ? "SIM" : "NAO");
 
    // ── tamanho do ciphertext ──
    printf("\n[4] Tamanho do ciphertext\n");
    int bits_u    = K * N * DU;
    int bits_v    = N * DV;
    int bits_sem  = K * N * 12 + N * 12;
    printf("    Sem compressao : %d bits\n", bits_sem);
    printf("    Com compressao : %d bits\n", bits_u + bits_v);
    printf("    Reducao        : %.1f%%\n",
           100.0 * (1.0 - (double)(bits_u + bits_v) / bits_sem));
 
    printf("\n[5] A e deterministica?\n");
    PolyMatrix A1, A2;
    generate_A(A1, seed_a);
    generate_A(A2, seed_a);
    printf("    A1[0][0][0..3] = %d %d %d %d\n",
           A1[0][0][0], A1[0][0][1], A1[0][0][2], A1[0][0][3]);
    printf("    A2[0][0][0..3] = %d %d %d %d\n",
           A2[0][0][0], A2[0][0][1], A2[0][0][2], A2[0][0][3]);
    printf("    Identicas?     : %s\n",
           memcmp(A1, A2, sizeof(PolyMatrix)) == 0 ? "SIM" : "NAO");
 
    return 0;
}
 
