#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "../include/qtables.h"
#include "math.h"

format_zigzag quantification(format_zigzag zigzag,Mode mode){
    format_zigzag res = {0};
    int mode_chosi=mode_y(mode);
    for (int b = 0; b < mode_chosi; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Y[b][i]=(int)(zigzag.Y[b][i]/quantification_table_Y[i]);
        }
        
    }
    
    for (int i = 0; i < 64; i++)
    {
       
        res.Cb[i]=(int)(zigzag.Cb[i]/quantification_table_CbCr[i]);
        res.Cr[i]=(int)(zigzag.Cr[i]/quantification_table_CbCr[i]);
    }
    
    return res;

}
