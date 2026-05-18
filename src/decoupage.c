#include "decoupage.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"
#include <string.h>

/*Ce module forme une unité de codage minimale (MCU) à partir d'une bande de l'image d'origine en découpant
les données en blocs de 8×8 pixels. Il extrait directement la composante de luminance Y et applique le sous-échantillonnage de
la chrominance (Cb et Cr) par calcul de moyenne locale selon les facteurs de forme choisis, tout en gérant le remplissage des bords de l'image.
*/

void decoupe(Bande *bande, int bloc_x, echantillonage mode, MCU *res)
{
    memset(res, 0, sizeof(MCU));
    int nb_blocs_Y_x = mode.h1;
    int nb_blocs_Y_y = mode.v1;
    int nb_blocs_Cb_x = mode.h2;
    int nb_blocs_Cb_y = mode.v2;
    int nb_blocs_Cr_x = mode.h3;
    int nb_blocs_Cr_y = mode.v3;

    int base_x = bloc_x * 8 * mode.h1;

    // decoupage de Y
    for (int by = 0; by < nb_blocs_Y_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Y_x; bx++)
        {
            int b = by * nb_blocs_Y_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x = base_x + bx * 8 + j;
                    int y = by * 8 + i;

                    if (x >= bande->width)
                        x = bande->width - 1;

                    if (y >= bande->height)
                        y = bande->height - 1;

                    YCbCr p = bande->pixels[y * bande->width + x];

                    res->Y[b][i][j] = p.Y;
                }
            }
        }
    }

    int rapport_Cb_x = mode.h1 / mode.h2;
    int rapport_Cb_y = mode.v1 / mode.v2;

    int rapport_Cr_x = mode.h1 / mode.h3;
    int rapport_Cr_y = mode.v1 / mode.v3;

    // decoupage de Cb
    for (int by = 0; by < nb_blocs_Cb_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Cb_x; bx++)
        {
            int b = by * nb_blocs_Cb_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x = base_x + (bx * 8 + j) * rapport_Cb_x;
                    int y = (by * 8 + i) * rapport_Cb_y;

                    double somme = 0.0;
                    int compteur = 0;

                    for (int pas_y = 0; pas_y < rapport_Cb_y; pas_y++)
                    {
                        for (int pas_x = 0; pas_x < rapport_Cb_x; pas_x++)
                        {
                            int cpt_x = x + pas_x;
                            int cpt_y = y + pas_y;

                            if (cpt_x >= bande->width)
                                cpt_x = bande->width - 1;

                            if (cpt_y >= bande->height)
                                cpt_y = bande->height - 1;

                            YCbCr p = bande->pixels[cpt_y * bande->width + cpt_x];
                            somme += p.Cb;
                            compteur++;
                        }
                    }

                    res->Cb[b][i][j] = somme / compteur;
                }
            }
        }
    }

    // decoupage de Cr
    for (int by = 0; by < nb_blocs_Cr_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Cr_x; bx++)
        {
            int b = by * nb_blocs_Cr_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x = base_x + (bx * 8 + j) * rapport_Cr_x;
                    int y = (by * 8 + i) * rapport_Cr_y;

                    double somme = 0.0;
                    int compteur = 0;

                    for (int pas_y = 0; pas_y < rapport_Cr_y; pas_y++)
                    {
                        for (int pas_x = 0; pas_x < rapport_Cr_x; pas_x++)
                        {
                            int cpt_x = x + pas_x;
                            int cpt_y = y + pas_y;

                            if (cpt_x >= bande->width)
                                cpt_x = bande->width - 1;

                            if (cpt_y >= bande->height)
                                cpt_y = bande->height - 1;

                            YCbCr p = bande->pixels[cpt_y * bande->width + cpt_x];
                            somme += p.Cr;
                            compteur++;
                        }
                    }

                    res->Cr[b][i][j] = somme / compteur;
                }
            }
        }
    }
}