#ifndef DCT_H
#define DCT_H

#include <stdint.h>
#include "decoupage.h"

double C(int n);

YCbCr DCT(MCU *mcu, int i, int j);

MCU *DCT_generale(MCU *mcu);

#endif