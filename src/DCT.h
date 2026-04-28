#ifndef DCT_H
#define DCT_H

#include <stdint.h>

/* ===== Structures ===== */

typedef struct
{
    int Y[8][8];
    int Cb[8][8];
    int Cr[8][8];
} MCU;

typedef struct
{
    double y;
    double cb;
    double cr;
} freq;

typedef struct
{
    float y[8][8];
    float cb[8][8];
    float cr[8][8];
} MCU_freq;

float C(int n);

freq DCT(MCU *mcu, int i, int j);

MCU_freq *DCT_generale(MCU *mcu);

#endif