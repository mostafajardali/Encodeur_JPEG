#ifndef DCT_H
#define DCT_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "decoupage.h"

typedef struct
{
    double Y[8];
    double Cb[4];
    double Cr[4];
} CoeffDCT;

double C(int n);
void remplir_table_cos();

void dct_unidim(double *entree, double *sortie);
void dct_bidim(double bloc[8][8]);
MCU *DCT_optimale(MCU *mcu, echantillonage mode);

CoeffDCT DCT(MCU *mcu, int i, int j, echantillonage mode);
MCU *DCT_intermediare(MCU *mcu, echantillonage mode);

MCU *DCT_naive(MCU *mcu, echantillonage mode);

#endif