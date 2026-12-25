#include <globaldefs.h>

static const double huge = 1.0e300;

// USA: RoundDownDouble_02008f5c
extern "C" ARM double RoundDownDouble_02008f5c(double value) {
    int highWord, lowWord, exponent;
    unsigned int fractionMask, carriedLowWord;
    highWord = ((int*)&value)[1];
    lowWord = ((int*)&value)[0];
    exponent = ((highWord >> 20) & 0x7ff) - 0x3ff;
    if (exponent < 20) {
        if (exponent < 0) {
            if (huge + value > 0.0) {
                if (highWord >= 0) {
                    highWord = lowWord = 0;
                } else if (((highWord & 0x7fffffff) | lowWord) != 0) {
                    highWord = 0xbff00000;
                    lowWord = 0;
                }
            }
        } else {
            fractionMask = (0x000fffff) >> exponent;
            if (((highWord & fractionMask) | lowWord) == 0) {
                return value;
            }
            if (huge + value > 0.0) {
                if (highWord < 0) {
                    highWord += (0x00100000) >> exponent;
                }
                highWord &= (~fractionMask);
                lowWord = 0;
            }
        }
    } else if (exponent > 51) {
        if (exponent == 0x400) {
            return value + value;
        } else {
            return value;
        }
    } else {
        fractionMask = ((unsigned int)(0xffffffff)) >> (exponent - 20);
        if ((lowWord & fractionMask) == 0) {
            return value;
        }
        if (huge + value > 0.0) {
            if (highWord < 0) {
                if (exponent == 20) {
                    highWord += 1;
                } else {
                    carriedLowWord = lowWord + (1 << (52 - exponent));
                    if (carriedLowWord < lowWord) {
                        highWord += 1;
                    }
                    lowWord = carriedLowWord;
                }
            }
            lowWord &= (~fractionMask);
        }
    }
    ((int*)&value)[1] = highWord;
    ((int*)&value)[0] = lowWord;
    return value;
}
