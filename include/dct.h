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

void dct_1d(double *input, double *output)
{
    for (int k = 0; k < 8; k++)
    {
        double somme = 0.0;
        for (int n = 0; n < 8; n++)
        {
            somme += input[n] * COS_TABLE[k][n];
        }
        output[k] = 0.5 * alpha(k) * somme;
    }
}

void dct_naive(int16_t *block)
{
    if (!table_initialisee)
        init_cos_table();

    double temp[64];
    double final[64];

    for (int i = 0; i < 8; i++)
    {
        double ligne_in[8];
        double ligne_out[8];

        for (int j = 0; j < 8; j++)
        {
            ligne_in[j] = (double)block[i * 8 + j] - 128.0;
        }

        dct_1d(ligne_in, ligne_out);

        for (int j = 0; j < 8; j++)
        {
            temp[i * 8 + j] = ligne_out[j];
        }
    }

    for (int j = 0; j < 8; j++)
    {
        double col_in[8];
        double col_out[8];

        for (int i = 0; i < 8; i++)
        {
            col_in[i] = temp[i * 8 + j];
        }

        dct_1d(col_in, col_out);

        for (int i = 0; i < 8; i++)
        {
            final[i * 8 + j] = col_out[i];
        }
    }

    for (int k = 0; k < 64; k++)
    {
        block[k] = (int16_t)round(final[k]);
    }
}