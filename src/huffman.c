#include <stdint.h>
#include <stdlib.h>
#include "huffman.h"
#include <stdio.h>
#include "bitstream.h"

/*Ce module implémente la génération des tables de Huffman canoniques et l'encodage des coefficients DC selon la norme JPEG.
Il fournit les fonctions de calcul de la classe de magnitude et de l'amplitude binaire, permettant ainsi de coder les coefficients DC injectés directement dans le flux binaire.
*/

// constructon de table de huffman canonique
// les codes Huffman ont une longueur maximale de 16 bits
void table_de_huffman(HuffCode table[256], const uint8_t nb_symbol_par_taille[16], const uint8_t *symbols)
{

    uint16_t code = 0;
    int pos = 0;

    for (int len = 0; len < 16; len++)
    {
        int nb = nb_symbol_par_taille[len];

        for (int i = 0; i < nb; i++)
        {
            uint8_t sym = symbols[pos];
            table[sym].code = code;
            table[sym].length = len + 1; // les symboles à longueur 1 sont stoqués à l'indice 0
            code++;
            pos++;
        }
        code <<= 1; // augmentation du code de 1 bit
    }
}

// calcul de la magnitude en comptant le nombre des bits necessaire pour representer la valeur absolue de n
uint8_t magnitude(int n)
{
    if (n == 0)
        return 0;

    int abs_n = abs(n);
    uint8_t m = 0; // compteur pour trouver magnitude

    while (abs_n > 0)
    {
        abs_n >>= 1; // decaler de 1 bit à droite pour supprimer un bit
        m++;
    }

    return m;
}

// Calcul des bits d'amplitude associés à une valeur donnée dans une classe de magnitude
uint16_t amplitude_bits(int value, uint8_t mag)
{
    if (mag == 0)
        return 0;

    if (value >= 0)
        return (uint16_t)value;

    return (uint16_t)(value + ((1 << mag) - 1));
}

// encoder la valeur du coefficient DC en prenant le courant et le precedent avec la table de huffman déjà construite
void encode_DC(int dc, int *dc_prec, HuffCode table[256], bs *flux)
{
    int delta = dc - *dc_prec; // calcul de la difference entre dc courant et dc precedent

    int mag = magnitude(delta); // calcul de la magnitude

    HuffCode h = table[mag];

    uint16_t bits = amplitude_bits(delta, mag);

    ecriture_flux(h.code, h.length, flux); // ecriture du code huffman dans le flux

    ecriture_flux(bits, mag, flux);
    *dc_prec = dc;
}