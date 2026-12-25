#include <globaldefs.h>

extern "C" int func_0200aa74(double arg0);
extern "C" double func_02008da4(double arg0, double arg1);

static const double two54 = 1.80143985094819840000e+16;
static const double twom54 = 5.55111512312578270212e-17;
static const double big = 1.0e+300;
static const double tiny = 1.0e-300;

// USA: MultiplyByPowerOfTwo_020091d8
extern "C" ARM double MultiplyByPowerOfTwo_020091d8(double value, int powerOfTwo) {
    int exponentBits, highWord, lowWord;
    if (!(func_0200aa74(value) > 2) || value == 0.0) {
        return value;
    }

    highWord = ((int*)&value)[1];
    lowWord = ((int*)&value)[0];
    exponentBits = (highWord & 0x7ff00000) >> 20;
    if (exponentBits == 0) {
        if ((lowWord | (highWord & 0x7fffffff)) == 0) {
            return value;
        }
        value *= two54;
        highWord = ((int*)&value)[1];
        exponentBits = ((highWord & 0x7ff00000) >> 20) - 54;
        if (powerOfTwo < -50000) {
            return tiny * value;
        }
    }
    if (exponentBits == 0x7ff) {
        return value + value;
    }
    exponentBits = exponentBits + powerOfTwo;
    if (exponentBits > 0x7fe) {
        return big * func_02008da4(big, value);
    }
    if (exponentBits > 0) {
        ((int*)&value)[1] = (highWord & 0x800fffff) | (exponentBits << 20);
        return value;
    }
    if (exponentBits <= -54) {
        if (powerOfTwo > 50000) {
            return big * func_02008da4(big, value);
        } else {
            return tiny * func_02008da4(tiny, value);
        }
    }
    exponentBits += 54;
    ((int*)&value)[1] = (highWord & 0x800fffff) | (exponentBits << 20);
    return value * twom54;
}
