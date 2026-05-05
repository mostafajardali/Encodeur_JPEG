#include <math.h>
#include <stdint.h>

#define PI 3.14159265358979323846

double tab_cos_a[8];
double tab_cos_b[8];

double C(int n)
{
    if (n == 0)
    {
        return 1.0 / sqrt(2.0);
    }
    return 1.0;
}

void dct_naive(int16_t *block)
{
    double output[64];

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            double somme = 0.0;

            for (int z = 0; z < 8; z++)
            {
                tab_cos_a[z] = cos((2 * z + 1) * i * PI / 16.0);
                tab_cos_b[z] = cos((2 * z + 1) * j * PI / 16.0);
            }

            for (int x = 0; x < 8; x++)
            {
                for (int y = 0; y < 8; y++)
                {
                    somme += ((double)block[x * 8 + y] - 128.0)
                           * tab_cos_a[x]
                           * tab_cos_b[y];
                }
            }

            output[i * 8 + j] = C(i) * C(j) * somme / 4.0;
        }
    }

    for (int k = 0; k < 64; k++)
    {
        block[k] = (int16_t)round(output[k]);
    }
}