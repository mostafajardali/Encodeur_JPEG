#include "decoupage.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"
#include <math.h>
#include "DCT.h"

#define PI 3.14159265358979323846

MCU decoupe(ImageYCbCr *image, int bloc_x, int bloc_y)
{
    MCU res;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {

            int x = bloc_x * 8 + j;
            int y = bloc_y * 8 + i;

            if (x >= image->width)
            {
                x = image->width - 1;
            }

            if (y >= image->height)
            {
                y = image->height - 1;
            }

            res.Y[i][j] = image->pixels[y * image->width + x].Y;
            res.Cb[i][j] = image->pixels[y * image->width + x].Cb;
            res.Cr[i][j] = image->pixels[y * image->width + x].Cr;
        }
    }

    return res;
}
