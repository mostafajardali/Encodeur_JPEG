#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"


const int position[64] = {
    0,  1,  8, 16,  9,  2,  3, 10,
    17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63
};



format_zigzag zig_zag(MCU *mcu,Mode mode)
{
    int mode_choisi =mode_y(mode);
    format_zigzag ret = {0};
    for (int  b = 0; b < mode_choisi; b++)
    {
        for (int k = 0; k < 64; k++) {
            int pos = position[k];
            int i = pos / 8;
            int j = pos % 8;

            ret.Y[b][k]  = mcu->Y[b][i][j];
        }
        
    }
    
    for (int k = 0; k < 64; k++) {
        int pos = position[k];
        int i = pos / 8;
        int j = pos % 8;

        ret.Cb[k] = mcu->Cb[i][j];
        ret.Cr[k] = mcu->Cr[i][j];
    }

    return ret;
}