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

YCbCr transformation(Lecture *lecture,int x, int y){
    int nbr_bytes;
    YCbCr res;
    if (lecture->p6)
    {
        nbr_bytes=3;
    }else{
        nbr_bytes=1;
    }
    long offset = lecture->indice_debut + ((long)y*lecture->width +x)*nbr_bytes;

    fseek(lecture->file,offset,SEEK_SET);//deplacement de curseur 

    
        if (lecture->p6)
        {
                RGB pixel;

                if (fread(&pixel, sizeof(RGB), 1, lecture->file) != 1) {
                    fprintf(stderr, "Erreur \n");
                    exit(EXIT_FAILURE);
                }

                res.Y = 0.299 * pixel.R + 0.587 * pixel.G + 0.114 * pixel.B;
                res.Cb = -0.1687 * pixel.R - 0.3313 * pixel.G + 0.5 * pixel.B + 128;
                res.Cr = 0.5 * pixel.R - 0.4187 * pixel.G - 0.0813 * pixel.B + 128;
            }
            else{
                uint8_t pixel;
                if ( fread(&pixel, 1, 1, lecture->file) != 1) {
                    fprintf(stderr, "Erreur \n");
                    exit(EXIT_FAILURE);
                }
                res.Cb = 128;
                res.Cr = 128;

                res.Y = pixel;
            }

        return res;
    
}



      