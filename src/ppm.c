#include "ppm.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

ImageYCbCr transformation(char *image, int *p6)
{
    FILE *file = fopen(image, "rb");

    if (!file)
    {
        perror("fichier inexistant !!");
        exit(EXIT_FAILURE);
    }
    char p[3];

    int maxval;
   
    if ( fscanf(file, "%2s", p) != 1) {
        fprintf(stderr, "Erreur \n");
        exit(EXIT_FAILURE);
    }
    
    bool est_p6 = strcmp(p, "P6") == 0;
    bool est_p5 = strcmp(p, "P5") == 0;

    if (!est_p5 && !est_p6)
    {
        perror("fihcier invalide !!");
        exit(EXIT_FAILURE);
    }

    ImageYCbCr img;

    
    if (fscanf(file, "%d %d", &img.width, &img.height) != 2) {
        fprintf(stderr, "Erreur \n");
        exit(EXIT_FAILURE);
    }

    if (fscanf(file, "%d", &maxval) != 1) {
        fprintf(stderr, "Erreur \n");
        exit(EXIT_FAILURE);
    }
    fgetc(file);

    YCbCr *res = malloc(sizeof(YCbCr) * img.height * img.width);

    if (est_p6)
    {
        *p6=1;
        for (int i = 0; i < img.height * img.width; i++)
        {

            RGB pixel;

            if (fread(&pixel, sizeof(RGB), 1, file) != 1) {
                 fprintf(stderr, "Erreur \n");
                 exit(EXIT_FAILURE);
            }

            res[i].Y = 0.299 * pixel.R + 0.587 * pixel.G + 0.114 * pixel.B;
            res[i].Cb = -0.1687 * pixel.R - 0.3313 * pixel.G + 0.5 * pixel.B + 128;
            res[i].Cr = 0.5 * pixel.R - 0.4187 * pixel.G - 0.0813 * pixel.B + 128;
        }
    }
    else if (est_p5)
    {
        *p6 = 0;
        for (int i = 0; i < img.height * img.width; i++)
        {

            uint8_t pixel;
            if ( fread(&pixel, 1, 1, file) != 1) {
                fprintf(stderr, "Erreur \n");
                 exit(EXIT_FAILURE);
            }
            res[i].Cb = 128;
            res[i].Cr = 128;

            res[i].Y = pixel;
        }
    }else{
        fprintf(stderr, "Erreur : format non supporte\n");
        exit(EXIT_FAILURE);
    }

    fclose(file);
    img.pixels = res;
    return img;
}
