#include <stdio.h>
#include <stdint.h>
#include "des.h"

int main() {
    uint64_t input = 0x0123456789ABCDEF;
    uint64_t key = 0x133457799BBCDFF1;

    printf("Ban ro: %016llX\n", (unsigned long long)input);
    printf("Khoa:   %016llX\n\n", (unsigned long long)key);

    uint64_t output = ma_hoa(input, key);

    printf("Ban ma: %016llX\n", (unsigned long long)output);

    return 0;
}
