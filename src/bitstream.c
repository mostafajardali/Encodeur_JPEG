#include "bitstream.h"


void init_bitstream(FILE *fichier,bs *modif){
    modif->file=fichier;
    modif->byte=0;
    modif->nb_bit=0;
}


void ecriture_flux(uint16_t entree, uint8_t len, bs *modif)
{
    for (int i = 0; i < len; i++) {
        uint8_t s = (entree >> (len - 1 - i)) & 1;

        modif->byte = (modif->byte << 1) | s;
        modif->nb_bit++;

        if (modif->nb_bit == 8) {
            fputc(modif->byte, modif->file);

            if (modif->byte == 0xFF) {
                fputc(0x00, modif->file);
            }

            modif->nb_bit = 0;
            modif->byte = 0;
        }
    }
}
void flush_bitstream(bs *modif)
{
    if (modif->nb_bit > 0) {
        modif->byte <<= (8 - modif->nb_bit);
        fputc(modif->byte, modif->file);

        if (modif->byte == 0xFF) {
            fputc(0x00, modif->file);
        }

        modif->nb_bit = 0;
        modif->byte = 0;
    }
}


