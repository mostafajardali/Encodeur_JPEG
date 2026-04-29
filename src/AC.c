#include "huffman.h"
#include "quantificateur.h"
#include "huffman.h"

uint64_t *encode_AC(format_zigzag T)
{
    uint64_t *res = malloc(64 * sizeof(uint64_t));
    int s = 0;
    int nb_zeros = 0;

    for (int i = 1; i < 64; i++)
    {
        int coeff = T.Y[i];

        if (coeff == 0)
        {
            int all_zero = 1;
            for (int k = i; k < 64; k++)
                if (T.Y[k] != 0)
                {
                    all_zero = 0;
                    break;
                }
            if (all_zero)
            {
                res[s++] = 0x00;
                break;
            }
            nb_zeros++;
            if (nb_zeros == 16)
            {
                res[s++] = 0xF0;
                nb_zeros = 0;
            }
        }
        else
        {
            int m = magnitude(coeff);
            uint8_t symbol = (nb_zeros << 4) | m;
            res[s++] = symbol;
            nb_zeros = 0;
        }
    }
    return res;
}