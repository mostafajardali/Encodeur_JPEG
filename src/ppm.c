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
    