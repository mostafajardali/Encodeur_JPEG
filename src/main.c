#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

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

typedef struct
{
    int h[3];
    int v[3];
} Sampling;

typedef struct
{
    char *input_path;
    char *output_path;
    Mode mode;
    Sampling sample;
    int output_allocated;
} Options;

static void ecrire_u16_be(FILE *out, uint16_t val)
{
    fputc((val >> 8) & 0xff, out);
    fputc(val & 0xff, out);
}

static void ecrire_SOF0_sampling(FILE *out, uint16_t hauteur, uint16_t largeur, int couleur, Sampling sample)
{
    fputc(0xff, out);
    fputc(0xc0, out);

    if (!couleur) {
        ecrire_u16_be(out, 8 + 3 * 1);

        fputc(8, out);
        ecrire_u16_be(out, hauteur);
        ecrire_u16_be(out, largeur);

        fputc(1, out);

        fputc(1, out);
        fputc(0x11, out);
        fputc(0, out);
    } else {
        ecrire_u16_be(out, 8 + 3 * 3);

        fputc(8, out);
        ecrire_u16_be(out, hauteur);
        ecrire_u16_be(out, largeur);

        fputc(3, out);

        fputc(1, out);
        fputc((sample.h[0] << 4) | sample.v[0], out);
        fputc(0, out);

        fputc(2, out);
        fputc((sample.h[1] << 4) | sample.v[1], out);
        fputc(1, out);

        fputc(3, out);
        fputc((sample.h[2] << 4) | sample.v[2], out);
        fputc(1, out);
    }
}

static int sample_valide(Sampling s)
{
    for (int c = 0; c < 3; c++) {
        if (s.h[c] < 1 || s.h[c] > 4) {
            return 0;
        }

        if (s.v[c] < 1 || s.v[c] > 4) {
            return 0;
        }

        if (s.h[c] * s.v[c] > 10) {
            return 0;
        }
    }

    if (s.h[0] % s.h[1] != 0) {
        return 0;
    }

    if (s.h[0] % s.h[2] != 0) {
        return 0;
    }

    if (s.v[0] % s.v[1] != 0) {
        return 0;
    }

    if (s.v[0] % s.v[2] != 0) {
        return 0;
    }

    return 1;
}

static Mode mode_depuis_sample(Sampling s)
{
    int nb_y = s.h[0] * s.v[0];

    if (nb_y <= 1) {
        return echant_444;
    }

    if (nb_y == 2) {
        return echant_422;
    }

    return echant_420;
}

static int nb_blocs_Y(Mode mode)
{
    if (mode == echant_444) {
        return 1;
    }

    if (mode == echant_422) {
        return 2;
    }

    if (mode == echant_420) {
        return 4;
    }

    return 1;
}

static void afficher_aide_stdout(char *prog)
{
    printf("Usage: %s [--outfile=sortie.jpg] [--sample=h1xv1,h2xv2,h3xv3] image.pgm/image.ppm\n", prog);
    printf("Options:\n");
    printf("  --help                         Affiche cette aide\n");
    printf("  --outfile=FICHIER              Choisit le fichier JPEG de sortie\n");
    printf("  --sample=h1xv1,h2xv2,h3xv3     Exemple : --sample=2x2,1x1,1x1\n");
}

static void afficher_aide_stderr(char *prog)
{
    fprintf(stderr, "Usage: %s [--outfile=sortie.jpg] [--sample=h1xv1,h2xv2,h3xv3] image.pgm/image.ppm\n", prog);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  --help                         Affiche cette aide\n");
    fprintf(stderr, "  --outfile=FICHIER              Choisit le fichier JPEG de sortie\n");
    fprintf(stderr, "  --sample=h1xv1,h2xv2,h3xv3     Exemple : --sample=2x2,1x1,1x1\n");
}

static char *nom_sortie_defaut(const char *input_path)
{
    const char *base = strrchr(input_path, '/');

    if (base == NULL) {
        base = input_path;
    } else {
        base++;
    }

    char *out = malloc(strlen("out/") + strlen(base) + strlen(".jpg") + 1);

    if (out == NULL) {
        fprintf(stderr, "Erreur : allocation impossible pour le nom de sortie\n");
        exit(EXIT_FAILURE);
    }

    sprintf(out, "out/%s", base);

    char *point = strrchr(out, '.');

    if (point != NULL) {
        strcpy(point, ".jpg");
    } else {
        strcat(out, ".jpg");
    }

    return out;
}

static Options lire_options(int argc, char **argv)
{
    Options opt;

    opt.input_path = NULL;
    opt.output_path = NULL;
    opt.output_allocated = 0;

    opt.sample.h[0] = 1;
    opt.sample.v[0] = 1;
    opt.sample.h[1] = 1;
    opt.sample.v[1] = 1;
    opt.sample.h[2] = 1;
    opt.sample.v[2] = 1;

    opt.mode = echant_444;

    for (int i = 1; i < argc; i++) {

        if (strcmp(argv[i], "--help") == 0) {
            afficher_aide_stdout(argv[0]);
            exit(EXIT_SUCCESS);
        }

        else if (strncmp(argv[i], "--outfile=", 10) == 0) {
            opt.output_path = argv[i] + 10;
            opt.output_allocated = 0;

            if (opt.output_path[0] == '\0') {
                fprintf(stderr, "Erreur : --outfile ne peut pas etre vide\n");
                exit(EXIT_FAILURE);
            }
        }

        else if (strncmp(argv[i], "--sample=", 9) == 0) {
            const char *s = argv[i] + 9;

            Sampling tmp;

            if (sscanf(s, "%dx%d,%dx%d,%dx%d",
                       &tmp.h[0], &tmp.v[0],
                       &tmp.h[1], &tmp.v[1],
                       &tmp.h[2], &tmp.v[2]) != 6) {

                fprintf(stderr, "Erreur : format --sample invalide : %s\n", s);
                exit(EXIT_FAILURE);
            }

            if (!sample_valide(tmp)) {
                fprintf(stderr, "Erreur : sous-echantillonnage illegal : %s\n", s);
                exit(EXIT_FAILURE);
            }

            opt.sample = tmp;
            opt.mode = mode_depuis_sample(tmp);
        }

        else if (argv[i][0] == '-') {
            fprintf(stderr, "Option inconnue : %s\n", argv[i]);
            exit(EXIT_FAILURE);
        }

        else {
            if (opt.input_path != NULL) {
                fprintf(stderr, "Erreur : plusieurs fichiers d'entree donnes\n");
                exit(EXIT_FAILURE);
            }

            opt.input_path = argv[i];
        }
    }

    if (opt.input_path == NULL) {
        afficher_aide_stderr(argv[0]);
        exit(EXIT_FAILURE);
    }

    if (opt.output_path == NULL) {
        opt.output_path = nom_sortie_defaut(opt.input_path);
        opt.output_allocated = 1;
    }

    return opt;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        afficher_aide_stderr(argv[0]);
        return EXIT_FAILURE;
    }

    Options opt = lire_options(argc, argv);
    Mode mode = opt.mode;
    Sampling sample = opt.sample;

    FILE *out = fopen(opt.output_path, "wb");

    if (out == NULL) {
        perror("Erreur : impossible d'ouvrir le fichier de sortie");

        if (opt.output_allocated) {
            free(opt.output_path);
        }

        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(opt.input_path, &p6);

    if (!p6) {
        mode = echant_444;

        sample.h[0] = 1;
        sample.v[0] = 1;
        sample.h[1] = 1;
        sample.v[1] = 1;
        sample.h[2] = 1;
        sample.v[2] = 1;
    }

    int mcu_width;
    int mcu_height;

    if (!p6) {
        mcu_width = 8;
        mcu_height = 8;
    } else {
        mcu_width = 8 * sample.h[0];
        mcu_height = 8 * sample.v[0];
    }

    if (mcu_width <= 0 || mcu_height <= 0) {
        fprintf(stderr, "Erreur : dimensions MCU invalides\n");

        fclose(out);
        free(res.pixels);

        if (opt.output_allocated) {
            free(opt.output_path);
        }

        return EXIT_FAILURE;
    }

    int nb_mcu_x = (res.width + mcu_width - 1) / mcu_width;
    int nb_mcu_y = (res.height + mcu_height - 1) / mcu_height;

    int nb_y = nb_blocs_Y(mode);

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

    if (p6) {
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

    /*
        Important :
        On n'appelle plus ecrire_SOFO(out, ..., mode)
        parce que cette fonction écrit sûrement seulement 444 / 422 / 420.
        Ici on écrit les vrais facteurs h/v demandés par --sample.
    */
    ecrire_SOF0_sampling(out, res.height, res.width, p6, sample);

    ecrire_DHT(out, p6);
    ecrire_SOS(out, p6);

    bs flux;
    init_bitstream(out, &flux);

    for (int y = 0; y < nb_mcu_y; y++) {
        for (int x = 0; x < nb_mcu_x; x++) {

            MCU bloc = decoupe(&res, x, y, mode);

            MCU *dct = DCT_generale(&bloc, mode);

            if (dct == NULL) {
                fprintf(stderr, "Erreur : DCT_generale a retourne NULL\n");

                fclose(out);
                free(res.pixels);

                if (opt.output_allocated) {
                    free(opt.output_path);
                }

                return EXIT_FAILURE;
            }

            format_zigzag zz = zig_zag(dct, mode);

            zz = quantification(zz, mode);

            for (int b = 0; b < nb_y; b++) {
                encode_DC((int)zz.Y[b][0], &pred_Y, huff_DC_Y, &flux);
                encode_AC(zz.Y[b], huff_AC_Y, &flux);
            }

            if (p6) {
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
    free(res.pixels);

    if (opt.output_allocated) {
        free(opt.output_path);
    }

    return EXIT_SUCCESS;
}