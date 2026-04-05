#basear no conceito de associatividade B sendo a mensagem rBs
# r sendo o seu vetor, s o que faz gerar a mensagem e B a matriz
# e ai soma com um erro e da certo

mod=31
matrix=[[3,-1],[5,2]]
s=[2,-1]
r=[1,2]
erro=[1,-1]
#versão mini do algoritimomod = 31
def multiplicar_matrix(M, v, q):
    return [sum(M[i][j] * v[j] for j in range(len(v))) % q for i in range(len(M))]

def produto_interno(a, b, q):
    return sum(a[i] * b[i] for i in range(len(a))) % q

def arredondar_erro(valor, q):
    meio = q // 2
    return 1 if abs(valor - meio) < min(valor, q - valor) else 0

def mandar_info(mensagem, chave_publica, q):
    u = multiplicar_matrix(matrix, r, q)
    v = (produto_interno(chave_publica, r, q) + erro[1] + mensagem * (q // 2)) % q
    return u, v

def receber_info(u, v, s, q):
    recuperado = (v - produto_interno(s, u, q)) % q
    return arredondar_erro(recuperado, q)

chave_publica = multiplicar_matrix(matrix, s, mod)

u, v = mandar_info(0, chave_publica, mod)
print(receber_info(u, v, s, mod))

u, v = mandar_info(1, chave_publica, mod)
print(receber_info(u, v, s, mod))
