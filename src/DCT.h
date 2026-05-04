#ifndef DCT_H
#define DCT_H

#include <stdint.h>
#include "decoupage.h"

typedef struct 
{
    double Y[4];
    double Cb;
    double Cr;
}CoeffDCT;

double C(int n);

CoeffDCT DCT(MCU *mcu, int i, int j,Mode mode);

MCU *DCT_generale(MCU *mcu,Mode mode);

#endif