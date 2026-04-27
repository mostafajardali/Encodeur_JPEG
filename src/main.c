#include <stdlib.h>
#include "htables.h"
#include "qtables.h"
#include "string.h"
#include <stdio.h>
#include "ppm.h"



int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s image.ppm\n", argv[0]);
        return EXIT_FAILURE;
    }

    ImageYCbCr res = transformation(argv[1]);

   

    printf("Transformation réussie\n");

    printf("le width est : %d \n",res.width);

    return EXIT_SUCCESS;
}
