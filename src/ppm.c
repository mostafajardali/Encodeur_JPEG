#include "ppm.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>


ImageYCbCr transformation(char* image){
    FILE *file=fopen(image,"rb");
    if (!file)
    {
        perror("fichier inexistant !!");
        exit(EXIT_FAILURE);
       
    }
    char p[3];
    
    int maxval;
    fscanf(file,"%2s",p);
    if ( strcmp(p, "P6") != 0)
    {
        perror("fichier en format P6 !!");
        exit(EXIT_FAILURE);
        
    }

    ImageYCbCr img;
    
    fscanf(file,"%d %d",&img.width,&img.height);
    fscanf(file,"%d" ,&maxval);
    fgetc(file);
    

    YCbCr** matrice = malloc(sizeof(YCbCr*)*img.height);

    for (int i = 0; i < img.height; i++)
    {
        matrice[i]=malloc(sizeof(YCbCr)*img.width);
    }
    
    
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            RGB pixel;

            fread(&pixel, sizeof(RGB), 1, file);

            matrice[i][j].Y  =  0.299  * pixel.R + 0.587  * pixel.G + 0.114  * pixel.B;
            matrice[i][j].Cb = -0.1687 * pixel.R - 0.3313 * pixel.G + 0.5    * pixel.B + 128;
            matrice[i][j].Cr =  0.5    * pixel.R - 0.4187 * pixel.G - 0.0813 * pixel.B + 128;
    }
}

fclose(file);
img.pixels=matrice;
return img;

    

}
