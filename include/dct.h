#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#include "DCT.h"
#include "decoupage.h"

#define PI 3.14159265358979323846

static double cos_table[8][8];
static int cos_table_ready = 0;

static void init_cos_table(void)
{
    if (cos_table_ready) {
        return;
    }

    for (int u = 0; u < 8; u++) {
        for (int x = 0; x < 8; x++) {
            cos_table[u][x] = cos((2 * x + 1) * u * PI / 16.0);
        }
    }

    cos_table_ready = 1;
}

double C(int n)
{
    if (n == 0) {
        return 1.0 / sqrt(2.0);
    }
    return 1.0;
}

/*
    Fonction demandée par les tests Unity.
    Elle travaille sur un seul bloc 8x8 sous forme block[64].
*/
void dct_naive(int16_t *block)
{
    init_cos_table();

    double output[64];

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            double somme = 0.0;

            for (int x = 0; x < 8; x++) {
                for (int y = 0; y < 8; y++) {

                    somme += ((double)block[x * 8 + y] - 128.0)
                           * cos_table[i][x]
                           * cos_table[j][y];
                }
            }

            output[i * 8 + j] = C(i) * C(j) * somme / 4.0;
        }
    }

    for (int k = 0; k < 64; k++) {
        block[k] = (int16_t)round(output[k]);
    }
}