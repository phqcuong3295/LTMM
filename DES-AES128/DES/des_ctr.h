#ifndef DES_CTR_H
#define DES_CTR_H

#include <stdint.h>

void des_ctr(const uint64_t input[],
             uint64_t output[],
             int n,
             uint64_t key,
             uint64_t counter);

#endif