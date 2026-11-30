#ifndef DES_H
#define DES_H

#include <stdint.h>

uint64_t hoan_vi(uint64_t input, int table[],
                 int n_in, int n_out);

uint64_t dich_trai(uint64_t x, int s);

void lap_lich_khoa(uint64_t key, uint64_t K[16]);

uint64_t ma_hoa(uint64_t input, uint64_t key);

#endif
