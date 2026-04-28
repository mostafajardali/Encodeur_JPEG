#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"


format_zigzag zig_zag(MCU *mcu)
{
    format_zigzag ret;

    for (int k = 0; k < 64; k++) {
        int i = zigzag[k][0];
        int j = zigzag[k][1];

        ret.Y[k]  = mcu->Y[i][j];
        ret.cB[k] = mcu->Cb[i][j];
        ret.cR[k] = mcu->Cr[i][j];
    }

    return ret;
}