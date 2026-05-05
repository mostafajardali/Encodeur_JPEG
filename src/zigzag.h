#ifndef ZIGZAG_H
#define ZIGZAG_H
#include "decoupage.h"

typedef struct 
{
    double Y[8][64];
    double Cb[4][64];
    double Cr[4][64];
}format_zigzag;
extern const int position[64];
format_zigzag zig_zag(MCU *mcu,echantillonage mode);

#endif