#include <stdlib.h>
#include "qtables.h"
#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "math.h"
#include "zigzag.h"
#include "quantificateur.h"


int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(argv[1]);
    MCU azouz = decoupe(&res, 0, 0);
    MCU *obaida = DCT_generale(&azouz);

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int16_t val = (int16_t)round(obaida->Y[i][j]);
            printf("%04x ", (uint16_t)val);
        }
        printf("\n");
    }
    format_zigzag mostafa=zig_zag(obaida);

    for (int i = 0; i < 64; i++)
    {
        
            int16_t val = (int16_t)round(mostafa.Y[i]);
            printf("%04x ", (uint16_t)val);
        
        printf("\n quantification \n ");
    }
    mostafa=quantification(mostafa);
        for (int i = 0; i < 64; i++)
    {
        
            int16_t val = (int16_t)round(mostafa.Y[i]);
            printf("%04x ", (uint16_t)val);
        
        printf("\n");
    }
    printf("Transformation réussie\n");

    return EXIT_SUCCESS;
}
