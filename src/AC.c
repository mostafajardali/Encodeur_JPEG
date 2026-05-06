#include "huffman.h"
#include "quantificateur.h"
#include "huffman.h"
#include <stdio.h>
#include "bitstream.h"

/*encoder les valeur AC en utilisant le tableau des different valeur de bloc 
en ignorant la premier valeur qui correspond a la valeur de DC 
*/ 
void encode_AC(double T[64], HuffCode table_AC[256],bs *flux)
{
    int nb_zeros = 0; //cpt de nombre des zero

    for (int i = 1; i < 64; i++){ // on commence par 1 pour ignorer DC  
        int coeff = (int)T[i];
        if (coeff == 0){ // si le nombre est 0
            int tous_zero = 1; //indicateur pour savoir si tous le bloc vaut 0

            for (int k = i; k < 64; k++) {
                if (T[k] != 0) {
                    tous_zero = 0; //si on trouve une valeur different de 0 on met l'indicateur a 0 et on sort de boucle
                    break;
                }
            }
            if (tous_zero) //si tous les valeur vaut 0
            {
                HuffCode h = table_AC[0x00]; // EOB fin de bloc
                ecriture_flux(h.code,h.length,flux); // on ecrit dans le flux
                break;
            }
            nb_zeros++; // incrementation de compteur de zero
            if (nb_zeros == 16) // atteint le nombre max de zero sur 4 bit (0xF)
            {
                HuffCode h = table_AC[0xF0]; 
                ecriture_flux(h.code,h.length,flux);
                nb_zeros = 0;
            }
        }
        // si le nombre diffrent de 0
        else
        {
            int m = magnitude(coeff); //calcul de magnitude
            uint8_t symbol = (nb_zeros << 4) | m; //encodage de symbol

            HuffCode h = table_AC[symbol]; //cherhcer le code huffman qui correspond a ce symbol
            uint16_t bits = amplitude_bits(coeff, m); //calculer l'amplitude
            //ecriture dans le flux
            ecriture_flux(h.code,h.length,flux);
            ecriture_flux(bits,m,flux);

            nb_zeros = 0; //reset de cpt de nombre de zero
        }
    }

}