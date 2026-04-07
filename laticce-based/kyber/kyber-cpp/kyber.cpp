#include "kyber.h"

/**
 * KeyGen — gera par de chaves
 * @param pk  saída: chave pública
 * @param sk  saída: chave secreta
 * @param seed_a  semente pública para A (pode ser compartilhada na rede)
 * @param seed_sk semente privada para s (deve ser secreta)
 */
void kyber_keygen(PublicKey &pk, SecretKey &sk,
                  uint32_t seed_a, uint32_t seed_sk) {
    // gera matriz pública A
    PolyMatrix A;
    generate_A(A, seed_a);
 
    // vetor secreto s e erro e0
    PolyVec s, e0;
    sample_small_vec(s,  seed_sk, 0);
    sample_small_vec(e0, seed_sk ^ 0xDEAD, 0);
 
    // t = A·s + e0
    PolyVec As;
    matrix_vec_mul(As, A, s);
    for (int i = 0; i < K; i++)
        poly_add(pk.t[i], As[i], e0[i]);
 
    pk.semente = seed_a;
    memcpy(sk.s, s, sizeof(PolyVec));
}
 
/**
 * Encrypt — encapsula bits usando a chave pública
 * @param ct     saída: ciphertext comprimido
 * @param pk     chave pública do receptor
 * @param bits   array de bits a cifrar (máx N bits)
 * @param nbits  quantidade de bits
 * @param seed_r semente efêmera (diferente a cada chamada)
 */
void kyber_encrypt(Ciphertext &ct, const PublicKey &pk,
                   const uint8_t *bits, int nbits,
                   uint32_t seed_r) {
    PolyMatrix A;
    generate_A(A, pk.semente);
 
    // vetores efêmeros r, e1 e escalar e2
    PolyVec r, e1;
    Poly    e2;
    sample_small_vec(r,  seed_r,          0);
    sample_small_vec(e1, seed_r ^ 0xBEEF, 0);
    sample_small(e2,     seed_r ^ 0xCAFE, 0);
 
    // u = A^T · r + e1
    PolyVec ATr;
    matrix_T_vec_mul(ATr, A, r);
    PolyVec u;
    for (int i = 0; i < K; i++)
        poly_add(u[i], ATr[i], e1[i]);
 
    // v = t·r + e2 + encode(msg)
    Poly tr, msg_poly, v_raw;
    polyvec_inner(tr, pk.t, r);
    encode_message(msg_poly, bits, nbits);
    poly_add(v_raw, tr, e2);
    poly_add(v_raw, v_raw, msg_poly);
 
    // comprime e salva no ciphertext
    for (int i = 0; i < K; i++)
        compress_poly(ct.u[i], u[i], DU);
    compress_poly(ct.v, v_raw, DV);
}
 
/**
 * Decrypt — recupera bits do ciphertext
 * @param bits_out saída: bits recuperados
 * @param nbits    quantidade de bits esperados
 * @param sk       chave secreta
 * @param ct       ciphertext
 */
void kyber_decrypt(uint8_t *bits_out, int nbits,
                   const SecretKey &sk, const Ciphertext &ct) {
    // descomprime u e v
    PolyVec u;
    Poly    v;
    for (int i = 0; i < K; i++)
        decompress_poly(u[i], ct.u[i], DU);
    decompress_poly(v, ct.v, DV);
 
    // recuperado = v - s·u
    Poly su, recuperado;
    polyvec_inner(su, sk.s, u);
    poly_sub(recuperado, v, su);
 
    decode_message(bits_out, recuperado, nbits);
}

