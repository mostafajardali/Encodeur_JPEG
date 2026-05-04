#include <stdlib.h>
#include "../include/qtables.h"
#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "math.h"
#include "zigzag.h"
#include "quantificateur.h"
#include "bitstream.h"
#include "huffman.h"
#include "../include/htables.h"
#include "jpeg_entree.h"
#include "AC.h"
#include <time.h>


int pred_Y = 0;
int pred_Cb = 0;
int pred_Cr = 0;

int p6=0;


int main(int argc, char **argv)
{
    
       if (argc != 2)
    {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    clock_t debut = clock();

    FILE *out=fopen("resultat.jpeg","wb");

    

    ImageYCbCr res = transformation(argv[1],&p6);
    // MCU azouz = decoupe(&res, 0, 0);
    // MCU *obaida = DCT_generale(&azouz);

     int nb_bloc_x = (res.width + 7) / 8;
     int nb_bloc_y = (res.height + 7) / 8;

    HuffCode huff_DC_Y[256] = {0};
    HuffCode huff_AC_Y[256] = {0};

    HuffCode huff_DC_CbCr[256] = {0};
    HuffCode huff_AC_CbCr[256] = {0};

    ecrire_SOI(out);

    ecrire_APP0(out);

    ecrire_DQT(out );

    ecrire_SOFO(out, res.height, res.width,  p6);

    ecrire_DHT(out,  p6);

    ecrire_SOS(out,  p6);

    bs flux;

    init_bitstream(out,&flux);

     

  

    build_huffman_table(
        huff_DC_Y,
        htables_nb_symb_per_lengths[0][0], // DC, Y
        htables_symbols[0][0]              // DC, Y
    );

    build_huffman_table(
        huff_AC_Y,
        htables_nb_symb_per_lengths[1][0], // AC, Y
        htables_symbols[1][0]              // AC, Y
    );
    build_huffman_table(
        huff_DC_CbCr,
        htables_nb_symb_per_lengths[0][1], // DC, cbcr
        htables_symbols[0][1]              // DC, cbcr
    );
    build_huffman_table(
        huff_AC_CbCr,
        htables_nb_symb_per_lengths[1][1], // AC, cbcr
        htables_symbols[1][1]              // AC, cbcrY
    );

    for (int y = 0; y < nb_bloc_y; y++) {
        for (int x = 0; x < nb_bloc_x; x++) {

            MCU bloc = decoupe(&res, x, y);
            MCU *dct = DCT_generale(&bloc);

            format_zigzag zz = zig_zag(dct);
            zz = quantification(zz);

            
           
    encode_DC((int)zz.Y[0],  &pred_Y,  huff_DC_Y,    &flux);
    encode_AC(zz.Y,          huff_AC_Y,              &flux);

    if (p6) {
        encode_DC((int)zz.cB[0], &pred_Cb, huff_DC_CbCr, &flux);
        encode_AC(zz.cB,         huff_AC_CbCr,           &flux);

        encode_DC((int)zz.cR[0], &pred_Cr, huff_DC_CbCr, &flux);
        encode_AC(zz.cR,         huff_AC_CbCr,           &flux);
    }
    
        }
        
    }
    flush_bitstream(&flux);
    ecrire_EOI(out);

    fclose(out);

    clock_t fin = clock();
    double temps = (double)(fin - debut) / CLOCKS_PER_SEC;

    printf("Temps d'execution : %.6f secondes\n", temps);

    return EXIT_SUCCESS;
}    

    // for (int i = 0; i < 8; i++)
    // {
    //     for (int j = 0; j < 8; j++)
    //     {
    //         int16_t val = (int16_t)round(obaida->Y[i][j]);
    //         printf("%04x ", (uint16_t)val);
    //     }
    //     printf("\n");
    // }
    // format_zigzag mostafa=zig_zag(obaida);

    // for (int i = 0; i < 64; i++)
    // {
        
    //         int16_t val = (int16_t)round(mostafa.Y[i]);
    //         printf("%04x ", (uint16_t)val);
        
    //     printf("\n quantification \n ");
    // }
    // mostafa=quantification(mostafa);
    //     for (int i = 0; i < 64; i++)
    // {
        
    //         int16_t val = (int16_t)round(mostafa.Y[i]);
    //         printf("%04x ", (uint16_t)val);
        
    //     printf("\n");
    // }
    // printf("Transformation réussie\n");

//     return EXIT_SUCCESS;
// }
