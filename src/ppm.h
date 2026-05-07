#ifndef _PPM_H_
#define _PPM_H_

#include <stdint.h>
#include <stdio.h>



typedef struct 
{
    uint8_t R;
    uint8_t G;
    uint8_t B;
}RGB;

typedef struct 
{
    double Y;
    double Cb;
    double Cr;
}YCbCr;


typedef struct 
{
    int p6;
    int height;
    int width;
    FILE* file;
    long indice_debut;
    
}Lecture;

void lecture_header(Lecture *lecture,char* image);

YCbCr transformation(Lecture *lecture,int x, int y);


#endif 