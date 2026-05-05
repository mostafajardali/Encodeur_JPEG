#include "DCT.h"
#include <math.h>
#include <stdint.h>

#define PI 3.14159265358979323846

static double alpha(int n)
{
    return (n == 0) ? (1.0 / sqrt(2.0)) : 1.0;
}

void dct_naive(int16_t *block)
{
    double output[64];

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            double somme = 0.0;

            for (int x = 0; x < 8; x++)
            {
                for (int y = 0; y < 8; y++)
                {
                    somme += ((double)block[x * 8 + y] - 128.0)
                           * cos((2 * x + 1) * i * PI / 16.0)
                           * cos((2 * y + 1) * j * PI / 16.0);
                }
            }

            output[i * 8 + j] = 0.25 * alpha(i) * alpha(j) * somme;
        }
    }

    for (int k = 0; k < 64; k++)
    {
        block[k] = (int16_t)round(output[k]);
    }
}