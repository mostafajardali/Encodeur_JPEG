#ifndef DCT_H
#define DCT_H

#include <stdint.h>
#include "decoupage.h"

typedef struct 
{
    double Y[8];
    double Cb[4];
    double Cr[4];
}CoeffDCT;

double C(int n);

CoeffDCT DCT(MCU *mcu, int i, int j,echantillonage mode);

MCU *DCT_generale(MCU *mcu,echantillonage mode);

#endif