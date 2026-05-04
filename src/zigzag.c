#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"


static const int zigzag[64][2] = {
    {0,0},
    {0,1}, {1,0},
    {2,0}, {1,1}, {0,2},
    {0,3}, {1,2}, {2,1}, {3,0},
    {4,0}, {3,1}, {2,2}, {1,3}, {0,4},
    {0,5}, {1,4}, {2,3}, {3,2}, {4,1}, {5,0},
    {6,0}, {5,1}, {4,2}, {3,3}, {2,4}, {1,5}, {0,6},
    {0,7}, {1,6}, {2,5}, {3,4}, {4,3}, {5,2}, {6,1}, {7,0},
    {7,1}, {6,2}, {5,3}, {4,4}, {3,5}, {2,6}, {1,7},
    {2,7}, {3,6}, {4,5}, {5,4}, {6,3}, {7,2},
    {7,3}, {6,4}, {5,5}, {4,6}, {3,7},
    {4,7}, {5,6}, {6,5}, {7,4},
    {7,5}, {6,6}, {5,7},
    {6,7}, {7,6},
    {7,7}
};



format_zigzag zig_zag(MCU *mcu,Mode mode)
{
    format_zigzag ret;

    for (int  b = 0; b < (int)mode; b++)
    {
        for (int k = 0; k < 64; k++) {
        int i = zigzag[k][0];
        int j = zigzag[k][1];

        ret.Y[b][k]  = mcu->Y[b][i][j];
        }
        
    }
    
    for (int k = 0; k < 64; k++) {
        int i = zigzag[k][0];
        int j = zigzag[k][1];

        ret.Cb[k] = mcu->Cb[i][j];
        ret.Cr[k] = mcu->Cr[i][j];
    }

    return ret;
}