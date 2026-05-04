#include "huffman.h"
#include "quantificateur.h"
#include "huffman.h"
#include <stdio.h>
#include "bitstream.h"

void encode_AC(double T[64], HuffCode table_AC[256],bs *flux)
{
    int nb_zeros = 0;

    for (int i = 1; i < 64; i++)
    {
        int coeff = (int)T[i];

        if (coeff == 0)
        {
            int all_zero = 1;

            for (int k = i; k < 64; k++) {
                if (T[k] != 0) {
                    all_zero = 0;
                    break;
                }
            }

            if (all_zero)
            {
                HuffCode h = table_AC[0x00]; // EOB
                //print_bits(h.code, h.length);
                ecriture_flux(h.code,h.length,flux);
                break;
            }

            nb_zeros++;

            if (nb_zeros == 16)
            {
                HuffCode h = table_AC[0xF0]; // ZRL
                //print_bits(h.code, h.length);
                ecriture_flux(h.code,h.length,flux);
                nb_zeros = 0;
            }
        }
        else
        {
            int m = magnitude(coeff);
            uint8_t symbol = (nb_zeros << 4) | m;

            HuffCode h = table_AC[symbol];
            uint16_t bits = amplitude_bits(coeff, m);
            ecriture_flux(h.code,h.length,flux);
            ecriture_flux(bits,m,flux);

            // print_bits(h.code, h.length); // Huffman
            // print_bits(bits, m);          // amplitude

            nb_zeros = 0;
        }
    }

    //printf("\n");
}