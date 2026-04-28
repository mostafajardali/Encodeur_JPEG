#include "decoupage.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"
#include <math.h>
#define PI 3.14159265358979323846
MCU decoupe(ImageYCbCr image,int bloc_x,int bloc_y){
    MCU res;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int x = bloc_x * 8 +j ;
            int y = bloc_y * 8 +i ;

            if (x >= image.width )
            {
                x= image.width - 1;
            }

            if (y >= image.height)
            {
                y = image.height-1;
            }
            
        
            
                res.bloc[i][j].Y=image.pixels[y*image.width+x].Y;
                res.bloc[i][j].Cb=image.pixels[y*image.width+x].Cb;
                res.bloc[i][j].Cr=image.pixels[y*image.width+x].Cr;
        }
        
    }
    

    return res;
}
double C(int i){
    if (i==0) return 1.0 / sqrt(2.0);
    return 1.0;
}
double* sum(int x, MCU res, int i, int j)
{
    double *s = malloc(3 * sizeof(double));

    s[0] = 0;
    s[1] = 0;
    s[2] = 0;

    for (int y = 0; y < 8; y++) {
        double cos1 = cos(((2 * x + 1) * i * PI) / 16.0);
        double cos2 = cos(((2 * y + 1) * j * PI) / 16.0);

        s[0] += res.bloc[x][y].Y  * cos1 * cos2;
        s[1] += res.bloc[x][y].Cb * cos1 * cos2;
        s[2] += res.bloc[x][y].Cr * cos1 * cos2;
    }

    return s;
}
MCU DCT(MCU res)
{
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            res.bloc[i][j].Y  -= 128;
            res.bloc[i][j].Cb -= 128;
            res.bloc[i][j].Cr -= 128;
        }
    }

    MCU ret;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            double c_i = C(i);
            double c_j = C(j);

            double Y = 0;
            double cb = 0;
            double cr = 0;

            for (int x = 0; x < 8; x++) {
                double *s = sum(x, res, i, j);

                Y  += s[0];
                cb += s[1];
                cr += s[2];

                free(s);
            }

            ret.bloc[i][j].Y  = 0.25 * c_i * c_j * Y;
            ret.bloc[i][j].Cb = 0.25 * c_i * c_j * cb;
            ret.bloc[i][j].Cr = 0.25 * c_i * c_j * cr;
        }
    }

    return ret;
}

