#include <stdlib.h>
#include "htables.h"
#include "qtables.h"
#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"



int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(argv[1]);

    int nb_bloc_x = (res.height +7)/8;
    int nb_bloc_y = (res.width+7) /8;

    MCU dec = decoupe(&res,0,0);

    MCU dct = DCT(&dec);

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            printf("(%f,%f,%f) ",dct.bloc[i][j].Y,dct.bloc[i][j].Cb,dct.bloc[i][j].Cr);
        }
        
    }
    
    

   

    

   
    

    return EXIT_SUCCESS;
}
