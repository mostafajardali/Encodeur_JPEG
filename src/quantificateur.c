#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "qtables.h"


format_zigzag quantification(format_zigzag zigzag){
    format_zigzag res;
    for (int i = 0; i < 64; i++)
    {
        res.Y[i]=round(zigzag.Y[i]/quantification_table_Y[i]);
        res.cB[i]=round(zigzag.cB[i]/quantification_table_CbCr[i]);
        res.cR[i]=round(zigzag.cR[i]/quantification_table_CbCr[i]);
    }
    
    return res;

}