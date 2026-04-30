#include <stdint.h>
#include <stdlib.h>
#include "huffman.h"
#include <stdio.h>

/*
 * Construction de la table Huffman
 * table : sortie (symbole -> code + longueur)
 * nb_lengths : nombre de symboles pour chaque longueur (1..16)
 * symbols : liste des symboles
 */
void build_huffman_table(HuffCode table[256],
                         const uint8_t nb_lengths[16],
                         const uint8_t *symbols)
{
    uint16_t code = 0;
    int pos = 0;

    for (int len = 1; len <= 16; len++) {
        int nb = nb_lengths[len - 1];

        for (int i = 0; i < nb; i++) {
            uint8_t sym = symbols[pos];

            table[sym].code = code;
            table[sym].length = len;

            code++;
            pos++;
        }

        code <<= 1;
    }
}

int magnitude(int n) {
    if (n == 0) return 0;

    int abs_n = abs(n);
    int m = 0;

    while (abs_n > 0) {
        abs_n >>= 1; 
        m++;
    }

    return m;
}

/*
 * Calcul des bits d'amplitude
 * (partie après le Huffman)
 */
uint16_t amplitude_bits(int value, int mag)
{
    if (mag == 0)
        return 0;

    if (value >= 0)
        return (uint16_t)value;

    return (uint16_t)(value + ((1 << mag) - 1));
}

/*
 * Encodage DC (Y, Cb ou Cr selon la table donnée)
 */

 void print_bits(uint16_t value, int length)
{
    for (int i = length - 1; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
    }
}
void encode_DC(int dc, int *dc_prec, HuffCode table[256])
{
    int delta = dc - *dc_prec;

    int mag = magnitude(delta);

    HuffCode h = table[mag];

    uint16_t bits = amplitude_bits(delta, mag);

    printf("DC=%d delta=%d mag=%d | Huff=", dc, delta, mag);
    print_bits(h.code, h.length);

    printf(" | amplitude=");
    print_bits(bits, mag);

    printf(" | resultat=");
    print_bits(h.code, h.length);
    print_bits(bits, mag);

    printf("\n");

    *dc_prec = dc;
}