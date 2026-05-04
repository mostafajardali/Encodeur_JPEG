#ifndef _DECOUPAGE_H_
#define _DECOUPAGE_H_

#include <stdint.h>
#include "ppm.h"

typedef enum
{
    echant_444=1,
    echant_422=2,
    echant_420=4
} Mode;
int nb_blocs_Y(Mode mode);


typedef struct
{
    double Y[4][8][8];
    double Cb[8][8];
    double Cr[8][8];
} MCU;

MCU decoupe(ImageYCbCr *image, int bloc_x, int bloc_y, Mode mode);

#endif