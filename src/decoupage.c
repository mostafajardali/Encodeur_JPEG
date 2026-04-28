#include "decoupage.h"
#include <stdint.h>
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ppm.h"

Block decoupe(ImageYCbCr image,int bloc_x,int bloc_y,choix c){
    Block res;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int x = bloc_x * 8 +j ;
            int y = bloc_y * 8 +i ;

            if (x >= image.width )
            {
                x= image.width - 1;
            }

            if (y >= image.height)
            {
                y = image.height-1;
            }
            
            

            if (c==CY)
            {
                res.bloc[i][j]=image.pixels[y*image.width+x].Y;
            }else if (c==Cb)
            {
                 res.bloc[i][j]=image.pixels[y*image.width+x].Cb;
            }else if (c==Cr)
            {
                 res.bloc[i][j]=image.pixels[y*image.width+x].Cr;
            }
        

        }
        
    }
    

    return res;
}

