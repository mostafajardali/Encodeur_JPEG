#include "huffman.h"
#include "quantificateur.h"
#include "huffman.h"
#include <stdio.h>
#include "bitstream.h"

/*Cette fonction encode les 63 coefficients AC d'un bloc en ignorant le coefficient DC (index 0).
Elle parcourt le tableau pour appliquer le codage RLE et Huffman selon la norme JPEG.
*/

void encode_AC(double T[64], HuffCode table_AC[256], bs *flux)
{
    int nb_zeros = 0; // compteur de nombre de zeros

    for (int i = 1; i < 64; i++) // on commence par 1 pour ignorer le coefficient DC
    {
        int coeff = (int)T[i];
        if (coeff == 0)
        {                      // si le nombre est 0
            int tous_zero = 1; // indicateur pour tester si tout le bloc vaut 0

            for (int k = i; k < 64; k++)
            {
                if (T[k] != 0)
                {
                    tous_zero = 0; // si on trouve une valeur differente de 0, on met l'indicateur à 0 et on sort de la boucle
                    break;
                }
            }
            if (tous_zero) // si tous les valeurs valent 0
            {
                HuffCode h = table_AC[0x00];           // EOB fin de bloc
                ecriture_flux(h.code, h.length, flux); // on ecrit dans le flux
                break;
            }
            nb_zeros++;         // incrementation du compteur de zero
            if (nb_zeros == 16) // atteint le nombre max de zero sur 4 bit (0xF)
            {
                HuffCode h = table_AC[0xF0];
                ecriture_flux(h.code, h.length, flux);
                nb_zeros = 0;
            }
        }
        // si le coeff est different de 0
        else
        {
            int m = magnitude(coeff);             // calcul de la magnitude
            uint8_t symbol = (nb_zeros << 4) | m; // encodage du symbole

            HuffCode h = table_AC[symbol];            // cherhcer le code huffman qui correspond à ce symbole
            uint16_t bits = amplitude_bits(coeff, m); // calcul de l'amplitude
            // ecriture dans le flux
            ecriture_flux(h.code, h.length, flux);
            ecriture_flux(bits, m, flux);

            nb_zeros = 0; // remise à 0 du compteur du nombre de zeros
        }
    }
}