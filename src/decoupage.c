#include "decoupage.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"

int mode_y(Mode mode)
{
    if (mode == echant_444) return 1;
    if (mode == echant_422) return 2;
    if (mode == echant_420) return 4;
    return 1;
}

MCU decoupe(ImageYCbCr *image, int bloc_x, int bloc_y, Mode mode)
{
    MCU res;
    int nb_blocs_Y_x;
    int nb_blocs_Y_y;

    if (mode == echant_444)
    {
        nb_blocs_Y_x = 1;
        nb_blocs_Y_y = 1;
    }
    else if (mode == echant_422)
    {
        nb_blocs_Y_x = 2;
        nb_blocs_Y_y = 1;
    }
    else
    {
        nb_blocs_Y_x = 2;
        nb_blocs_Y_y = 2;
    }


    for (int by = 0; by < nb_blocs_Y_y; by++)
    {
        for (int bx = 0; bx < nb_blocs_Y_x; bx++)
        {
            int b = by * nb_blocs_Y_x + bx;

            for (int i = 0; i < 8; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    int x = (bloc_x + bx) * 8 + j;
                    int y = (bloc_y + by) * 8 + i;

                    if (x >= image->width)
                        x = image->width - 1;

                    if (y >= image->height)
                        y = image->height - 1;

                    res.Y[b][i][j] = image->pixels[y * image->width + x].Y;
                }
            }
        }
    }

  

    int base_x = bloc_x * 8;
    int base_y = bloc_y * 8;

    if (mode == echant_444)
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                int x = base_x + j;
                int y = base_y + i;

                if (x >= image->width) x = image->width - 1;

                if (y >= image->height) y = image->height - 1;

                res.Cb[i][j] = image->pixels[y * image->width + x].Cb;

                res.Cr[i][j] = image->pixels[y * image->width + x].Cr;
            }
        }
    }

    else if (mode == echant_422)
    {

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                int x0 = base_x + 2 * j;
                int y0 = base_y + i;

                int x1 = x0 + 1;

                if (x0 >= image->width) x0 = image->width - 1;

                if (x1 >= image->width) x1 = image->width - 1;

                if (y0 >= image->height) y0 = image->height - 1;

                double cb0 = image->pixels[y0 * image->width + x0].Cb;
                double cb1 = image->pixels[y0 * image->width + x1].Cb;

                double cr0 = image->pixels[y0 * image->width + x0].Cr;
                double cr1 = image->pixels[y0 * image->width + x1].Cr;

                res.Cb[i][j] = (cb0 + cb1) / 2.0;
                res.Cr[i][j] = (cr0 + cr1) / 2.0;
            }
        }
    }

    else if (mode == echant_420)
    {

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                int x0 = base_x + 2 * j;
                int y0 = base_y + 2 * i;

                int x1 = x0 + 1;
                int y1 = y0 + 1;

                if (x0 >= image->width) x0 = image->width - 1;

                if (x1 >= image->width) x1 = image->width - 1;

                if (y0 >= image->height) y0 = image->height - 1;

                if (y1 >= image->height) y1 = image->height - 1;

                double cb00 = image->pixels[y0 * image->width + x0].Cb;
                double cb01 = image->pixels[y0 * image->width + x1].Cb;
                double cb10 = image->pixels[y1 * image->width + x0].Cb;
                double cb11 = image->pixels[y1 * image->width + x1].Cb;

                double cr00 = image->pixels[y0 * image->width + x0].Cr;
                double cr01 = image->pixels[y0 * image->width + x1].Cr;
                double cr10 = image->pixels[y1 * image->width + x0].Cr;
                double cr11 = image->pixels[y1 * image->width + x1].Cr;

                res.Cb[i][j] = (cb00 + cb01 + cb10 + cb11) / 4.0;
                res.Cr[i][j] = (cr00 + cr01 + cr10 + cr11) / 4.0;
            }
        }
    }

    return res;
}