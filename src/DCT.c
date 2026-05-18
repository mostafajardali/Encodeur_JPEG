#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "DCT.h"
#include "decoupage.h"

#define PI 3.14159265358979323846

/*Ce fichier regroupe les fonctions de calcul de la DCT (naïve, intermédiaire et optimisée) appliquées aux blocs d'une MCU.
Il effectue le décalage initial de niveau (-128) et traite les composantes de luminance et de chrominance selon le facteur d'échantillonnage choisi.
*/

double tab_cos_a[8];
double tab_cos_b[8];

double table_cos[8][8];
bool debut = false;

// Stockage des valeurs apparaissant dans les formules afin d'éviter les calculs redondants
void remplir_table_cos()
{
    for (int i = 0; i < 8; i++)
    {
        for (int x = 0; x < 8; x++)
        {
            table_cos[i][x] = cos((2 * x + 1) * i * PI / 16.0);
        }
    }
    debut = true;
}

// Le coefficient C
double C(int n)
{
    if (n == 0)
    {
        return 1.0 / sqrt(2.0);
    }
    return 1.0;
}

// La fonction DCT unidimensionnelle appliquée sur une ligne
void dct_unidim(double *entree, double *sortie)
{
    for (int i = 0; i < 8; i++)
    {
        double s = 0;
        for (int x = 0; x < 8; x++)
        {
            s += entree[x] * table_cos[i][x];
        }
        sortie[i] = s * (C(i) / 2.0);
    }
}

// La fonction DCT bidimensionnelle
void dct_bidim(double bloc[8][8])
{
    double M[8][8]; // Matrice intermédiaire utilisée lors des calculs
    double entree[8];
    double sortie[8];

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            entree[j] = bloc[i][j];
        }
        dct_unidim(entree, sortie);
        for (int j = 0; j < 8; j++)
        {
            M[i][j] = sortie[j];
        }
    }

    for (int j = 0; j < 8; j++)
    {
        for (int i = 0; i < 8; i++)
        {
            entree[i] = M[i][j];
        }
        dct_unidim(entree, sortie);
        for (int i = 0; i < 8; i++)
        {
            bloc[i][j] = sortie[i];
        }
    }
}

// La fonction DCT finale
MCU *DCT_optimale(MCU *mcu, echantillonage mode)
{
    if (!debut)
        remplir_table_cos();

    MCU *res = calloc(1, sizeof(MCU));
    if (res == NULL)
    {
        fprintf(stderr, "Erreur!");
        exit(EXIT_FAILURE);
    }

    double M[8][8]; // Matrice intermédiaire utilisée lors des calculs

    // Remplissage de Y
    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                M[x][y] = (double)mcu->Y[b][x][y] - 128.0;
            }
        }
        dct_bidim(M);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                res->Y[b][x][y] = (int16_t)round(M[x][y]);
            }
        }
    }

    // Remplissage de Cb
    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                M[x][y] = (double)mcu->Cb[b][x][y] - 128.0;
            }
        }
        dct_bidim(M);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                res->Cb[b][x][y] = (int16_t)round(M[x][y]);
            }
        }
    }

    // Remplissage de Cr
    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                M[x][y] = (double)mcu->Cr[b][x][y] - 128.0;
            }
        }
        dct_bidim(M);
        for (int x = 0; x < 8; x++)
        {
            for (int y = 0; y < 8; y++)
            {
                res->Cr[b][x][y] = (int16_t)round(M[x][y]);
            }
        }
    }

    return res;
}

CoeffDCT DCT(MCU *mcu, int i, int j, echantillonage mode)
{

    CoeffDCT r = {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};

    for (int z = 0; z < 8; z++)
    {
        tab_cos_a[z] = cos((2 * z + 1) * i * PI / 16.0);
        tab_cos_b[z] = cos((2 * z + 1) * j * PI / 16.0);
    }

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            for (int b = 0; b < mode.h1 * mode.v1; b++)
            {
                r.Y[b] += (mcu->Y[b][x][y] - 128.0) * tab_cos_a[x] * tab_cos_b[y];
            }

            for (int b = 0; b < mode.h2 * mode.v2; b++)
            {
                r.Cb[b] += (mcu->Cb[b][x][y] - 128.0) * tab_cos_a[x] * tab_cos_b[y];
            }

            for (int b = 0; b < mode.h3 * mode.v3; b++)
            {
                r.Cr[b] += (mcu->Cr[b][x][y] - 128.0) * tab_cos_a[x] * tab_cos_b[y];
            }
        }
    }

    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        r.Y[b] = C(i) * C(j) * r.Y[b] / 4.0;
    }

    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        r.Cb[b] = C(i) * C(j) * r.Cb[b] / 4.0;
    }
    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        r.Cr[b] = C(i) * C(j) * r.Cr[b] / 4.0;
    }

    return r;
}

MCU *DCT_intermediare(MCU *mcu, echantillonage mode)
{
    MCU *res = calloc(1, sizeof(MCU));

    if (res == NULL)
    {
        fprintf(stderr, "Erreur!");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            CoeffDCT f = DCT(mcu, i, j, mode);
            for (int b = 0; b < mode.h1 * mode.v1; b++)
            {
                res->Y[b][i][j] = f.Y[b];
            }
            for (int b = 0; b < mode.h2 * mode.v2; b++)
            {
                res->Cb[b][i][j] = f.Cb[b];
            }
            for (int b = 0; b < mode.h3 * mode.v3; b++)
            {
                res->Cr[b][i][j] = f.Cr[b];
            }
        }
    }

    return res;
}

MCU *DCT_naive(MCU *mcu, echantillonage mode)
{
    MCU *res = calloc(1, sizeof(MCU));
    if (res == NULL)
    {
        fprintf(stderr, "Erreur!");
        exit(EXIT_FAILURE);
    }

    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                double s = 0.0;
                for (int x = 0; x < 8; x++)
                {
                    for (int y = 0; y < 8; y++)
                    {
                        s += ((double)mcu->Y[b][x][y] - 128.0) *
                             cos((2 * x + 1) * i * PI / 16.0) *
                             cos((2 * y + 1) * j * PI / 16.0);
                    }
                }
                res->Y[b][i][j] = (int16_t)round(0.25 * C(i) * C(j) * s);
            }
        }
    }

    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                double s = 0.0;
                for (int x = 0; x < 8; x++)
                {
                    for (int y = 0; y < 8; y++)
                    {
                        s += ((double)mcu->Cb[b][x][y] - 128.0) *
                             cos((2 * x + 1) * i * PI / 16.0) *
                             cos((2 * y + 1) * j * PI / 16.0);
                    }
                }
                res->Cb[b][i][j] = (int16_t)round(0.25 * C(i) * C(j) * s);
            }
        }
    }

    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                double s = 0.0;
                for (int x = 0; x < 8; x++)
                {
                    for (int y = 0; y < 8; y++)
                    {
                        s += ((double)mcu->Cr[b][x][y] - 128.0) *
                             cos((2 * x + 1) * i * PI / 16.0) *
                             cos((2 * y + 1) * j * PI / 16.0);
                    }
                }
                res->Cr[b][i][j] = (int16_t)round(0.25 * C(i) * C(j) * s);
            }
        }
    }

    return res;
}