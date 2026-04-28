#ifndef _DECOUPAGE_H_
#define _DECOUPAGE_H_

#include <stdint.h>
#include "ppm.h"

typedef struct 
{
    YCbCr bloc[8][8];
} MCU;

MCU decoupe(ImageYCbCr *image, int bloc_x, int bloc_y);
double C(int i);
double* sum(int x, MCU *res, int i, int j);
MCU DCT(MCU *res);

#endif