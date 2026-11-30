#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include "des_ctr.h"

int main(void)
{
    uint64_t key = 0x133457799BBCDFF1ULL;
    uint64_t counter = 0x0000000000000001ULL;

    uint64_t plaintext[3] = {
        0x0123456789ABCDEFULL,
        0x1111111111111111ULL,
        0x2222222222222222ULL
    };

    uint64_t ciphertext[3];
    uint64_t decrypted[3];

    int n = 3;

    // Ma hoa
    des_ctr(plaintext, ciphertext, n, key, counter);

    // Giai ma
    des_ctr(ciphertext, decrypted, n, key, counter);

    printf("PLAINTEXT:\n");

    for (int i = 0; i < n; i++)
        printf("%016llx" PRIX64 "\n", plaintext[i]);

    printf("\nCIPHERTEXT:\n");

    for (int i = 0; i < n; i++)
        printf("%016llx" PRIX64 "\n", ciphertext[i]);

    printf("\nDECRYPTED:\n");

    for (int i = 0; i < n; i++)
        printf("%016llx" PRIX64 "\n", decrypted[i]);

    return 0;
}