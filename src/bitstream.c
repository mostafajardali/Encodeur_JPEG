#include "bitstream.h"

/*Ce code implémente un flux binaire sortant via trois fonctions : l'initialisation de la structure,
l'écriture bit à bit qui gère en particulier le masquage 0xFF propre au JPEG,
et la fonction flush qui aligne et écrit les derniers bits restants sur un octet complet.
*/

// initialisation de la structure de flux binaire (bitstream) à partir d'un fichier
void init_bitstream(FILE *fichier, bs *modif)
{
    modif->file = fichier;
    modif->byte = 0;
    modif->nb_bit = 0;
}

void ecriture_flux(uint16_t entree, uint8_t len, bs *modif)
{
    for (int i = 0; i < len; i++)
    {
        uint8_t s = (entree >> (len - 1 - i)) & 1; // recuperation du bit de poids fort

        modif->byte = (modif->byte << 1) | s; // ajouter le bit s à l'octet pour l'écrire sur le flux
        modif->nb_bit++;                      // incrementation du compteur de bits

        // quand l'octet est complet, on l'écrit sur le flux
        if (modif->nb_bit == 8)
        {
            fputc(modif->byte, modif->file);

            if (modif->byte == 0xFF)
            {
                fputc(0x00, modif->file);
            }

            modif->nb_bit = 0;
            modif->byte = 0;
        }
    }
}
// fonction pour gerer le cas où le dernier octet n'es pas complet (dans ce cas, on ajoute des 0)
void flush_bitstream(bs *modif)
{
    if (modif->nb_bit > 0)
    {
        modif->byte <<= (8 - modif->nb_bit);
        fputc(modif->byte, modif->file);

        if (modif->byte == 0xFF)
        {
            fputc(0x00, modif->file);
        }

        modif->nb_bit = 0;
        modif->byte = 0;
    }
}
