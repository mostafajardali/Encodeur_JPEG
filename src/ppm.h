#ifndef _PPM_H_
#define _PPM_H_

#include <stdint.h>



typedef struct 
{
    uint8_t R;
    uint8_t G;
    uint8_t B;
}RGB;

typedef struct 
{
    double Y;
    double Cb;
    double Cr;
}YCbCr;

typedef struct {
    int width;
    int height;
    YCbCr *pixels;
} ImageYCbCr;

ImageYCbCr transformation(char* image, int *p6);


#endif 