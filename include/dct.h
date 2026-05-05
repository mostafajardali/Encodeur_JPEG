#include <math.h>
#include <stdint.h>
#include <stdbool.h>

#define PI 3.14159265358979323846

static double COS_TABLE[8][8];
static bool table_initialisee = false;

void init_cos_table()
{
    for (int k = 0; k < 8; k++)
    {
        for (int n = 0; n < 8; n++)
        {
            COS_TABLE[k][n] = cos((2 * n + 1) * k * PI / 16.0);
        }
    }

    table_initialisee = true;
}

static double alpha(int n)
{
    return (n == 0) ? (1.0 / sqrt(2.0)) : 1.0;
}

void dct_naive(int16_t *block)
{
    if (!table_initialisee)
    {
        init_cos_table();
    }

    double output[64];

    for (int i = 0; i < 8; i++)
    {
        double ci = alpha(i);

        for (int j = 0; j < 8; j++)
        {
            double cj = alpha(j);
            double somme = 0.0;

            for (int x = 0; x < 8; x++)
            {
                double cos_x = COS_TABLE[i][x];

                for (int y = 0; y < 8; y++)
                {
                    double cos_y = COS_TABLE[j][y];

                    somme += ((double)block[x * 8 + y] - 128.0) * cos_x * cos_y;
                }
            }

            output[i * 8 + j] = 0.25 * ci * cj * somme;
        }
    }

    for (int k = 0; k < 64; k++)
    {
        block[k] = (int16_t)output[k];
    }
}
