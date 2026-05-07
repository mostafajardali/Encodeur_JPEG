#include "decoupage.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"




MCU decoupe(Lecture *lecture,int bloc_x, int bloc_y,echantillonage mode)
{
    MCU res={0};
    int nb_blocs_Y_x=mode.h1;
    int nb_blocs_Y_y=mode.v1;
    int nb_blocs_Cb_x=mode.h2;
    int nb_blocs_Cb_y=mode.v2;
    int nb_blocs_Cr_x=mode.h3;
    int nb_blocs_Cr_y=mode.v3;

    int base_x = bloc_x * 8 * mode.h1;
    int base_y = bloc_y * 8 * mode.v1;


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
                    int y = base_y + by * 8 + i;

                    if (x >= lecture->width)
                        x = lecture->width - 1;

                    if (y >= lecture->height)
                        y = lecture->height - 1;

                    YCbCr p=transformation(lecture,x,y);
                   
                    res.Y[b][i][j] = p.Y;
                }
            }
        }
    }


  
    int rapport_Cb_x=mode.h1/mode.h2;
    int rapport_Cb_y=mode.v1/mode.v2;

    int rapport_Cr_x=mode.h1/mode.h3;
    int rapport_Cr_y=mode.v1/mode.v3;
    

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
                    int y = base_y + (by * 8 + i) * rapport_Cb_y;

                double somme = 0.0;
                int compteur = 0;

                for (int pas_y = 0; pas_y < rapport_Cb_y; pas_y++)
                {
                    for (int pas_x = 0; pas_x < rapport_Cb_x; pas_x++)
                    {
                        int cpt_x = x + pas_x;
                        int cpt_y = y + pas_y;

                        if (cpt_x >= lecture->width)
                            cpt_x = lecture->width - 1;

                        if (cpt_y >= lecture->height)
                            cpt_y = lecture->height - 1;

                        YCbCr p = transformation(lecture, cpt_x, cpt_y);
                        somme +=p.Cb;
                        compteur++;
                    }
                }

                res.Cb[b][i][j] = somme / compteur;

                    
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
                    int y = base_y + (by * 8 + i) * rapport_Cr_y;

                    double somme = 0.0;
                    int compteur = 0;

                    for (int pas_y = 0; pas_y < rapport_Cr_y; pas_y++)
                {
                    for (int pas_x = 0; pas_x < rapport_Cr_x; pas_x++)
                    {
                        int cpt_x = x + pas_x;
                        int cpt_y = y + pas_y;

                        if (cpt_x >= lecture->width)
                            cpt_x = lecture->width - 1;

                        if (cpt_y >= lecture->height)
                            cpt_y = lecture->height - 1;
                            
                        YCbCr p = transformation(lecture, cpt_x, cpt_y);
                        somme += p.Cr;
                        compteur++;
                    }
                }

                res.Cr[b][i][j] = somme / compteur;

                    
                }
            }
        }
    }

    

    return res;
}