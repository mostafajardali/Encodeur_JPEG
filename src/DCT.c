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

CoeffDCT DCT(MCU *mcu, int i, int j,echantillonage mode)
{

    CoeffDCT r = {{0,0,0,0,0,0,0,0},{0,0,0,0}, {0,0,0,0}};

    for (int z = 0; z < 8; z++)
    {
        tab_cos_a[z]=cos((2 * z + 1) * i * PI / 16.0); 
        tab_cos_b[z]=cos((2 * z + 1) * j * PI / 16.0);
    }
    

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            for (int  b = 0; b < mode.h1*mode.v1 ; b++)
            {
                r.Y[b] += (mcu->Y[b][x][y] - 128.0) * tab_cos_a[x] * tab_cos_b[y];
            }
        
            for (int  b = 0; b < mode.h2*mode.v2 ; b++)
            {
                 r.Cb[b] += (mcu->Cb[b][x][y] - 128.0) * tab_cos_a[x]  * tab_cos_b[y];
            }

            for (int  b = 0; b < mode.h3*mode.v3 ; b++)
            {
                 r.Cr[b] +=  (mcu->Cr[b][x][y] - 128.0) *  tab_cos_a[x]  * tab_cos_b[y];
            }
           
           
        }
    }

    for (int b = 0; b < mode.h1*mode.v1; b++)
    {
        r.Y[b] = C(i) * C(j) * r.Y[b] / 4.0;
    }
    

    for (int b = 0; b < mode.h2*mode.v2; b++)
    {
        r.Cb[b] = C(i) * C(j) * r.Cb[b] / 4.0;
    }
    for (int b = 0; b < mode.h3*mode.v3; b++)
    {
        r.Cr[b] = C(i) * C(j) * r.Cr[b] / 4.0;
    }
   
   

    return r;
}

MCU *DCT_generale(MCU *mcu,echantillonage mode)
{
    MCU *res = calloc(1, sizeof(MCU));

    if (res == NULL)
    {
    fprintf(stderr, "Erreur de calloc\n");
    exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            CoeffDCT f = DCT(mcu, i, j,mode);
            for (int b = 0; b < mode.h1*mode.v1; b++)
            {
                 res->Y[b][i][j] = f.Y[b];
            }
            for (int b = 0; b <mode.h2*mode.v2; b++)
            {
                 res->Cb[b][i][j] = f.Cb[b];
            }
            for (int b = 0; b < mode.h3*mode.v3; b++)
            {
                 res->Cr[b][i][j] = f.Cr[b];
            }
            
        }
    }

    return res;
}