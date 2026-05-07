    #include "ppm.h"
    #include <stdint.h>
    #include "string.h"
    #include <stdio.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include "decoupage.h"


void lecture_header(Lecture *lecture,char* image){
        FILE *file_image = fopen(image, "rb");

    
        char p[3];
        int maxval;
    
        if (!file_image)
        {
            
            fprintf(stderr, "Erreur ouverture de fichier\n");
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
             perror("fihcier invalide !!");
             fclose(file_image);
            exit(EXIT_FAILURE);
        }
        
        fgetc(file_image);
        lecture->file=file_image;
        lecture->indice_debut=ftell(file_image);



}
    

void transformation(Lecture *lecture,
              int bloc_x,
              int bloc_y,
              echantillonage mode,
              YCbCr *zone)
{
    int largeur_mcu = 8 * mode.h1;
    int hauteur_mcu = 8 * mode.v1;

    int base_x = bloc_x * largeur_mcu;
    int base_y = bloc_y * hauteur_mcu;

    int nbr_bytes;

    if (lecture->p6)
        nbr_bytes = 3;
    else
        nbr_bytes = 1;

    for (int i = 0; i < hauteur_mcu; i++)
    {
        int y = base_y + i;

        if (y >= lecture->height)
            y = lecture->height - 1;

        int x_debut = base_x;

        if (x_debut >= lecture->width)
            x_debut = lecture->width - 1;

        long offset = lecture->indice_debut
                    + ((long)y * lecture->width + x_debut) * nbr_bytes;

        if (fseek(lecture->file, offset, SEEK_SET) != 0)
        {
            fprintf(stderr, "Erreur fseek\n");
            exit(EXIT_FAILURE);
        }

        for (int j = 0; j < largeur_mcu; j++)
        {
            int x = base_x + j;
            int index = i * largeur_mcu + j;

            /*
                Si on dépasse à droite de l'image,
                on duplique le dernier pixel de la ligne.
            */
            if (x >= lecture->width)
            {
                int x_last = lecture->width - 1;

                long offset_last = lecture->indice_debut
                                 + ((long)y * lecture->width + x_last) * nbr_bytes;

                if (fseek(lecture->file, offset_last, SEEK_SET) != 0)
                {
                    fprintf(stderr, "Erreur fseek bord droit\n");
                    exit(EXIT_FAILURE);
                }
            }

            if (lecture->p6)
            {
                uint8_t rgb[3];

                if (fread(rgb, 1, 3, lecture->file) != 3)
                {
                    fprintf(stderr, "Erreur lecture pixel P6\n");
                    exit(EXIT_FAILURE);
                }

                uint8_t R = rgb[0];
                uint8_t G = rgb[1];
                uint8_t B = rgb[2];

                zone[index].Y  = 0.299  * R + 0.587  * G + 0.114  * B;
                zone[index].Cb = -0.1687 * R - 0.3313 * G + 0.5    * B + 128;
                zone[index].Cr = 0.5    * R - 0.4187 * G - 0.0813 * B + 128;
            }
            else
            {
                uint8_t pixel;

                if (fread(&pixel, 1, 1, lecture->file) != 1)
                {
                    fprintf(stderr, "Erreur lecture pixel P5\n");
                    exit(EXIT_FAILURE);
                }

                zone[index].Y = pixel;
                zone[index].Cb = 128;
                zone[index].Cr = 128;
            }
        }
    }
}