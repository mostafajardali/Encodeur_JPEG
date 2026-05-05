#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "../include/qtables.h"
#include "math.h"

format_zigzag quantification(format_zigzag zigzag,echantillonage mode){
    format_zigzag res = {0};
    
    for (int b = 0; b < mode.h1*mode.v1; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Y[b][i]=(int)(zigzag.Y[b][i]/quantification_table_Y[i]);
        }
        
    }

     for (int b = 0; b < mode.h2*mode.v2; b++)
    {
        for (int i = 0; i < 64; i++)
        {
             res.Cb[b][i]=(int)(zigzag.Cb[b][i]/quantification_table_CbCr[i]);
        }
        
    }

    for (int b = 0; b <mode.h3*mode.v3; b++)
    {
        for (int i = 0; i < 64; i++)
        {
            res.Cr[b][i]=(int)(zigzag.Cr[b][i]/quantification_table_CbCr[i]);
        }
        
    }

    
    return res;

}
