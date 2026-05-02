#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>

#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"
#include "zigzag.h"
#include "quantificateur.h"
#include "huffman.h"
#include "AC.h"
#include "bitstream.h"
#include "../include/htables.h"

static int bloc_prec = 0;

/* ===== AFFICHAGE MATRICE 8x8 EN HEX ===== */
void afficher_matrice(MCU *bloc, const char *titre)
{
    printf("\n===== %s =====\n", titre);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int16_t val = (int16_t)round(bloc->Y[i][j]);
            printf("%04x ", (uint16_t)val);
        }
        printf("\n");
    }
}

/* ===== AFFICHAGE ZIGZAG EN HEX ===== */
void afficher_zigzag(format_zigzag zz, const char *titre)
{
    printf("\n===== %s =====\n", titre);

    for (int i = 0; i < 64; i++) {
        int16_t val = (int16_t)round(zz.Y[i]);
        printf("%04x ", (uint16_t)val);

        if ((i + 1) % 8 == 0)
            printf("\n");
    }
}

/* ===== AFFICHAGE DC + AC EN HEX ===== */
void afficher_DC_AC(format_zigzag zz)
{
    printf("\n===== DC =====\n");

    int16_t dc = (int16_t)round(zz.Y[0]);
    printf("DC = %04x  (decimal = %d)\n", (uint16_t)dc, dc);

    printf("\n===== AC =====\n");

    for (int i = 1; i < 64; i++) {
        int16_t val = (int16_t)round(zz.Y[i]);
        printf("%04x ", (uint16_t)val);

        if (i % 8 == 0)
            printf("\n");
    }

    printf("\n");
}
int p6=0;
int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageYCbCr image = transformation(argv[1],&p6);

    printf("Image: width=%d height=%d\n", image.width, image.height);

    HuffCode huff_DC_Y[256] = {0};
    HuffCode huff_AC_Y[256] = {0};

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

    FILE *out = fopen("out.bin", "wb");
    if (out == NULL) {
        perror("Erreur fopen out.bin");
        return EXIT_FAILURE;
    }

    bs flux;
    init_bitstream(out, &flux);

    MCU bloc = decoupe(&image, 0, 0);

    afficher_matrice(&bloc, "Bloc Y apres decoupage");

    MCU *bloc_dct = DCT_generale(&bloc);

    afficher_matrice(bloc_dct, "Bloc Y apres DCT");

    format_zigzag zz = zig_zag(bloc_dct);

    afficher_zigzag(zz, "Zigzag AVANT quantification");

    format_zigzag zz_q = quantification(zz);

    afficher_zigzag(zz_q, "Zigzag APRES quantification");

    afficher_DC_AC(zz_q);

    int dc = (int)round(zz_q.Y[0]);

    printf("\nDC decimal = %d\n", dc);

    printf("\n===== ENCODAGE DC =====\n");
    encode_DC(dc, &bloc_prec, huff_DC_Y,&flux);   // version printf/debug

    printf("\n===== ENCODAGE AC =====\n");
    encode_AC(zz_q.Y, huff_AC_Y, &flux);    // version flux

    flush_bitstream(&flux);
    fclose(out);

    free(bloc_dct);

    printf("\nBits AC ecrits dans out.bin\n");
    printf("\n===== FIN =====\n");

    return EXIT_SUCCESS;
}

