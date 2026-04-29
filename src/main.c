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

#include "huffman.h"
#include "htables.h"

static int  bloc_prec=0;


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

    // int nb_bloc_x = (res.width + 7) / 8;
    // int nb_bloc_y = (res.height + 7) / 8;

    HuffCode huff_DC_Y[256] = {0};

    build_huffman_table(
        huff_DC_Y,
        htables_nb_symb_per_lengths[0][0], // DC, Y
        htables_symbols[0][0]              // DC, Y
    );

    for (int y = 0; y < 1; y++) {
        for (int x = 0; x < 1; x++) {

            MCU bloc = decoupe(&res, x, y);
            MCU *dct = DCT_generale(&bloc);

            format_zigzag zz = zig_zag(dct);
            zz = quantification(zz);

            int dc = (int)zz.Y[0];

           

            printf("Bloc (%d,%d): ", x, y);
            encode_DC(dc, &bloc_prec, huff_DC_Y);
            



            free(dct);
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
