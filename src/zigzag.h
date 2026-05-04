#ifndef ZIGZAG_H
#define ZIGZAG_H
#include "decoupage.h"

typedef struct 
{
    double Y[4][64];
    double Cb[64];
    double Cr[64];
}format_zigzag;
format_zigzag zig_zag(MCU *mcu,Mode mode);


#endif