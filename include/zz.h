#ifndef _ZZ_H_
#define _ZZ_H_

#include <stdlib.h>
#include <stdint.h>
#include "../src/zigzag.h"

// Un prototype pour une ZZ qui travaille en place
// A jeter selon vos besoins/choix


uint8_t  *zig_zag(MCU *mcu)
{
    
    uint8_t *ret=malloc(sizeof(uint8_t)*64) ;
   
        
    
    
    for (int k = 0; k < 64; k++) {
        int pos = position[k];
        int i = pos / 8;
        int j = pos % 8;

        ret[k]  = (uint8_t)mcu->Cb[i][j];
    }

    return ret;
}

#endif /* _ZZ_H_ */
