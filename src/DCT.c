#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"
#include "decoupage.h"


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

CoeffDCT DCT(MCU *mcu, int i, int j,Mode mode)
{

    int mode_chosi=mode_y(mode);
    CoeffDCT r = {{0,0,0,0}, 0, 0};

    for (int z = 0; z < 8; z++)
    {
        tab_cos_a[z]=cos((2 * z + 1) * i * PI / 16.0); 
        tab_cos_b[z]=cos((2 * z + 1) * j * PI / 16.0);
    }
    

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            for (int  b = 0; b < mode_chosi; b++)
            {
                r.Y[b] += (mcu->Y[b][x][y] - 128.0) * tab_cos_a[x] * tab_cos_b[y];
            }
        
            r.Cb = r.Cb + (mcu->Cb[x][y] - 128.0) * tab_cos_a[x]  * tab_cos_b[y];
            r.Cr = r.Cr + (mcu->Cr[x][y] - 128.0) *  tab_cos_a[x]  * tab_cos_b[y];
        }
    }

    for (int b = 0; b < mode_chosi; b++)
    {
        r.Y[b] = C(i) * C(j) * r.Y[b] / 4.0;
    }
    
    r.Cb = C(i) * C(j) * r.Cb / 4.0;
    r.Cr = C(i) * C(j) * r.Cr / 4.0;

    return r;
}

MCU *DCT_generale(MCU *mcu,Mode mode)
{
    int mode_chosi=mode_y(mode);
    MCU *res = calloc(1, sizeof(MCU));

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            CoeffDCT f = DCT(mcu, i, j,mode);
            for (int b = 0; b < mode_chosi; b++)
            {
                 res->Y[b][i][j] = f.Y[b];
            }
            res->Cb[i][j] = f.Cb;
            res->Cr[i][j] = f.Cr;
        }
    }

    return res;
}