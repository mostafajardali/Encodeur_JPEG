#include <stdlib.h>
#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "../include/qtables.h"
#include "math.h"

/*Ce module applique l'étape de quantification. Il divise chaque coefficient fréquentiel des blocs Y, Cb et Cr par sa valeur correspondante
dans les tables de quantification, puis arrondit le résultat à l'entier le plus proche pour éliminer les hautes fréquences superflues.
 */

format_zigzag quantification(format_zigzag zigzag, echantillonage mode)
{
    format_zigzag res = {0};

    for (int b = 0; b < mode.h1 * mode.v1; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Y[b][i] = round(zigzag.Y[b][i] / quantification_table_Y[i]);
        }
    }

    for (int b = 0; b < mode.h2 * mode.v2; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Cb[b][i] = round(zigzag.Cb[b][i] / quantification_table_CbCr[i]);
        }
    }

    for (int b = 0; b < mode.h3 * mode.v3; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Cr[b][i] = round(zigzag.Cr[b][i] / quantification_table_CbCr[i]);
        }
    }

    return res;
}
