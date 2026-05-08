
#include "string.h"
#include <stdlib.h>
#include <stdio.h>
#include "jpeg_entree.h"
#include "../include/qtables.h"
#include "../include/htables.h"
#include <stdint.h>
#include "decoupage.h"

void ecrire_SOI(FILE *fichier){
    fputc(0xFF,fichier);
    fputc(0xD8,fichier);
}

void ecrire_APP0(FILE *fichier){
    // marqueur
    fputc(0xFF,fichier);
    fputc(0xE0,fichier);

    // length
    fputc(0x00,fichier);
    fputc(0x10,fichier);

    fputc('J',fichier);
    fputc('F',fichier);
    fputc('I',fichier);
    fputc('F',fichier);
    fputc(0x00,fichier); // "\0"

    // version
    fputc(0x01,fichier);
    fputc(0x01,fichier);

    for (unsigned i = 0; i < 7; i++)
    {
        fputc(0x00,fichier);
    }


}

void ecrire_COM(FILE *fichier,char* commentaire){

    uint16_t taille_commentaire = strlen(commentaire);

    uint16_t longueur = taille_commentaire + 2;

  
    fputc(0xFF, fichier);
    fputc(0xFE, fichier);

    
    fputc((longueur>> 8) & 0xFF, fichier);
    fputc(longueur & 0xFF, fichier);
    fwrite(commentaire, 1, taille_commentaire, fichier);

}

void ecrire_DQT(FILE *fichier ){
    fputc(0xFF,fichier);
    fputc(0xDB,fichier);

    fputc(0x00,fichier);
    fputc(0x84,fichier);

    fputc(0x00,fichier);
    for (int i = 0; i < 64; i++)
    {
        fputc(quantification_table_Y[i],fichier);
    }

    fputc(0x01,fichier);
     for (int i = 0; i < 64; i++)
    {
        fputc(quantification_table_CbCr[i],fichier);
    }
    

}


void ecrire_word(FILE *fichier, uint16_t value)
{
    fputc((value >> 8) & 0xFF, fichier);
    fputc(value & 0xFF, fichier);
}

void ecrire_SOFO(FILE *fichier, int height, int width, int p,echantillonage mode)
{
    fputc(0xFF, fichier);
    fputc(0xC0, fichier);

    if (p == 0) {
        
        ecrire_word(fichier, 11);
    } else {
       
        ecrire_word(fichier, 17); 
    }

    fputc(0x08, fichier);        

    ecrire_word(fichier, height);
    ecrire_word(fichier, width);

    if (p == 0) {
        
        fputc(0x01, fichier); 

        fputc(0x01, fichier); 
        fputc(0x11, fichier); 
        fputc(0x00, fichier); 
    } else {
        
        fputc(0x03, fichier);
        

         
         uint8_t Y  = (mode.h1 << 4) | mode.v1;
         uint8_t Cb = (mode.h2 << 4) | mode.v2;
         uint8_t Cr = (mode.h3 << 4) | mode.v3;
         
        // Y
        fputc(0x01, fichier); 
        fputc(Y, fichier); 
        fputc(0x00, fichier); 

        // Cb
        fputc(0x02, fichier); 
        fputc(Cb, fichier); 
        fputc(0x01, fichier); 

        // Cr
        fputc(0x03, fichier); 
        fputc(Cr, fichier); 
        fputc(0x01, fichier); 
    }
}


void ecrire_DHT_table(FILE *fichier,uint8_t type,uint8_t color, uint8_t index){
    fputc(0xFF, fichier);
    fputc(0xC4, fichier);

    uint16_t longueur = 2 + 1 + 16 + htables_nb_symbols[type][color];

    fputc((longueur >> 8) & 0xFF, fichier);
    fputc(longueur & 0xFF, fichier);

    uint8_t info = (type << 4) | index;
    fputc(info, fichier);

    for (int i = 0; i < 16; i++)
    {
        fputc(htables_nb_symb_per_lengths[type][color][i],fichier);
    }

    for (int i = 0; i < htables_nb_symbols[type][color]; i++)
    {
        fputc(htables_symbols[type][color][i],fichier);
    }


}

void ecrire_DHT(FILE *fichier, int p)
{
    if (p == 0) {
        // P5
        ecrire_DHT_table(fichier, 0, 0, 0); // DC Y
        ecrire_DHT_table(fichier, 1, 0, 0); // AC Y
    } else {
        // P6 
        ecrire_DHT_table(fichier, 0, 0, 0); // DC Y
        ecrire_DHT_table(fichier, 1, 0, 0); // AC Y

        ecrire_DHT_table(fichier, 0, 1, 1); // DC CbCr
        ecrire_DHT_table(fichier, 1, 1, 1); // AC CbCr
    }
}


void ecrire_SOS(FILE *fichier, int p)
{
    fputc(0xFF, fichier);
    fputc(0xDA, fichier);

    if (p == 0) {
        // P5  seulement Y
        fputc(0x00, fichier);
        fputc(0x08, fichier);

        fputc(0x01, fichier); // N = 1

        // Y id = 1 DC table 0 AC table 0
        fputc(0x01, fichier);
        fputc(0x00, fichier);

    } else {
        // P6 : 3 composantes
        fputc(0x00, fichier);
        fputc(0x0C, fichier);

        fputc(0x03, fichier); // N = 3

        // Y id = 1 DC table 0 AC table 0
        fputc(0x01, fichier);
        fputc(0x00, fichier);

        // Cb id = 2 DC table 1 AC table 1
        fputc(0x02, fichier);
        fputc(0x11, fichier);

        // Cr id = 3 DC table 1 AC table 1
        fputc(0x03, fichier);
        fputc(0x11, fichier);
    }

    // baseline sequential
    fputc(0x00, fichier); // Ss
    fputc(0x3F, fichier); // Se = 63
    fputc(0x00, fichier); // Ah/Al
}

void ecrire_EOI(FILE *fichier){
    //terminaison du fichier par 0xFFD9
    fputc(0xFF,fichier);
    fputc(0xD9,fichier);
}
