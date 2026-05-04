#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#include "../include/qtables.h"
#include "../include/htables.h"

#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "quantificateur.h"
#include "bitstream.h"
#include "huffman.h"
#include "jpeg_entree.h"
#include "AC.h"

int pred_Y = 0;
int pred_Cb = 0;
int pred_Cr = 0;

int p6 = 0;

Mode lire_mode_sample(int argc, char **argv)
{
    /*
        Mode par défaut si l'utilisateur ne donne rien :
        4:2:0 = h2v2
    */
    Mode mode = echant_420;

    for (int i = 2; i < argc; i++)
    {
        if (strcmp(argv[i], "--sample=1x1,1x1,1x1") == 0)
        {
            mode = echant_444;
        }
        else if (strcmp(argv[i], "--sample=2x1,1x1,1x1") == 0)
        {
            mode = echant_422;
        }
        else if (strcmp(argv[i], "--sample=2x2,1x1,1x1") == 0)
        {
            mode = echant_420;
        }
        else
        {
            fprintf(stderr, "Option inconnue : %s\n", argv[i]);
            fprintf(stderr, "Options possibles : --sample=h1v1, --sample=h2v1, --sample=h2v2\n");
            exit(EXIT_FAILURE);
        }
    }

    return mode;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s image.ppm [--sample=h1v1|h2v1|h2v2]\n", argv[0]);
        return EXIT_FAILURE;
    }

    clock_t debut = clock();

    Mode mode = lire_mode_sample(argc, argv);

    FILE *out = fopen("resultat.jpeg", "wb");

    if (out == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir resultat.jpeg\n");
        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(argv[1], &p6);

    /*
        Si l'image est P5, elle est en niveaux de gris.
        Donc pas de Cb/Cr, et on force un seul bloc Y par MCU.
    */
    if (!p6)
    {
        mode = echant_444;
    }

    int mcu_width;
    int mcu_height;

    if (!p6 || mode == echant_444)
    {
        mcu_width = 8;
        mcu_height = 8;
    }
    else if (mode == echant_422)
    {
        mcu_width = 16;
        mcu_height = 8;
    }
    else if (mode == echant_420)
    {
        mcu_width = 16;
        mcu_height = 16;
    }
    else
    {
        fprintf(stderr, "Mode d'echantillonnage inconnu\n");
        fclose(out);
        return EXIT_FAILURE;
    }

    int nb_mcu_x = (res.width + mcu_width - 1) / mcu_width;
    int nb_mcu_y = (res.height + mcu_height - 1) / mcu_height;

    HuffCode huff_DC_Y[256] = {0};
    HuffCode huff_AC_Y[256] = {0};

    HuffCode huff_DC_CbCr[256] = {0};
    HuffCode huff_AC_CbCr[256] = {0};

    build_huffman_table(
        huff_DC_Y,
        htables_nb_symb_per_lengths[0][0],
        htables_symbols[0][0]
    );

    build_huffman_table(
        huff_AC_Y,
        htables_nb_symb_per_lengths[1][0],
        htables_symbols[1][0]
    );

    if (p6)
    {
        build_huffman_table(
            huff_DC_CbCr,
            htables_nb_symb_per_lengths[0][1],
            htables_symbols[0][1]
        );

        build_huffman_table(
            huff_AC_CbCr,
            htables_nb_symb_per_lengths[1][1],
            htables_symbols[1][1]
        );
    }

    ecrire_SOI(out);
    ecrire_APP0(out);
    ecrire_DQT(out);
    ecrire_SOFO(out, res.height, res.width, p6, mode);
    ecrire_DHT(out, p6);
    ecrire_SOS(out, p6);

    bs flux;
    init_bitstream(out, &flux);

    for (int y = 0; y < nb_mcu_y; y++)
    {
        for (int x = 0; x < nb_mcu_x; x++)
        {
            MCU bloc = decoupe(&res, x, y, mode);

            MCU *dct = DCT_generale(&bloc, mode);

            format_zigzag zz = zig_zag(dct, mode);

            zz = quantification(zz, mode);

            /*
                Encodage des blocs Y.
                mode = 1 pour h1v1
                mode = 2 pour h2v1
                mode = 4 pour h2v2
            */
            for (int b = 0; b < (int)mode; b++)
            {
                encode_DC((int)zz.Y[b][0], &pred_Y, huff_DC_Y, &flux);
                encode_AC(zz.Y[b], huff_AC_Y, &flux);
            }

            /*
                Pour une image couleur P6 :
                Cb et Cr sont encodés une seule fois par MCU.
            */
            if (p6)
            {
                encode_DC((int)zz.Cb[0], &pred_Cb, huff_DC_CbCr, &flux);
                encode_AC(zz.Cb, huff_AC_CbCr, &flux);

                encode_DC((int)zz.Cr[0], &pred_Cr, huff_DC_CbCr, &flux);
                encode_AC(zz.Cr, huff_AC_CbCr, &flux);
            }

            free(dct);
        }
    }

    flush_bitstream(&flux);
    ecrire_EOI(out);

    fclose(out);

    clock_t fin = clock();
    double temps = (double)(fin - debut) / CLOCKS_PER_SEC;

    printf("Temps d'execution : %.6f secondes\n", temps);

    if (p6)
    {
        if (mode == echant_444)
            printf("Mode utilise : --sample=h1v1, donc 4:4:4\n");
        else if (mode == echant_422)
            printf("Mode utilise : --sample=h2v1, donc 4:2:2\n");
        else if (mode == echant_420)
            printf("Mode utilise : --sample=h2v2, donc 4:2:0\n");
    }
    else
    {
        printf("Image P5 : niveaux de gris, pas d'echantillonnage couleur\n");
    }
    free(res.pixels);
    return EXIT_SUCCESS;
}