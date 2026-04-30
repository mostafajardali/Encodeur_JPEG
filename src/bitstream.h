#ifndef BITSTREAM_H_
#define BITSTREAM_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct 
{
    
    FILE *file;
    uint8_t byte;
    int nb_bit;
}bs;

void init_bitstream(FILE *fichier,bs *modif);

void ecriture_flux(uint16_t entree,uint8_t len,bs *modif);


void flush_bitstream(bs *modif);

#endif