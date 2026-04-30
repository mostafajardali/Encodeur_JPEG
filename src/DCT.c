#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"
#include "ppm.h"

#define PI 3.14159265358979323846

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

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            r.Y = r.Y + (mcu->Y[x][y] - 128) * cos((2 * x + 1) * i * PI / 16) * cos((2 * y + 1) * j * PI / 16);
            r.Cb = r.Cb + (mcu->Cb[x][y] - 128) * cos((2 * x + 1) * i * PI / 16) * cos((2 * y + 1) * j * PI / 16);
            r.Cr = r.Cr + (mcu->Cr[x][y] - 128) * cos((2 * x + 1) * i * PI / 16) * cos((2 * y + 1) * j * PI / 16);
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