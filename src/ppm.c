    #include "ppm.h"
    #include <stdint.h>
    #include "string.h"
    #include <stdio.h>
    #include <stdlib.h>
    #include <stdbool.h>

    ImageYCbCr transformation(char *image, int *p6)
    {
        FILE *file = fopen(image, "rb");

    
        char p[3];
        ImageYCbCr img;
        int maxval;
    
        if (!file || fscanf(file, "%2s %d %d %d", p, &img.width, &img.height, &maxval) != 4)
        {
            fprintf(stderr, "Erreur\n");
            fclose(file);
            exit(EXIT_FAILURE);
        }

        bool est_p6 = strcmp(p, "P6") == 0;
        bool est_p5 = strcmp(p, "P5") == 0;

        if (!est_p5 && !est_p6)
        {
            perror("fihcier invalide !!");
            exit(EXIT_FAILURE);
        }
        
        fgetc(file);

        YCbCr *res = malloc(sizeof(YCbCr) * img.height * img.width);
        int nb_pixels = img.height * img.width;

        if (est_p6)
        {
            *p6 = 1;

            RGB *pixels = malloc(sizeof(RGB) * nb_pixels);
           
            if (fread(pixels, sizeof(RGB), nb_pixels, file) != (size_t)nb_pixels) {
                fprintf(stderr, "Erreur lecture P6\n");
                free(pixels);
                exit(EXIT_FAILURE);
            }

            for (int i = 0; i < nb_pixels; i++)
            {
                RGB pixel = pixels[i];

                res[i].Y  = 0.299 * pixel.R + 0.587 * pixel.G + 0.114 * pixel.B;
                res[i].Cb = -0.1687 * pixel.R - 0.3313 * pixel.G + 0.5 * pixel.B + 128;
                res[i].Cr = 0.5 * pixel.R - 0.4187 * pixel.G - 0.0813 * pixel.B + 128;
            }

            free(pixels);
        }
        else
        {
            *p6 = 0;

            uint8_t *pixels = malloc(sizeof(uint8_t) * nb_pixels);

            if (fread(pixels, sizeof(uint8_t), nb_pixels, file) != (size_t)nb_pixels) {
                fprintf(stderr, "Erreur lecture P5\n");
                free(pixels);
                exit(EXIT_FAILURE);
            }

            for (int i = 0; i < nb_pixels; i++)
            {
                res[i].Y = pixels[i];
                res[i].Cb = 128;
                res[i].Cr = 128;
            }

            free(pixels);
        }

        fclose(file);
        img.pixels = res;
        return img;
    }
