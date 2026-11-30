#include<stdio.h>
#include<stdint.h>
#include "des.h"
#include "des_table.h"
uint64_t hoan_vi(uint64_t input, int IP[] ,int n_in, int n_out){
    uint64_t output = 0;
    for( int i=0; i < n_out; i++){
        int b = (input >>(n_in - IP[i])) & 1;
        output = (output << 1) | b;
    }
return output; 
}
uint64_t dich_trai(uint64_t x, int s){
    return ((x << s)|(x >> (28-s))) & (0xFFFFFFF);
}
void lap_lich_khoa(uint64_t key, uint64_t K[16]) {
    uint64_t key56 = hoan_vi(key, PC1, 64, 56);

    uint64_t C = key56 >> 28;
    uint64_t D = key56 & 0xFFFFFFF;
    for (int i=0; i<16; i++){
        C= dich_trai(C, SHIFT[i]);
        D= dich_trai(D,SHIFT[i]);
        uint64_t k = hoan_vi((C<<28)|D, PC2, 56,48);
        K[i]=k;
    }
}
uint64_t mo_rong(uint64_t R){
    return hoan_vi(R,E, 32,48);

}
void lap_bang_nguoc(int IP[], int IP_nguoc[]) {
    for (int i = 0; i < 64; i++) {
        IP_nguoc[IP[i] - 1] = i + 1;
    }
}
uint64_t hoan_vi_dau(uint64_t x) {
    return hoan_vi(x, IP, 64, 64);
}

uint64_t hoan_vi_cuoi(uint64_t x) {
    int IP_nguoc[64];

    lap_bang_nguoc(IP, IP_nguoc);

    return hoan_vi(x, IP_nguoc, 64, 64);
}
uint32_t hoan_vi_P(uint32_t s) {
    return hoan_vi(s, P, 32, 32);
}
uint32_t ham_vong(uint64_t k, uint32_t R) {
    uint64_t u = mo_rong(R) ^ k;

    uint32_t s = 0;

    for (int i = 0; i < 8; i++) {
        uint8_t B = (u >> (42 - 6*i)) & 0x3F;

        int row = ((B >> 5) << 1) | (B & 1);
        int col = (B >> 1) & 0xF;

        int value = S[i][row * 16 + col];

        s = (s << 4) | value;
    }

    return hoan_vi_P(s);
}


uint64_t ma_hoa(uint64_t input, uint64_t key) {
  
    uint64_t result = hoan_vi_dau(input);

  
    uint32_t L = result >> 32;
    uint32_t R = result & 0xFFFFFFFF;

   
    uint64_t K[16];
    lap_lich_khoa(key, K);

   
    for (int i = 0; i < 16; i++) {
        uint32_t temp = R;

        R = L ^ ham_vong(K[i], R);
        L = temp;
    }

    
    uint64_t output = ((uint64_t)R << 32) | L;

    
    return hoan_vi_cuoi(output);
}

