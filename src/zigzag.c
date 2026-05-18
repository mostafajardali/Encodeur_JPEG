#include <stdlib.h>
#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"

/*Ce module réalise le parcours en zigzag des coefficients fréquentiels des blocs de la MCU.
À l'aide d'une table de correspondances pré-calculée, il réorganise la matrice bidimensionnelle 8×8 en un vecteur unidimensionnel de 64 éléments.
Cette opération ordonne les coefficients du bloc de la plus basse à la plus haute fréquence spatiale.
*/

const int position[64] = {
    0, 1, 8, 16, 9, 2, 3, 10,
    17, 24, 32, 25, 18, 11, 4, 5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63};

format_zigzag zig_zag(MCU *mcu, echantillonage mode)
{

    format_zigzag ret = {0};
    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        for (int k = 0; k < 64; k++)
        {
            int pos = position[k];
            int i = pos / 8;
            int j = pos % 8;

            ret.Y[b][k] = mcu->Y[b][i][j];
        }
    }

    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        for (int k = 0; k < 64; k++)
        {
            int pos = position[k];
            int i = pos / 8;
            int j = pos % 8;

            ret.Cb[b][k] = mcu->Cb[b][i][j];
        }
    }

    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        for (int k = 0; k < 64; k++)
        {
            int pos = position[k];
            int i = pos / 8;
            int j = pos % 8;

            ret.Cr[b][k] = mcu->Cr[b][i][j];
        }
    }

    return ret;
}