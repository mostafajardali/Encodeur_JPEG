#include "decoupage.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"


static void transformation(Lecture *lecture,
                           int bloc_x,
                           int bloc_y,
                           echantillonage mode,
                           YCbCr *zone)
{
    int largeur_mcu = 8 * mode.h1;
    int hauteur_mcu = 8 * mode.v1;

    int base_x = bloc_x * largeur_mcu;
    int base_y = bloc_y * hauteur_mcu;

    int nbr_bytes;

    if (lecture->p6)
        nbr_bytes = 3;
    else
        nbr_bytes = 1;

    for (int i = 0; i < hauteur_mcu; i++)
    {
        int y = base_y + i;

        if (y >= lecture->height)
            y = lecture->height - 1;

        int x_debut = base_x;

        if (x_debut >= lecture->width)
            x_debut = lecture->width - 1;

        long offset = lecture->indice_debut
                    + ((long)y * lecture->width + x_debut) * nbr_bytes;

        if (fseek(lecture->file, offset, SEEK_SET) != 0)
        {
            fprintf(stderr, "Erreur fseek\n");
            exit(EXIT_FAILURE);
        }

        for (int j = 0; j < largeur_mcu; j++)
        {
            int x = base_x + j;
            int index = i * largeur_mcu + j;

            if (x >= lecture->width)
            {
                int x_last = lecture->width - 1;

                long offset_last = lecture->indice_debut
                                 + ((long)y * lecture->width + x_last) * nbr_bytes;

                if (fseek(lecture->file, offset_last, SEEK_SET) != 0)
                {
                    fprintf(stderr, "Erreur fseek bord droit\n");
                    exit(EXIT_FAILURE);
                }
            }

            if (lecture->p6)
            {
                uint8_t rgb[3];

                if (fread(rgb, 1, 3, lecture->file) != 3)
                {
                    fprintf(stderr, "Erreur lecture pixel P6\n");
                    exit(EXIT_FAILURE);
                }

                uint8_t R = rgb[0];
                uint8_t G = rgb[1];
                uint8_t B = rgb[2];

                zone[index].Y  = 0.299  * R + 0.587  * G + 0.114  * B;
                zone[index].Cb = -0.1687 * R - 0.3313 * G + 0.5    * B + 128;
                zone[index].Cr = 0.5    * R - 0.4187 * G - 0.0813 * B + 128;
            }
            else
            {
                uint8_t pixel;

                if (fread(&pixel, 1, 1, lecture->file) != 1)
                {
                    fprintf(stderr, "Erreur lecture pixel P5\n");
                    exit(EXIT_FAILURE);
                }

                zone[index].Y = pixel;
                zone[index].Cb = 128;
                zone[index].Cr = 128;
            }
        }
    }
}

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

    YCbCr *zone = malloc(sizeof(YCbCr) * largeur_mcu * hauteur_mcu);

    if (zone == NULL)
    {
        fprintf(stderr, "Erreur malloc zone MCU\n");
        exit(EXIT_FAILURE);
    }

    /*
        Ici on lit la MCU complète UNE SEULE FOIS.
    */
    transformation(lecture, bloc_x, bloc_y, mode, zone);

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