# Utilitários de serialização  (bytes ↔ bits)
from kyberapi import *
def bytes_para_bits(data: bytes) -> list:
    bits = []
    for byte in data:
        for i in range(7, -1, -1):
            bits.append((byte >> i) & 1)
    return bits

def bits_para_bytes(bits: list) -> bytes:
    # Garante múltiplo de 8
    while len(bits) % 8:
        bits.append(0)
    result = []
    for i in range(0, len(bits), 8):
        byte = 0
        for b in bits[i:i+8]:
            byte = (byte << 1) | b
        result.append(byte)
    return bytes(result)

def cifrar_mensagem(kyber: Kyber, chave_publica: tuple, mensagem: bytes) -> list:
    """Cifra uma mensagem de bytes dividindo em blocos de n bits."""
    n = kyber.n
    bits = bytes_para_bits(mensagem)
    # Padding para múltiplo de n
    while len(bits) % n:
        bits.append(0)

    blocos = []
    for i in range(0, len(bits), n):
        bloco_bits = bits[i:i+n]
        ct = kyber.encrypt(chave_publica, bloco_bits)
        blocos.append(ct)
    return blocos

def decifrar_mensagem(kyber: Kyber, chave_secreta: list, blocos: list, tamanho_original: int) -> bytes:
    """Decifra blocos e retorna os bytes originais."""
    bits = []
    for ct in blocos:
        bits.extend(kyber.decrypt(chave_secreta, ct))
    # Remove padding
    bits = bits[:tamanho_original * 8]
    return bits_para_bytes(bits)


# Demo

if __name__ == "__main__":
    print("  Kyber escalável — demo")

    print("\n[1] Parâmetros MINI (n=8, k=2, q=60)")
    kyber_mini = Kyber(params=Params.MINI, semente=42)
    pk, sk = kyber_mini.keygen(sk_seed=7)

    for bit in [0, 1]:
        u, v = kyber_mini.encrypt(pk, [bit])
        recuperado = kyber_mini.decrypt(sk, (u, v))
        print(f"  Enviado: {bit}  →  Recebido: {recuperado[0]}  {'OK' if recuperado[0] == bit else 'ERRO'}")

    #2. Versão K512 cifrando uma string
    print("\n[2] Parâmetros K512 (n=256, k=2, q=3329) — cifrando texto")
    kyber = Kyber(params=Params.K512, semente=0xABCD1234)
    pk, sk = kyber.keygen()

    mensagem = b"clube de regatas vasco da gama"
    print(f"  Mensagem original : {mensagem}")

    blocos = cifrar_mensagem(kyber, pk, mensagem)
    print(f"  Blocos cifrados   : {len(blocos)} bloco(s)")

    recuperada = decifrar_mensagem(kyber, sk, blocos, len(mensagem))
    print(f"  Mensagem decifrada: {recuperada}")
    print(f"  Integro?          : {mensagem == recuperada}")

    # ── 3. Tamanho do ciphertext com compressão ───────────────
    print("\n[3] Impacto da compressão")
    u_comp, v_comp = blocos[0]
    bits_u = sum(kyber.du * kyber.n for _ in u_comp)
    bits_v = kyber.dv * kyber.n
    bits_sem = kyber.k * kyber.n * 12 + kyber.n * 12 
    print(f"  Bits por bloco SEM compressão : ~{bits_sem}")
    print(f"  Bits por bloco COM compressão : {bits_u + bits_v}")
    print(f"  Reducao de {100*(1 - (bits_u+bits_v)/bits_sem):.1f}%")

    print("\n[4] Regenerando A da mesma semente (determinístico)")
    A1 = generate_A(0xABCD1234, 2, 256, 3329)
    A2 = generate_A(0xABCD1234, 2, 256, 3329)
    print(f"  A1[0][0][:4] = {A1[0][0][:4]}")
    print(f"  A2[0][0][:4] = {A2[0][0][:4]}")
    print(f"  Identicas?  A2 : {A1 == A2}")

