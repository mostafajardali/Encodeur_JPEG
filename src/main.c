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
#include "RLE.h"

static int  bloc_prec=0;
static int  bloc_prec1=0;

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

    int nb_bloc_x = (res.width + 7) / 8;
    int nb_bloc_y = (res.height + 7) / 8;

    for (int y = 0; y < nb_bloc_y; y++)
    {
        for (int x = 0; x < nb_bloc_x; x++)
        {
            MCU azouz = decoupe(&res, x, y);
            MCU *obaida = DCT_generale(&azouz);
            format_zigzag mostafa=zig_zag(obaida);
            mostafa=quantification(mostafa);
            bloc_prec1=mostafa.Y[0];
            
            DC (&mostafa, bloc_prec);
           bloc_prec=bloc_prec1;

        }

        
    }
    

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
