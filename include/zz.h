#ifndef _ZZ_H_
#define _ZZ_H_

#include <stdint.h>

// Un prototype pour une ZZ qui travaille en place
// A jeter selon vos besoins/choix
void zz(uint8_t *block) {
    uint8_t tmp[64];

    const uint8_t pos[64] = {
        0,  1,  8, 16,  9,  2,  3, 10,
        17, 24, 32, 25, 18, 11,  4,  5,
        12, 19, 26, 33, 40, 48, 41, 34,
        27, 20, 13,  6,  7, 14, 21, 28,
        35, 42, 49, 56, 57, 50, 43, 36,
        29, 22, 15, 23, 30, 37, 44, 51,
        58, 59, 52, 45, 38, 31, 39, 46,
        53, 60, 61, 54, 47, 55, 62, 63
    };

    for (int i = 0; i < 64; i++) {
        tmp[i] = block[pos[i]];
    }

    for (int i = 0; i < 64; i++) {
        block[i] = tmp[i];
    }
}

#endif /* _ZZ_H_ */
