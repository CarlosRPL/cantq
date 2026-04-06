
import hashlib

# Aritmética polinomial em  Z_q[x]/(x^n + 1)
def poly_add(a, b, q):
    return [(a[i] + b[i]) % q for i in range(len(a))]

def poly_sub(a, b, q):
    return [(a[i] - b[i]) % q for i in range(len(a))]

def poly_mul(a, b, n, q):
    """Multiplicação em Z_q[x]/(x^n + 1)  — naïve O(n²)"""
    result = [0] * n
    for i in range(n):
        for j in range(n):
            idx = (i + j) % n
            sinal = -1 if (i + j) >= n else 1
            result[idx] = (result[idx] + sinal * a[i] * b[j]) % q
    return result

def poly_inner(vec_a, vec_b, n, q):
    """Produto interno de dois vetores de polinômios"""
    acc = [0] * n
    for a, b in zip(vec_a, vec_b):
        acc = poly_add(acc, poly_mul(a, b, n, q), q)
    return acc

def matrix_vec_mul(M, v, n, q):
    """M (k×k de polinômios) × v (k de polinômios) → vetor k"""
    k = len(M)
    return [poly_inner(M[i], v, n, q) for i in range(k)]


# Geração determinística de A a partir de semente

def _prng_stream(seed: int, num_bytes: int) -> bytes:
    """
    Deriva bytes pseudo-aleatórios de um inteiro semente via SHA-256 em modo counter.
    Simula o XOF (SHAKE-128) do Kyber real.
    """
    seed_bytes = seed.to_bytes(8, "big") if isinstance(seed, int) else seed
    output = b""
    counter = 0
    while len(output) < num_bytes:
        h = hashlib.sha256(seed_bytes + counter.to_bytes(4, "big")).digest()
        output += h
        counter += 1
    return output[:num_bytes]

def generate_A(seed: int, k: int, n: int, q: int):
    """
    Gera a matriz pública A (k×k de polinômios) de forma determinística.
    Quem conhece a semente pode recriar A — ela pode ser pública.
    """
    A = []
    for i in range(k):
        row = []
        for j in range(k):
            raw = _prng_stream(seed ^ (i * 100 + j), n * 2)
            coefs = [int.from_bytes(raw[x:x+2], "big") % q for x in range(0, n*2, 2)]
            row.append(coefs)
        A.append(row)
    return A

def sample_small(seed: int, idx: int, n: int, eta: int) -> list:
    """
    Amostra um polinômio com coeficientes pequenos em [-eta, eta].
    Simula o CBD (Centered Binomial Distribution) do Kyber.
    """
    raw = _prng_stream(seed ^ (idx * 999), n * 2)
    poly = []
    for x in range(0, n * 2, 2):
        byte = int.from_bytes(raw[x:x+2], "big")
        bits_a = bin(byte >> 8).count("1")
        bits_b = bin(byte & 0xFF).count("1")
        coef = (bits_a - bits_b) % (2 * eta + 1)
        if coef > eta:
            coef -= (2 * eta + 1)
        poly.append(coef)
    return poly


# Compressão / Descompressão  (técnica central do Kyber)

def compress(x: int, d: int, q: int) -> int:
    """
    Comprime um coeficiente de Z_q para d bits.
    Fórmula: round( (2^d / q) * x ) mod 2^d
    """
    return round((1 << d) * x / q) % (1 << d)

def decompress(y: int, d: int, q: int) -> int:
    """
    Descomprime d bits de volta para Z_q.
    Fórmula: round( (q / 2^d) * y )
    """
    return round(q * y / (1 << d))

def compress_poly(poly, d, q):
    return [compress(c, d, q) for c in poly]

def decompress_poly(poly, d, q):
    return [decompress(c, d, q) for c in poly]

def compress_vec(vec, d, q):
    return [compress_poly(p, d, q) for p in vec]

def decompress_vec(vec, d, q):
    return [decompress_poly(p, d, q) for p in vec]


# Codificação de mensagem  (1 bit por coeficiente)

def encode_message(bits: list, n: int, q: int) -> list:
    """Mapeia cada bit 0/1 para 0 ou q//2 nos coeficientes do polinômio"""
    meio = q // 2
    poly = [0] * n
    for i, b in enumerate(bits[:n]):
        poly[i] = meio if b else 0
    return poly

def decode_message(poly: list, q: int) -> list:
    """Recupera bits: coeficiente próximo de q//2 → 1, próximo de 0 → 0"""
    meio = q // 2
    return [1 if abs(c - meio) < abs(c) and abs(c - meio) < abs(c - q) else 0
            for c in poly]


