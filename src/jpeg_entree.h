#ifndef JPEG_ENTREE_H
#define JPEG_ENTREE_H

#include <stdio.h>
#include <stdint.h>
#include "decoupage.h"

void ecrire_SOI(FILE *fichier);

void ecrire_APP0(FILE *fichier);

void ecrire_COM(FILE *fichier,char* commentaire);

void ecrire_DQT(FILE *fichier );

void ecrire_SOFO(FILE *fichier, int height, int width, int p,echantillonage mode);

void ecrire_DHT(FILE *fichier, int p);

void ecrire_DHT_table(FILE *fichier,uint8_t type,uint8_t color, uint8_t index);

void ecrire_SOS(FILE *fichier, int p);

void ecrire_EOI(FILE *fichier);

#endif