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
    char *input_path;
    char *output_path;
    echantillonage mode;
    int output_allocated;
} Options;

static echantillonage mode_defaut(void)
{
    echantillonage mode;

    mode.h1 = 1;
    mode.v1 = 1;
    mode.h2 = 1;
    mode.v2 = 1;
    mode.h3 = 1;
    mode.v3 = 1;

    return mode;
}

static int sample_valide(echantillonage mode)
{
    if (mode.h1 < 1 || mode.h1 > 4 ||
        mode.v1 < 1 || mode.v1 > 4 ||
        mode.h2 < 1 || mode.h2 > 4 ||
        mode.v2 < 1 || mode.v2 > 4 ||
        mode.h3 < 1 || mode.h3 > 4 ||
        mode.v3 < 1 || mode.v3 > 4)
    {
        return 0;
    }

    if (mode.h1 * mode.v1 > 8)
    {
        return 0;
    }

    if (mode.h2 * mode.v2 > 4)
    {
        return 0;
    }

    if (mode.h3 * mode.v3 > 4)
    {
        return 0;
    }

    if (mode.h1 * mode.v1 + mode.h2 * mode.v2 + mode.h3 * mode.v3 > 10)
    {
        return 0;
    }

    if (mode.h1 % mode.h2 != 0 ||
        mode.h1 % mode.h3 != 0 ||
        mode.v1 % mode.v2 != 0 ||
        mode.v1 % mode.v3 != 0)
    {
        return 0;
    }

    return 1;
}

static void afficher_aide_stdout(char *prog)
{
    printf("Usage: %s [--outfile=sortie.jpg] [--sample=h1v1|h2v1|h2v2|HxV,HxV,HxV] image.pgm/image.ppm\n", prog);
    printf("Options:\n");
    printf("  --help                     Affiche cette aide\n");
    printf("  --outfile=FICHIER          Choisit le fichier JPEG de sortie\n");
    printf("  --sample=h1v1              Equivalent a --sample=1x1,1x1,1x1\n");
    printf("  --sample=h2v1              Equivalent a --sample=2x1,1x1,1x1\n");
    printf("  --sample=h2v2              Equivalent a --sample=2x2,1x1,1x1\n");
    printf("  --sample=HxV,HxV,HxV       Exemple : --sample=4x1,2x1,4x1\n");
}

static void afficher_aide_stderr(char *prog)
{
    fprintf(stderr, "Usage: %s [--outfile=sortie.jpg] [--sample=h1v1|h2v1|h2v2|HxV,HxV,HxV] image.pgm/image.ppm\n", prog);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  --help                     Affiche cette aide\n");
    fprintf(stderr, "  --outfile=FICHIER          Choisit le fichier JPEG de sortie\n");
    fprintf(stderr, "  --sample=h1v1              Equivalent a --sample=1x1,1x1,1x1\n");
    fprintf(stderr, "  --sample=h2v1              Equivalent a --sample=2x1,1x1,1x1\n");
    fprintf(stderr, "  --sample=h2v2              Equivalent a --sample=2x2,1x1,1x1\n");
    fprintf(stderr, "  --sample=HxV,HxV,HxV       Exemple : --sample=4x1,2x1,4x1\n");
}

static char *nom_sortie_defaut(const char *input_path)
{
    const char *base = strrchr(input_path, '/');

    if (base == NULL)
    {
        base = input_path;
    }
    else
    {
        base++;
    }

    char *out = malloc(strlen("out/") + strlen(base) + strlen(".jpg") + 1);

    if (out == NULL)
    {
        fprintf(stderr, "Erreur : allocation impossible pour le nom de sortie\n");
        exit(EXIT_FAILURE);
    }

    sprintf(out, "out/%s", base);

    char *point = strrchr(out, '.');

    if (point != NULL)
    {
        strcpy(point, ".jpg");
    }
    else
    {
        strcat(out, ".jpg");
    }

    return out;
}

static echantillonage lire_sample(const char *s)
{
    echantillonage mode = mode_defaut();

    if (strcmp(s, "h1v1") == 0)
    {
        mode.h1 = 1;
        mode.v1 = 1;
        mode.h2 = 1;
        mode.v2 = 1;
        mode.h3 = 1;
        mode.v3 = 1;
    }
    else if (strcmp(s, "h2v1") == 0)
    {
        mode.h1 = 2;
        mode.v1 = 1;
        mode.h2 = 1;
        mode.v2 = 1;
        mode.h3 = 1;
        mode.v3 = 1;
    }
    else if (strcmp(s, "h2v2") == 0)
    {
        mode.h1 = 2;
        mode.v1 = 2;
        mode.h2 = 1;
        mode.v2 = 1;
        mode.h3 = 1;
        mode.v3 = 1;
    }
    else
    {
        if (sscanf(s, "%dx%d,%dx%d,%dx%d",
                   &mode.h1, &mode.v1,
                   &mode.h2, &mode.v2,
                   &mode.h3, &mode.v3) != 6)
        {
            fprintf(stderr, "Erreur : format --sample invalide : %s\n", s);
            exit(EXIT_FAILURE);
        }
    }

    if (!sample_valide(mode))
    {
        fprintf(stderr, "Erreur : sous-echantillonnage illegal : %s\n", s);
        exit(EXIT_FAILURE);
    }

    return mode;
}

static Options lire_options(int argc, char **argv)
{
    Options opt;

    opt.input_path = NULL;
    opt.output_path = NULL;
    opt.mode = mode_defaut();
    opt.output_allocated = 0;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--help") == 0)
        {
            afficher_aide_stdout(argv[0]);
            exit(EXIT_SUCCESS);
        }
        else if (strncmp(argv[i], "--outfile=", 10) == 0)
        {
            opt.output_path = argv[i] + 10;
            opt.output_allocated = 0;

            if (opt.output_path[0] == '\0')
            {
                fprintf(stderr, "Erreur : --outfile ne peut pas etre vide\n");
                exit(EXIT_FAILURE);
            }
        }
        else if (strncmp(argv[i], "--sample=", 9) == 0)
        {
            const char *s = argv[i] + 9;
            opt.mode = lire_sample(s);
        }
        else if (argv[i][0] == '-')
        {
            fprintf(stderr, "Option inconnue : %s\n", argv[i]);
            exit(EXIT_FAILURE);
        }
        else
        {
            if (opt.input_path != NULL)
            {
                fprintf(stderr, "Erreur : plusieurs fichiers d'entree donnes\n");
                exit(EXIT_FAILURE);
            }

            opt.input_path = argv[i];
        }
    }

    if (opt.input_path == NULL)
    {
        afficher_aide_stderr(argv[0]);
        exit(EXIT_FAILURE);
    }

    if (opt.output_path == NULL)
    {
        opt.output_path = nom_sortie_defaut(opt.input_path);
        opt.output_allocated = 1;
    }

    return opt;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        afficher_aide_stderr(argv[0]);
        return EXIT_FAILURE;
    }

    Options opt = lire_options(argc, argv);
    echantillonage mode = opt.mode;

    FILE *out = fopen(opt.output_path, "wb");

    if (out == NULL)
    {
        perror("Erreur : impossible d'ouvrir le fichier de sortie");

        if (opt.output_allocated)
        {
            free(opt.output_path);
        }

        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(opt.input_path, &p6);

    if (!p6)
    {
        mode = mode_defaut();
    }

    int mcu_width = 8 * mode.h1;
    int mcu_height = 8 * mode.v1;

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

            if (dct == NULL)
            {
                fprintf(stderr, "Erreur : DCT_generale a retourne NULL\n");

                fclose(out);
                free(res.pixels);

                if (opt.output_allocated)
                {
                    free(opt.output_path);
                }

                return EXIT_FAILURE;
            }

            format_zigzag zz = zig_zag(dct, mode);
            zz = quantification(zz, mode);

            for (int b = 0; b < mode.h1 * mode.v1; b++)
            {
                encode_DC((int)zz.Y[b][0], &pred_Y, huff_DC_Y, &flux);
                encode_AC(zz.Y[b], huff_AC_Y, &flux);
            }

            if (p6)
            {
                for (int b = 0; b < mode.h2 * mode.v2; b++)
                {
                    encode_DC((int)zz.Cb[b][0], &pred_Cb, huff_DC_CbCr, &flux);
                    encode_AC(zz.Cb[b], huff_AC_CbCr, &flux);
                }

                for (int b = 0; b < mode.h3 * mode.v3; b++)
                {
                    encode_DC((int)zz.Cr[b][0], &pred_Cr, huff_DC_CbCr, &flux);
                    encode_AC(zz.Cr[b], huff_AC_CbCr, &flux);
                }
            }

            free(dct);
        }
    }

    flush_bitstream(&flux);
    ecrire_EOI(out);

    fclose(out);
    free(res.pixels);

    if (opt.output_allocated)
    {
        free(opt.output_path);
    }

    return EXIT_SUCCESS;
}