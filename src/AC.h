#ifndef AC_H
#define AC_H

#include "huffman.h"
#include "quantificateur.h"
#include "huffman.h"
#include "bitstream.h"

void encode_AC(format_zigzag T, HuffCode table_AC[256],bs *flux);

#endif