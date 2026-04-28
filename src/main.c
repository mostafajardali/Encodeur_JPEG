#include <stdlib.h>

#include "string.h"
#include <stdio.h>
#include "ppm.h"
#include "decoupage.h"
#include "DCT.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(argv[1]);
    MCU azouz = decoupe(&res, 0, 0);
    MCU *obaida = DCT_generale(&azouz);

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            printf("%f", obaida->Y[i][j]);
        }
        printf("\n");
    }

    printf("Transformation réussie\n");

    return EXIT_SUCCESS;
}
