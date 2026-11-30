#include "des.h"
#include "des_ctr.h"

void des_ctr(const uint64_t input[],
             uint64_t output[],
             int n,
             uint64_t key,
             uint64_t counter)
{
    for (int i = 0; i < n; i++)
    {
        uint64_t S = ma_hoa(counter, key);

        output[i] = input[i] ^ S;

        counter++;
    }
}