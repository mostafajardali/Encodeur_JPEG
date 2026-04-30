#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "../include/qtables.h"
#include "math.h"

format_zigzag quantification(format_zigzag zigzag){
    format_zigzag res;
    for (int i = 0; i < 64; i++)
    {
        res.Y[i]=(int)(zigzag.Y[i]/quantification_table_Y[i]);
        res.cB[i]=(int)(zigzag.cB[i]/quantification_table_CbCr[i]);
        res.cR[i]=(int)(zigzag.cR[i]/quantification_table_CbCr[i]);
    }
    
    return res;

}
