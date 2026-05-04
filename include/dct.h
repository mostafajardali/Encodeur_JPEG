#ifndef _DCT_H_
#define _DCT_H_

#include <stdint.h>
#include <math.h>

#define DCT_PI 3.14159265358979323846

static inline double alpha_dct(int u)
{
    if (u == 0) {
        return 1.0 / sqrt(2.0);
    }
    return 1.0;
}

static inline void dct_naive(int16_t *block)
{
    double tmp[64];

    for (int u = 0; u < 8; u++) {
        for (int v = 0; v < 8; v++) {
            double somme = 0.0;

            for (int x = 0; x < 8; x++) {
                for (int y = 0; y < 8; y++) {
                    double pixel = (double)block[x * 8 + y] - 128.0;

                    somme += pixel
                           * cos((2 * x + 1) * u * DCT_PI / 16.0)
                           * cos((2 * y + 1) * v * DCT_PI / 16.0);
                }
            }

            tmp[u * 8 + v] = 0.25 * alpha_dct(u) * alpha_dct(v) * somme;
        }
    }

    for (int i = 0; i < 64; i++) {
        block[i] = (int16_t)round(tmp[i]);
    }
}

#endif