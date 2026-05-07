#ifndef _DECOUPAGE_H_
#define _DECOUPAGE_H_

#include <stdint.h>
#include "ppm.h"
#include <stdio.h>


typedef struct
{
    int h1;
    int v1;
    int h2;
    int v2;
    int h3;
    int v3;
    
}echantillonage;


typedef struct
{
    double Y[8][8][8];
    double Cb[4][8][8];
    double Cr[4][8][8];
} MCU;

MCU decoupe(Lecture *lecture,int bloc_x, int bloc_y,echantillonage mode);

#endif