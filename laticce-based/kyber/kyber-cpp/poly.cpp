#include "poly.h"
  int16_t mod_q(int32_t x) {
    int16_t r = (int16_t)(x % Q);
    return r < 0 ? r + Q : r;
}
 void poly_add(Poly result, const Poly a, const Poly b){
  for (int i=0;i<N;i++) 
    result[i]=mod_q(a[i]+b[i]);
}
void poly_sub(Poly result, const Poly a, const Poly b){
  for (int i=0;i<N;i++) 
    result[i]=mod_q((int32_t)a[i]-b[i]);
}
void poly_mul(Poly result, const Poly a, const Poly b) {
    int32_t tmp[N] = {0};
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int idx = i + j;
            int32_t prod = (int32_t)a[i] * b[j];

            if (idx >= N) {
                idx -= N;
                tmp[idx] -= prod;
            } else {
                tmp[idx] += prod;
            }
        }
    }

    // só aqui aplica mod_q
    for (int i = 0; i < N; i++)
        result[i] = mod_q(tmp[i]);
}
