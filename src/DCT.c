#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"
#include "ppm.h"

#define PI 3.14159265358979323846

double tab_cos_a[8];
double tab_cos_b[8];

double C(int n)
{
    if (n == 0)
    {
        return 1 / sqrt(2);
    }
    return 1;
}

YCbCr DCT(MCU *mcu, int i, int j)
{

    YCbCr r = {0, 0, 0};

    for (int z = 0; z < 8; z++)
    {
        tab_cos_a[z]=cos((2 * z + 1) * i * PI / 16); 
        tab_cos_b[z]=cos((2 * z + 1) * j * PI / 16);
    }
    

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            r.Y = r.Y + (mcu->Y[x][y] - 128) * tab_cos_a[x] * tab_cos_b[y];
            r.Cb = r.Cb + (mcu->Cb[x][y] - 128) * tab_cos_a[x]  * tab_cos_b[y];
            r.Cr = r.Cr + (mcu->Cr[x][y] - 128) *  tab_cos_a[x]  * tab_cos_b[y];
        }
    }

    r.Y = C(i) * C(j) * r.Y / 4;
    r.Cb = C(i) * C(j) * r.Cb / 4;
    r.Cr = C(i) * C(j) * r.Cr / 4;

    return r;
}

MCU *DCT_generale(MCU *mcu)
{

    MCU *res = malloc(sizeof(MCU));

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            YCbCr f = DCT(mcu, i, j);
            res->Y[i][j] = f.Y;
            res->Cb[i][j] = f.Cb;
            res->Cr[i][j] = f.Cr;
        }
    }

    return res;
}