#include "decoupage.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"




MCU decoupe(Lecture *lecture, int bloc_x, int bloc_y, echantillonage mode)
{
    MCU res = {0};

    int nb_blocs_Y_x = mode.h1;
    int nb_blocs_Y_y = mode.v1;

    int nb_blocs_Cb_x = mode.h2;
    int nb_blocs_Cb_y = mode.v2;

    int nb_blocs_Cr_x = mode.h3;
    int nb_blocs_Cr_y = mode.v3;

    int largeur_mcu = 8 * mode.h1;
    int hauteur_mcu = 8 * mode.v1;

    int base_x = bloc_x * largeur_mcu;
    int base_y = bloc_y * hauteur_mcu;

    YCbCr *zone = malloc(sizeof(YCbCr) * largeur_mcu * hauteur_mcu);

    if (zone == NULL)
    {
        fprintf(stderr, "Erreur malloc zone MCU\n");
        exit(EXIT_FAILURE);
    }

    /*
        On charge la MCU une seule fois.
        Pour 4:4:4 -> 8x8
        Pour 4:2:2 -> 16x8
        Pour 4:2:0 -> 16x16
    */
    for (int i = 0; i < hauteur_mcu; i++)
    {
        for (int j = 0; j < largeur_mcu; j++)
        {
            int x = base_x + j;
            int y = base_y + i;

            zone[i * largeur_mcu + j] = transformation(lecture, x, y);
        }
    }

    /*
        Découpage de Y
    */
    for (int by = 0; by < nb_blocs_Y_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Y_x; bx++)
        {
            int b = by * nb_blocs_Y_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x_local = bx * 8 + j;
                    int y_local = by * 8 + i;

                    YCbCr p = zone[y_local * largeur_mcu + x_local];

                    res.Y[b][i][j] = p.Y;
                }
            }
        }
    }

    int rapport_Cb_x = mode.h1 / mode.h2;
    int rapport_Cb_y = mode.v1 / mode.v2;

    int rapport_Cr_x = mode.h1 / mode.h3;
    int rapport_Cr_y = mode.v1 / mode.v3;

    /*
        Découpage de Cb
    */
    for (int by = 0; by < nb_blocs_Cb_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Cb_x; bx++)
        {
            int b = by * nb_blocs_Cb_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x_local = (bx * 8 + j) * rapport_Cb_x;
                    int y_local = (by * 8 + i) * rapport_Cb_y;

                    double somme = 0.0;
                    int compteur = 0;

                    for (int pas_y = 0; pas_y < rapport_Cb_y; pas_y++)
                    {
                        for (int pas_x = 0; pas_x < rapport_Cb_x; pas_x++)
                        {
                            int xx = x_local + pas_x;
                            int yy = y_local + pas_y;

                            YCbCr p = zone[yy * largeur_mcu + xx];

                            somme += p.Cb;
                            compteur++;
                        }
                    }

                    res.Cb[b][i][j] = somme / compteur;
                }
            }
        }
    }

    /*
        Découpage de Cr
    */
    for (int by = 0; by < nb_blocs_Cr_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Cr_x; bx++)
        {
            int b = by * nb_blocs_Cr_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x_local = (bx * 8 + j) * rapport_Cr_x;
                    int y_local = (by * 8 + i) * rapport_Cr_y;

                    double somme = 0.0;
                    int compteur = 0;

                    for (int pas_y = 0; pas_y < rapport_Cr_y; pas_y++)
                    {
                        for (int pas_x = 0; pas_x < rapport_Cr_x; pas_x++)
                        {
                            int xx = x_local + pas_x;
                            int yy = y_local + pas_y;

                            YCbCr p = zone[yy * largeur_mcu + xx];

                            somme += p.Cr;
                            compteur++;
                        }
                    }

                    res.Cr[b][i][j] = somme / compteur;
                }
            }
        }
    }

    free(zone);

    return res;
}