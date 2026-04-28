#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"

float C(int n)
{
    if (n == 0)
    {
        return 1 / sqrt(2);
    }
    return 1;
}

freq DCT(MCU *mcu, int i, int j)
{

    freq r = {0, 0, 0};

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            r.y = r.y + (mcu->Y[x][y] - 128) * cos((2 * x + 1) * i * M_PI / 16) * cos((2 * y + 1) * j * M_PI / 16);
            r.cb = r.cb + (mcu->Cb[x][y] - 128) * cos((2 * x + 1) * i * M_PI / 16) * cos((2 * y + 1) * j * M_PI / 16);
            r.cr = r.cr + (mcu->Cr[x][y] - 128) * cos((2 * x + 1) * i * M_PI / 16) * cos((2 * y + 1) * j * M_PI / 16);
        }
    }

    r.y = C(i) * C(j) * r.y / 4;
    r.cb = C(i) * C(j) * r.cb / 4;
    r.cr = C(i) * C(j) * r.cr / 4;

    return r;
}

MCU_freq *DCT_generale(MCU *mcu)
{

    MCU_freq *res = malloc(sizeof(MCU_freq));

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            freq f = DCT(mcu, i, j);
            res->y[i][j] = f.y;
            res->cb[i][j] = f.cb;
            res->cr[i][j] = f.cr;
        }
    }

    return res;
}