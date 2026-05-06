#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"
#include "decoupage.h"

#define PI 3.14159265358979323846

static double COS_TABLE[8][8];
static bool initialized = false;

void init_dct_tables()
{
    for (int i = 0; i < 8; i++)
    {
        for (int x = 0; x < 8; x++)
        {
            COS_TABLE[i][x] = cos((2 * x + 1) * i * PI / 16.0);
        }
    }
    initialized = true;
}

double C(int n)
{
    return (n == 0) ? (1.0 / sqrt(2.0)) : 1.0;
}

void dct_1d(double *in, double *out)
{
    for (int i = 0; i < 8; i++)
    {
        double s = 0;
        for (int x = 0; x < 8; x++)
        {
            s += in[x] * COS_TABLE[i][x];
        }
        out[i] = s * (C(i) / 2.0);
    }
}

void appliquer_dct_2d(double bloc[8][8])
{
    double temp[8][8];
    double vecteur_in[8], vecteur_out[8];

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
            vecteur_in[j] = bloc[i][j];
        dct_1d(vecteur_in, vecteur_out);
        for (int j = 0; j < 8; j++)
            temp[i][j] = vecteur_out[j];
    }

    for (int j = 0; j < 8; j++)
    {
        for (int i = 0; i < 8; i++)
            vecteur_in[i] = temp[i][j];
        dct_1d(vecteur_in, vecteur_out);
        for (int i = 0; i < 8; i++)
            bloc[i][j] = vecteur_out[i];
    }
}

MCU *DCT_generale(MCU *mcu, echantillonage mode)
{
    if (!initialized)
        init_dct_tables();

    MCU *res = calloc(1, sizeof(MCU));
    if (res == NULL)
    {
        fprintf(stderr, "Erreur de calloc\n");
        exit(EXIT_FAILURE);
    }

    double bloc_temp[8][8];

    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                bloc_temp[x][y] = (double)mcu->Y[b][x][y] - 128.0;
        }
        appliquer_dct_2d(bloc_temp);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                res->Y[b][x][y] = (int16_t)round(bloc_temp[x][y]);
        }
    }

    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                bloc_temp[x][y] = (double)mcu->Cb[b][x][y] - 128.0;
        }
        appliquer_dct_2d(bloc_temp);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                res->Cb[b][x][y] = (int16_t)round(bloc_temp[x][y]);
        }
    }

    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                bloc_temp[x][y] = (double)mcu->Cr[b][x][y] - 128.0;
        }
        appliquer_dct_2d(bloc_temp);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
                res->Cr[b][x][y] = (int16_t)round(bloc_temp[x][y]);
        }
    }

    return res;
}