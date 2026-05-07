#include "ppm.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



void lecture_header(Lecture *lecture,char* image){
        FILE *file_image = fopen(image, "rb");

    
        char p[3];
        int maxval;
    
        if (!file_image)
        {
            
            fprintf(stderr, "Erreur ouverture de fichier\n");
            fclose(file_image);
            exit(EXIT_FAILURE);
        }
        

        if (fscanf(file_image, "%2s %d %d %d", p, &(lecture->width),&(lecture->height), &maxval) != 4)
        {
            fprintf(stderr, "Erreur\n");
            fclose(file_image);
            exit(EXIT_FAILURE);
        }

        lecture->p6 = strcmp(p, "P6") == 0;
        

        if (strcmp(p, "P6") == 0)
        {
            lecture->p6=1;
        }else if (strcmp(p, "P5")==0)
        {
            lecture->p6=0;
        }else{
            fprintf(stderr, "Fichier invalide\n");
            fclose(file_image);
            exit(EXIT_FAILURE);
        }
        fgetc(file_image);
        lecture->file=file_image;
        lecture->indice_debut=ftell(file_image);



}

Bande transformation(Lecture *lecture, int y_depart, int hauteur_bande){
    int nbr_bytes;
    Bande res;
    res.height = hauteur_bande;
    res.width=lecture->width;
    if (lecture->p6)
    {
        nbr_bytes=3;
    }else{
        nbr_bytes=1;
    }

    res.pixels = malloc(sizeof(YCbCr) * res.width * res.height);
    if (res.pixels == NULL)
        {
            fprintf(stderr, "Erreur malloc \n");
            exit(EXIT_FAILURE);
        }
for (int i = 0; i < hauteur_bande; i++)
    {
        int y = y_depart + i;

        if (y >= lecture->height)
        {
            y = lecture->height - 1;
        }

        long offset = lecture->indice_debut + (long)y * lecture->width * nbr_bytes;

        if (fseek(lecture->file, offset, SEEK_SET) != 0)
        {
            fprintf(stderr, "Erreur fseek dans lire_bande\n");
            free(res.pixels);
            exit(EXIT_FAILURE);
        }

        for (int x = 0; x < lecture->width; x++)
        {
            if (lecture->p6)
            {
                RGB pixel;

                if (fread(&pixel, sizeof(RGB), 1, lecture->file) != 1)
                {
                    fprintf(stderr, "Erreur fread P6 dans lire_bande\n");
                    free(res.pixels);
                    exit(EXIT_FAILURE);
                }

                res.pixels[i * res.width + x].Y = 0.299 * pixel.R + 0.587 * pixel.G + 0.114 * pixel.B;
                res.pixels[i * res.width + x].Cb = -0.1687 * pixel.R - 0.3313 * pixel.G + 0.5 * pixel.B + 128;
                res.pixels[i * res.width + x].Cr= 0.5 * pixel.R - 0.4187 * pixel.G - 0.0813 * pixel.B + 128;
            }
            else
            {
                uint8_t pixel;

                if (fread(&pixel, 1, 1, lecture->file) != 1)
                {
                    fprintf(stderr, "Erreur fread P5 dans lire_bande\n");
                    free(res.pixels);
                    exit(EXIT_FAILURE);
                }

                res.pixels[i * res.width + x].Y = pixel;
                res.pixels[i * res.width + x].Cb = 128;
                res.pixels[i * res.width + x].Cr = 128;
            }
        }
    }

    return res;
    
}



      