"""
Kyber escalável — inspirado no CRYSTALS-Kyber / FIPS 203 (ML-KEM)
Conceito base do seu código:
  - B é a matriz pública gerada deterministicamente de uma semente
  - s é o vetor secreto do receptor
  - chave_publica = B·s + e  (erro pequeno adicionado)
  - encapsulamento: u = B·r + e1,  v = pk·r + e2 + arredondar(msg)
  - desencapsulamento: recupera = v - s·u  → decodifica bit

 API limpa: KeyGen / Encrypt / Decrypt
"""

import os
import struct
from matematicos import *

# Parâmetros
class Params:
    
    MINI  = dict(n=1,   k=2, q=60,   eta=2, du=5, dv=5)
    K512  = dict(n=256, k=2, q=3329, eta=3, du=10, dv=4)
    K768  = dict(n=256, k=3, q=3329, eta=2, du=10, dv=4)
    K1024 = dict(n=256, k=4, q=3329, eta=2, du=11, dv=5)


class Kyber:
    def __init__(self, params: dict = None, semente: int = None):
        p = params or Params.K512
        self.n   = p["n"]
        self.k   = p["k"]
        self.q   = p["q"]
        self.eta = p["eta"]
        self.du  = p["du"]   # bits de compressão do vetor u
        self.dv  = p["dv"]   # bits de compressão do escalar v

        # Semente pública que gera A — pode ser qualquer inteiro
        self.semente = semente if semente is not None else int.from_bytes(os.urandom(4), "big")
        self.A = generate_A(self.semente, self.k, self.n, self.q)

    #  Geração de chave 
    def keygen(self, sk_seed: int = None) -> tuple:
        """
        Retorna (chave_publica, chave_secreta).
        chave_publica = (semente_A, t)  onde  t = A·s + e
        chave_secreta = s
        """
        sk_seed = sk_seed if sk_seed is not None else int.from_bytes(os.urandom(4), "big")

        # Vetor secreto s — coeficientes pequenos
        s = [sample_small(sk_seed, i, self.n, self.eta) for i in range(self.k)]

        # Erro de geração de chave e0
        e0 = [sample_small(sk_seed ^ 0xDEAD, i, self.n, self.eta) for i in range(self.k)]

        # t = A·s + e0  (chave pública)
        As = matrix_vec_mul(self.A, s, self.n, self.q)
        t  = [poly_add(As[i], e0[i], self.q) for i in range(self.k)]

        chave_publica = (self.semente, t)
        chave_secreta = s
        return chave_publica, chave_secreta

    # Encriptação

    def encrypt(self, chave_publica: tuple, bits: list, r_seed: int = None) -> tuple:
        """
        Encripta uma lista de bits (máx n bits).
        Retorna (u_comp, v_comp) — versão comprimida do ciphertext.
        """
        _, t = chave_publica
        r_seed = r_seed if r_seed is not None else int.from_bytes(os.urandom(4), "big")

        # Vetor aleatório r — coeficientes pequenos
        r  = [sample_small(r_seed, i,            self.n, self.eta) for i in range(self.k)]
        e1 = [sample_small(r_seed ^ 0xBEEF, i,   self.n, self.eta) for i in range(self.k)]
        e2 =  sample_small(r_seed ^ 0xCAFE, 0,   self.n, self.eta)

        # u = A^T · r + e1
        AT  = [[self.A[j][i] for j in range(self.k)] for i in range(self.k)]
        ATr = matrix_vec_mul(AT, r, self.n, self.q)
        u   = [poly_add(ATr[i], e1[i], self.q) for i in range(self.k)]

        # v = t·r + e2 + encode(mensagem)
        tr  = poly_inner(t, r, self.n, self.q)
        msg_poly = encode_message(bits, self.n, self.q)
        v_raw = poly_add(poly_add(tr, e2, self.q), msg_poly, self.q)

        # Compressão do ciphertext
        u_comp = compress_vec(u, self.du, self.q)
        v_comp = compress_poly(v_raw, self.dv, self.q)

        return u_comp, v_comp

    #Decriptação

    def decrypt(self, chave_secreta: list, ciphertext: tuple) -> list:
        """
        Decripta o ciphertext e retorna lista de bits.
        """
        u_comp, v_comp = ciphertext

        # Descomprime
        u     = decompress_vec(u_comp, self.du, self.q)
        v_raw = decompress_poly(v_comp, self.dv, self.q)

        # recuperado = v - s·u
        su = poly_inner(chave_secreta, u, self.n, self.q)
        recuperado = poly_sub(v_raw, su, self.q)

        return decode_message(recuperado, self.q)



