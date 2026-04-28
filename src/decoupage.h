#ifndef _DECOUPAGE_H_
#define _DECOUPAGE_H_

#include <stdint.h>
#include "ppm.h"

typedef struct
{
    double Y[8][8];
    double Cb[8][8];
    double Cr[8][8];
} MCU;

MCU decoupe(ImageYCbCr *image, int bloc_x, int bloc_y);

#endif