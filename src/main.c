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
#include <stdbool.h>
#include <time.h>

int pred_Y = 0;
int pred_Cb = 0;
int pred_Cr = 0;

bool fr = false; // c'est pour faire free si on a utilisé le fonction nom_fichier_de_sortie_default (malloc)

typedef struct
{
    char *fichier_entrant;
    char *fichier_resultat;
    bool progressive;
    bool time;
    bool stats;
} Options;

static echantillonage mode_simple()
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

int test_de_validation(echantillonage mode)
{
    if (mode.h1 < 1 || mode.h1 > 4 || mode.v1 < 1 || mode.v1 > 4 || mode.h2 < 1 || mode.h2 > 4 || mode.v2 < 1 || mode.v2 > 4 || mode.h3 < 1 || mode.h3 > 4 || mode.v3 < 1 || mode.v3 > 4)
        return 0;

    if (mode.h1 * mode.v1 > 8)
        return 0;

    if (mode.h2 * mode.v2 > 4)
        return 0;

    if (mode.h3 * mode.v3 > 4)
        return 0;

    if (mode.h1 * mode.v1 + mode.h2 * mode.v2 + mode.h3 * mode.v3 > 10)
        return 0;

    if (mode.h1 % mode.h2 != 0 || mode.h1 % mode.h3 != 0 || mode.v1 % mode.v2 != 0 || mode.v1 % mode.v3 != 0)
        return 0;

    return 1;
}

static void afficher_aide_stdout(char *prog)
{
    printf("Usage: %s [--outfile=sortie.jpg] [--sample=HxV,HxV,HxV] image.pgm|image.ppm\n", prog);
    printf("Options:\n");
    printf("  --help                      Affiche methode d'utilisation\n");
    printf(" --outfile=chemin de fichier de sortie         Choisit le fichier JPEG de sortie\n");
    printf("  --sample=HxV,HxV,HxV \n");
    printf("  --DCT=1|2|3        1:dct_optimal 2:dct_moyenne 3:dct_naive \n");
    printf("  --progressive       mode progressive \n");
    printf(" --time                 afficher le temps d'execution du programme\n");
    printf(" --stats                affiche tous les statistique de l'encodage\n");
}

static void afficher_aide_stderr(char *prog)
{
    fprintf(stderr, "Usage: %s [--outfile=sortie.jpg] [--sample=HxV,HxV,HxV] image.pgm|image.ppm\n", prog);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  --help                     Affiche methode d'utilisation\n");
    fprintf(stderr, "  --outfile=chemin de fichier de sortie         Choisit le fichier JPEG de sortie\n");
    fprintf(stderr, "  --sample=HxV,HxV,HxV \n");
    fprintf(stderr, "  --DCT=1|2|3        1:dct_optimal 2:dct_moyenne 3:dct_naive \n");
    fprintf(stderr, "  --progressive       mode progressive \n");
    fprintf(stderr, " --time            afficher le temps d'execution du programme\n");
    fprintf(stderr, " --stats                affiche tous les statistique de l'encodage\n");
}

// creer le fichier de sortie s'il n'est pas chosis en options
static char *nom_fichier_de_sortie_default(const char *fichier_entree)
{
    const char *base = strrchr(fichier_entree, '/'); // on cherche la derniere occurence de "/" et on point dessous

    if (base == NULL)
    {
        base = fichier_entree;
    }
    else
    {
        base++;
    }

    char *out = malloc(strlen("out/") + strlen(base) + 1);

    if (out == NULL)
    {
        fprintf(stderr, "Erreur de malloc dans la fonction nom_fihier dans le main.c\n");
        exit(EXIT_FAILURE);
    }

    sprintf(out, "out/%s", base);

    char *point = strrchr(out, '.');

    strcpy(point, ".jpg");

    return out;
}

// gerer l'option sample
static echantillonage lire_sample(int argc, char **argv)
{
    echantillonage mode = mode_simple(); // commencer par le mode simple ou tous vaut 1

    char *s = NULL;

    for (int i = 1; i < argc; i++)
    {
        if (strncmp(argv[i], "--sample=", 9) == 0)
        {
            s = argv[i] + 9; // sauter --sample=
        }
    }

    if (s == NULL)
    {
        return mode;
    }

    if (sscanf(s, "%dx%d,%dx%d,%dx%d", // recuperation des parametre de sample
               &mode.h1, &mode.v1,
               &mode.h2, &mode.v2,
               &mode.h3, &mode.v3) != 6) // verification que c bien 6 entree
    {
        fprintf(stderr, "Erreur : format --sample invalide : %s\n", s);
        exit(EXIT_FAILURE);
    }

    if (!test_de_validation(mode))
    {
        fprintf(stderr, "Erreur : sous-echantillonnage inacceptable : %s\n", s);
        exit(EXIT_FAILURE);
    }

    return mode;
}

// gerer tous les options
static Options lire_attribut(int argc, char **argv, uint8_t *choix_dct)
{
    Options attributs;
    attributs.fichier_entrant = NULL;
    attributs.fichier_resultat = NULL;
    attributs.progressive = false;
    attributs.time = false;
    attributs.stats = false;
    char *s = NULL;
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--help") == 0)
        {
            afficher_aide_stdout(argv[0]);
            exit(EXIT_SUCCESS);
        }
        else if (strncmp(argv[i], "--outfile=", 10) == 0)
        {
            attributs.fichier_resultat = argv[i] + 10;
            fr = false;

            if (attributs.fichier_resultat[0] == '\0')
            {
                fprintf(stderr, "Erreur : --outfile ne peut pas etre vide\n");
                exit(EXIT_FAILURE);
            }
        }
        else if (strncmp(argv[i], "--sample=", 9) == 0)
        {
            continue;
        }
        else if (strncmp(argv[i], "--DCT=", 6) == 0)
        {
            s = argv[i] + 6;
        }
        else if (strcmp(argv[i], "--progressive") == 0)
        {

            attributs.progressive = true;
        }
        else if (strcmp(argv[i], "--time") == 0)
        {

            attributs.time = true;
        }
        else if (strcmp(argv[i], "--stats") == 0)
        {

            attributs.stats = true;
        }
        else
        {

            attributs.fichier_entrant = argv[i];
        }
    }
    if (attributs.fichier_entrant == NULL)
    {
        afficher_aide_stderr(argv[0]);
        exit(EXIT_FAILURE);
    }

    int tmp;
    if (s == NULL)
    {
        *choix_dct = 1;
    }
    else
    {
        if (sscanf(s, "%d", &tmp) != 1)

        {
            fprintf(stderr, "Erreur : format --DCT invalide : %s\n", s);
            exit(EXIT_FAILURE);
        }
        if (tmp < 1 || tmp > 3)
        {
            fprintf(stderr, "Erreur : DCT inacceptable : %s\n", s);

            exit(EXIT_FAILURE);
        }

        *choix_dct = (uint8_t)tmp;
    }

    if (attributs.fichier_resultat == NULL)
    {
        attributs.fichier_resultat = nom_fichier_de_sortie_default(attributs.fichier_entrant);
        fr = true;
    }
    return attributs;
}

long taille_fichier(char *nom_fichier)
{
    FILE *f = fopen(nom_fichier, "rb");
    if (f == NULL)
    {
        return -1;
    }
    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    fclose(f);

    return taille;
}

void afficher_stats(Options *opt, Lecture *res, echantillonage mode, uint8_t choix, int nb_mcu_x, int nb_mcu_y, double temps)
{
    int nb_mcu = nb_mcu_x * nb_mcu_y;

    int y_blocks = nb_mcu * mode.h1 * mode.v1;
    int blocs_Cb = res->p6 ? nb_mcu * mode.h2 * mode.v2 : 0;
    int blocs_Cr = res->p6 ? nb_mcu * mode.h3 * mode.v3 : 0;

    long size = taille_fichier(opt->fichier_resultat);

    printf("\n***** JPEG encoder statistics *****\n");
    printf("Input file       : %s\n", opt->fichier_entrant);
    printf("Output file      : %s\n", opt->fichier_resultat);
    printf("Image size       : %d x %d\n", res->width, res->height);
    printf("Format           : %s\n", res->p6 ? "P6 image couleur" : "P5 image gris");
    printf("Sampling         : %dx%d,%dx%d,%dx%d\n", mode.h1, mode.v1, mode.h2, mode.v2, mode.h3, mode.v3);
    char *x = opt->progressive ? "progressive" : "mode sequentiel";
    printf("Mode             : %s\n", x);

    if (choix == 1)
        printf("DCT              : optimal\n");
    else if (choix == 2)
        printf("DCT              : intermediate\n");
    else
        printf("DCT              : naive\n");

    printf("MCU size         : %d x %d\n", 8 * mode.h1, 8 * mode.v1);
    printf("Nbrs de MCU    : %d x %d = %d\n", nb_mcu_x, nb_mcu_y, nb_mcu);
    printf("Y blocks         : %d\n", y_blocks);

    if (res->p6)
    {
        printf("Cb blocks        : %d\n", blocs_Cb);
        printf("Cr blocks        : %d\n", blocs_Cr);
    }

    if (temps >= 0.0)
        printf("Temps d'execution   : %.6f s\n", temps);

    if (size >= 0)
        printf("Output size      : %.2f KB\n", size / 1024.0);

    printf("*************************************\n");
}

// fonction principale qui parcourt les MCU et encode les coefficients JPEG
void boucle_principal(HuffCode huff_DC_Y[256], HuffCode huff_AC_Y[256], HuffCode huff_DC_CbCr[256],
                      int Ss, int cmp, int Se, bs *flux, HuffCode huff_AC_CbCr[256], int nb_mcu_x, int nb_mcu_y, int mcu_height, echantillonage mode, uint8_t choix, Lecture *res, bool scan_sequentiel)
{

    for (int y = 0; y < nb_mcu_y; y++)
    {
        Bande bande = transformation(res, y * mcu_height, mcu_height);

        for (int x = 0; x < nb_mcu_x; x++)
        {

            MCU *bloc = malloc(sizeof(MCU));
            if (!bloc)
                exit(EXIT_FAILURE);

            decoupe(&bande, x, mode, bloc);
            MCU *dct = NULL;
            if (choix == 1)
            {
                dct = DCT_optimale(bloc, mode);
            }
            else if (choix == 2)
            {
                dct = DCT_intermediare(bloc, mode);
            }
            else if (choix == 3)
            {
                dct = DCT_naive(bloc, mode);
            }

            format_zigzag zz = zig_zag(dct, mode);
            zz = quantification(zz, mode);

            for (int b = 0; b < mode.h1 * mode.v1; b++)
            {
                if (scan_sequentiel || (Se == 0 && Ss == 0))
                {
                    encode_DC((int)zz.Y[b][0], &pred_Y, huff_DC_Y, flux);
                }

                if (scan_sequentiel || (Ss > 0 && cmp == 1))
                {
                    encode_AC(zz.Y[b], huff_AC_Y, flux);
                }
            }

            if (res->p6)
            {
                for (int b = 0; b < mode.h2 * mode.v2; b++)
                {
                    if (scan_sequentiel || (Se == 0 && Ss == 0))
                    {

                        encode_DC((int)zz.Cb[b][0], &pred_Cb, huff_DC_CbCr, flux);
                    }

                    if (scan_sequentiel || (cmp == 2 && Ss > 0))
                    {
                        encode_AC(zz.Cb[b], huff_AC_CbCr, flux);
                    }
                }

                for (int b = 0; b < mode.h3 * mode.v3; b++)
                {
                    if (scan_sequentiel || (Se == 0 && Ss == 0))
                    {
                        encode_DC((int)zz.Cr[b][0], &pred_Cr, huff_DC_CbCr, flux);
                    }
                    if (scan_sequentiel || (cmp == 3 && Ss > 0))
                    {
                        encode_AC(zz.Cr[b], huff_AC_CbCr, flux);
                    }
                }
            }

            free(dct);
            free(bloc);
        }
        free(bande.pixels);
    }
}

int main(int argc, char **argv)
{
    clock_t debut = clock();
    if (argc < 2)
    {
        afficher_aide_stderr(argv[0]);
        return EXIT_FAILURE;
    }
    uint8_t choix;
    Options opt = lire_attribut(argc, argv, &choix);
    echantillonage mode = lire_sample(argc, argv);

    bool scan_sequentiel = (opt.progressive ? false : true);

    FILE *out = fopen(opt.fichier_resultat, "wb");

    if (out == NULL)
    {
        perror("erreur d'ouverture de fichier ");

        if (fr)
        {
            free(opt.fichier_resultat);
        }

        return EXIT_FAILURE;
    }

    Lecture res;
    lecture_header(&res, opt.fichier_entrant);

    if (!res.p6)
    {
        mode = mode_simple();
    }

    int mcu_width = 8 * mode.h1;
    int mcu_height = 8 * mode.v1;

    int nb_mcu_x = (res.width + mcu_width - 1) / mcu_width;
    int nb_mcu_y = (res.height + mcu_height - 1) / mcu_height;

    HuffCode *huff_DC_Y = calloc(256, sizeof(HuffCode));
    HuffCode *huff_AC_Y = calloc(256, sizeof(HuffCode));
    HuffCode *huff_DC_CbCr = calloc(256, sizeof(HuffCode));
    HuffCode *huff_AC_CbCr = calloc(256, sizeof(HuffCode));

    if (!huff_DC_Y || !huff_AC_Y || !huff_DC_CbCr || !huff_AC_CbCr)
    {
        fprintf(stderr, "Erreur malloc Huffman\n");
        exit(EXIT_FAILURE);
    }
    table_de_huffman(
        huff_DC_Y,
        htables_nb_symb_per_lengths[0][0],
        htables_symbols[0][0]);

    table_de_huffman(
        huff_AC_Y,
        htables_nb_symb_per_lengths[1][0],
        htables_symbols[1][0]);

    if (res.p6)
    {
        table_de_huffman(
            huff_DC_CbCr,
            htables_nb_symb_per_lengths[0][1],
            htables_symbols[0][1]);

        table_de_huffman(
            huff_AC_CbCr,
            htables_nb_symb_per_lengths[1][1],
            htables_symbols[1][1]);
    }

    ecrire_SOI(out);
    ecrire_APP0(out);
    ecrire_COM(out, "Encodeur jpeg");
    ecrire_DQT(out);
    ecrire_SOFO(out, res.height, res.width, res.p6, mode, opt.progressive);
    ecrire_DHT(out, res.p6);

    if (!opt.progressive)
    {

        ecrire_SOS(out, res.p6, 0, 63, 0, 0, 0, opt.progressive);

        bs flux;
        init_bitstream(out, &flux);

        boucle_principal(huff_DC_Y, huff_AC_Y, huff_DC_CbCr, 0, 0, 63, &flux, huff_AC_CbCr, nb_mcu_x, nb_mcu_y, mcu_height, mode, choix, &res, scan_sequentiel);

        flush_bitstream(&flux);
    }
    else
    {
        bs flux;

        // Scan DC : Y + Cb + Cr
        ecrire_SOS(out, res.p6, 0, 0, 0, 0, 0, true);
        init_bitstream(out, &flux);

        pred_Y = 0;
        pred_Cb = 0;
        pred_Cr = 0;

        boucle_principal(huff_DC_Y, huff_AC_Y, huff_DC_CbCr, 0, 0, 0, &flux, huff_AC_CbCr, nb_mcu_x, nb_mcu_y, mcu_height, mode, choix, &res, scan_sequentiel);

        flush_bitstream(&flux);

        // Scan AC

        // PPM : AC Y
        ecrire_SOS(out, res.p6, 1, 63, 0, 0, 1, opt.progressive);
        init_bitstream(out, &flux);

        boucle_principal(huff_DC_Y, huff_AC_Y, huff_DC_CbCr, 1, 1, 63, &flux, huff_AC_CbCr, nb_mcu_x, nb_mcu_y, mcu_height, mode, choix, &res, scan_sequentiel);

        flush_bitstream(&flux);
        if (res.p6)
        {

            // PPM : AC Cb
            ecrire_SOS(out, res.p6, 1, 63, 0, 0, 2, opt.progressive);
            init_bitstream(out, &flux);

            boucle_principal(huff_DC_Y, huff_AC_Y, huff_DC_CbCr, 1, 2, 63, &flux, huff_AC_CbCr, nb_mcu_x, nb_mcu_y, mcu_height, mode, choix, &res, scan_sequentiel);

            flush_bitstream(&flux);

            // PPM : AC Cr
            ecrire_SOS(out, res.p6, 1, 63, 0, 0, 3, opt.progressive);
            init_bitstream(out, &flux);

            boucle_principal(huff_DC_Y, huff_AC_Y, huff_DC_CbCr, 1, 3, 63, &flux, huff_AC_CbCr, nb_mcu_x, nb_mcu_y, mcu_height, mode, choix, &res, scan_sequentiel);

            flush_bitstream(&flux);
        }
    }

    ecrire_EOI(out);

    clock_t fin = clock();
    double temps = (double)(fin - debut) / CLOCKS_PER_SEC;

    fclose(out);
    fclose(res.file);

    if (opt.stats || opt.time)
    {

        if (opt.stats)
        {
            afficher_stats(&opt, &res, mode, choix, nb_mcu_x, nb_mcu_y, temps);
        }
        if (opt.time)
        {
            printf("Temps d'exécution : %f seconde\n", temps);
        }
    }

    if (fr)
    {
        free(opt.fichier_resultat);
    }
    free(huff_AC_CbCr);
    free(huff_AC_Y);
    free(huff_DC_CbCr);
    free(huff_DC_Y);

    return EXIT_SUCCESS;
}