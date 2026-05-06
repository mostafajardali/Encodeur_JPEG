#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdint.h>
#include "bitstream.h"

typedef struct {
    uint16_t code;
    uint8_t length;
} HuffCode;
uint8_t magnitude(int n);
void table_de_huffman(HuffCode table[256],const uint8_t nb_symbol_par_taille[16],const uint8_t *symbols);

uint16_t amplitude_bits(int value, uint8_t mag);

void encode_DC(int dc, int *dc_prec, HuffCode table[256],bs *flux);

void print_bits(uint16_t value, int length);

#endif
