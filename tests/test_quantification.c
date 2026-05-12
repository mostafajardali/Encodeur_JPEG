#include "unity.h"
#include "../src/quantificateur.h"
#include "../include/qtables.h"

void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

void qt(int16_t zigzag[64],int16_t actual[64]){
     
   
        for (int i = 0; i < 64; i++)
        {
           actual[i] = (int16_t)round((double)zigzag[i] / (double)quantification_table_Y[i]);
            //printf("%d   ",actual[i]);
        }

        
        
}
void test_quantification(void){



    int16_t input[64] = {
            0, 1, 8, 16, 9, 2, 3, 10,
            17, 24, 32, 25, 18, 11, 4, 5,
            12, 19, 26, 33, 40, 48, 41, 34,
            27, 20, 13, 6, 7, 14, 21, 28,
            35, 42, 49, 56, 57, 50, 43, 36,
            29, 22, 15, 23, 30, 37, 44, 51,
            58, 59, 52, 45, 38, 31, 39, 46,
            53, 60, 61, 54, 47, 55, 62, 63
        };

    int16_t expected[64] = {
    0, 0, 3, 3, 1, 0, 0, 1,
    4, 6, 8, 4, 2, 1, 0, 0,
    3, 5, 5, 5, 3, 3, 2, 2,
    7, 4, 2, 1, 0, 1, 1, 1,
    7, 6, 4, 3, 3, 2, 1, 2,
    4, 2, 1, 1, 1, 1, 1, 2,
    4, 3, 2, 2, 1, 1, 1, 2,
    2, 2, 2, 2, 1, 2, 2, 2
};

    int16_t actual[64];

    qt(input, actual); 

    TEST_ASSERT_EQUAL_INT16_ARRAY(expected, actual, 64);
}


int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_quantification);
    return UNITY_END();
}
