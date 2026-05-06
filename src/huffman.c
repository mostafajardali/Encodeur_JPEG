#include <stdint.h>
#include <stdlib.h>
#include "huffman.h"
#include <stdio.h>
#include "bitstream.h"


//constructon de table de huffman canonique
//les codes Huffman ont une longueur maximale de 16 bits
void table_de_huffman(HuffCode table[256],const uint8_t nb_symbol_par_taille[16],const uint8_t *symbols){

    uint16_t code=0;
    int pos=0;

    for (int len = 0; len < 16; len++){
        int nb = nb_symbol_par_taille[len];

        for (int i=0;i <nb; i++) {
            uint8_t sym = symbols[pos];
            table[sym].code =code;
            table[sym].length =len+1; //les symbol a longueur 1 sont stocke a l'indice 0
            code++;
            pos++;
        }
        code<<=1;//augmentation de code de 1 bit
    }
}

// calcul de magnitude en comptant le nombre des bits necessaire pour representer la valeur absolue de n
uint8_t magnitude(int n) {
    if (n == 0) return 0;

    int abs_n = abs(n);
    uint8_t m = 0; //cpt de magnitude

    while (abs_n > 0) {
        abs_n>>=1; //decaler de 1 a droite pour supprimer un bit
        m++;
    }

    return m;
}

//Calcul des bits d'amplitude associes a une valeur donnée dans un classe magnitude
uint16_t amplitude_bits(int value, uint8_t mag)
{
    if (mag==0) return 0;

    if (value>=0) return (uint16_t)value;

    return (uint16_t)(value + ((1<<mag)-1));
}




//encoder la valeur de DC en prenant la DC courant et precedent avec le table de huffman dejas construit 
void encode_DC(int dc, int *dc_prec, HuffCode table[256],bs *flux)
{
    int delta = dc - *dc_prec; //calcul de la difference entre dc courant et dc precedent

    int mag = magnitude(delta); //calcul magnitude

    HuffCode h = table[mag];

    uint16_t bits = amplitude_bits(delta, mag);

    ecriture_flux(h.code,h.length,flux); //ecriture de code huffman dans le flux

    ecriture_flux(bits,mag,flux);
    *dc_prec=dc;
}