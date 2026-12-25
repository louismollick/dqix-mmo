#include <globaldefs.h>

#if defined(jpn)
#define func_0200b454 func_0200b318
#endif

extern "C" ARM double func_0200b454(double arg0);
extern "C" ARM double GetAbsoluteValue_02008f3c(double value);
extern "C" ARM double func_0200aae4(double arg0, int arg1);

extern const double gPowerReductionCenters_020e6acc[];
extern const double gPowerCenterLog2HighParts_020e6abc[];
extern const double gPowerCenterLog2LowParts_020e6adc[];
extern float gNotANumber_020eecc8;
extern int gErrorNumber_020f3390;

static const double zero = 0.0, one = 1.0, two = 2.0, two53 = 9007199254740992.0,
                    big = 1.0e300, tiny = 1.0e-300,
                    L1 = 5.99999999999994648725e-01,
                    L2 = 4.28571428578550184252e-01,
                    L3 = 3.33333329818377432918e-01,
                    L4 = 2.72728123808534006489e-01,
                    L5 = 2.30660745775561754067e-01,
                    L6 = 2.06975017800338417784e-01,
                    P1 = 1.66666666666666019037e-01,
                    P2 = -2.77777777770155933842e-03,
                    P3 = 6.61375632143793436117e-05,
                    P4 = -1.65339022054652515390e-06,
                    P5 = 4.13813679705723846039e-08,
                    lg2 = 6.93147180559945286227e-01,
                    lg2_h = 6.93147182464599609375e-01,
                    lg2_l = -1.90465429995776804525e-09,
                    ovt = 8.0085662595372944372e-0017,
                    cp = 9.61796693925975554329e-01,
                    cp_h = 9.61796700954437255859e-01,
                    cp_l = -7.02846165095275826516e-09,
                    ivln2 = 1.44269504088896338700e+00,
                    ivln2_h = 1.44269502162933349609e+00,
                    ivln2_l = 1.92596299112661746887e-08;

// USA: ComputePower_02005ea0
extern "C" ARM double ComputePower_02005ea0(double base, double exponent) {
    double result, baseMagnitude, mantissaLog2High, mantissaLog2Low, productHigh, productLow;
    double exponentHighPart, var7, baseLog2Low, correction, var10, var11, var12, var13, var14;
    int var15, var16, var17, exponentParity, binaryExponent;
    int baseHighWord, exponentHighWord, baseMagnitudeHighWord, exponentMagnitudeHighWord;
    unsigned int baseLowWord, exponentLowWord;

    baseHighWord = ((int*)&base)[1];
    baseLowWord = ((int*)&base)[0];
    exponentHighWord = ((int*)&exponent)[1];
    exponentLowWord = ((int*)&exponent)[0];
    baseMagnitudeHighWord = baseHighWord & 0x7fffffff;
    exponentMagnitudeHighWord = exponentHighWord & 0x7fffffff;

    if ((exponentMagnitudeHighWord | exponentLowWord) == 0) {
        return one;
    }

    if (baseMagnitudeHighWord > 0x7ff00000 || ((baseMagnitudeHighWord == 0x7ff00000) && (baseLowWord != 0)) || exponentMagnitudeHighWord > 0x7ff00000 ||
        ((exponentMagnitudeHighWord == 0x7ff00000) && (exponentLowWord != 0))) {
        return base + exponent;
    }

    exponentParity = 0;
    if (baseHighWord < 0) {
        if (exponentMagnitudeHighWord >= 0x43400000) {
            exponentParity = 2;
        } else if (exponentMagnitudeHighWord >= 0x3ff00000) {
            var17 = (exponentMagnitudeHighWord >> 20) - 0x3ff;
            if (var17 > 20) {
                var16 = exponentLowWord >> (52 - var17);
                if ((var16 << (52 - var17)) == exponentLowWord) {
                    exponentParity = 2 - (var16 & 1);
                }
            } else if (exponentLowWord == 0) {
                var16 = exponentMagnitudeHighWord >> (20 - var17);
                if ((var16 << (20 - var17)) == exponentMagnitudeHighWord) {
                    exponentParity = 2 - (var16 & 1);
                }
            }
        }
    }

    if (exponentLowWord == 0) {
        if (exponentMagnitudeHighWord == 0x7ff00000) {
            if (((baseMagnitudeHighWord - 0x3ff00000) | baseLowWord) == 0) {
                return exponent - exponent;
            } else if (baseMagnitudeHighWord >= 0x3ff00000) {
                return (exponentHighWord >= 0) ? exponent : zero;
            } else {
                return (exponentHighWord < 0) ? -exponent : zero;
            }
        }
        if (exponentMagnitudeHighWord == 0x3ff00000) {
            if (exponentHighWord < 0) {
                return one / base;
            } else {
                return base;
            }
        }
        if (exponentHighWord == 0x40000000) {
            return base * base;
        }
        if (exponentHighWord == 0x3fe00000) {
            if (baseHighWord >= 0) {
                return func_0200b454(base);
            }
        }
    }

    baseMagnitude = GetAbsoluteValue_02008f3c(base);
    if (baseLowWord == 0) {
        if (baseMagnitudeHighWord == 0x7ff00000 || baseMagnitudeHighWord == 0 || baseMagnitudeHighWord == 0x3ff00000) {
            result = baseMagnitude;
            if (exponentHighWord < 0) {
                result = one / result;
            }
            if (baseHighWord < 0) {
                if (((baseMagnitudeHighWord - 0x3ff00000) | exponentParity) == 0) {
                    result = (result - result) / (result - result);
                } else if (exponentParity == 1) {
                    result = -result;
                }
            }
            return result;
        }
    }

    if ((((baseHighWord >> 31) + 1) | exponentParity) == 0) {
        gErrorNumber_020f3390 = 33;
        return gNotANumber_020eecc8;
    }

    if (exponentMagnitudeHighWord > 0x41e00000) {
        if (exponentMagnitudeHighWord > 0x43f00000) {
            if (baseMagnitudeHighWord <= 0x3fefffff) {
                return (exponentHighWord < 0) ? big * big : tiny * tiny;
            }
            if (baseMagnitudeHighWord >= 0x3ff00000) {
                return (exponentHighWord > 0) ? big * big : tiny * tiny;
            }
        }
        if (baseMagnitudeHighWord < 0x3fefffff) {
            return (exponentHighWord < 0) ? big * big : tiny * tiny;
        }
        if (baseMagnitudeHighWord > 0x3ff00000) {
            return (exponentHighWord > 0) ? big * big : tiny * tiny;
        }
        var11 = base - 1;
        var14 = (var11 * var11) * (0.5 - var11 * (0.3333333333333333333333 - var11 * 0.25));
        var12 = ivln2_h * var11;
        var13 = var11 * ivln2_l - var14 * ivln2;
        var7 = var12 + var13;
        ((int*)&var7)[0] = 0;
        baseLog2Low = var13 - (var7 - var12);
    } else {
        double ratioSquared, ratioHigh, ratioLow, sumHigh, sumLow;
        binaryExponent = 0;
        if (baseMagnitudeHighWord < 0x00100000) {
            baseMagnitude *= two53;
            binaryExponent -= 53;
            baseMagnitudeHighWord = ((int*)&baseMagnitude)[1];
        }
        binaryExponent += ((baseMagnitudeHighWord) >> 20) - 0x3ff;
        var16 = baseMagnitudeHighWord & 0x000fffff;
        baseMagnitudeHighWord = var16 | 0x3ff00000;
        if (var16 <= 0x3988e) {
            var17 = 0;
        } else if (var16 < 0xbb67a) {
            var17 = 1;
        } else {
            var17 = 0;
            binaryExponent += 1;
            baseMagnitudeHighWord -= 0x00100000;
        }
        ((int*)&baseMagnitude)[1] = baseMagnitudeHighWord;

        var12 = baseMagnitude - gPowerReductionCenters_020e6acc[var17];
        var13 = one / (baseMagnitude + gPowerReductionCenters_020e6acc[var17]);
        var10 = var12 * var13;
        ratioHigh = var10;
        ((int*)&ratioHigh)[0] = 0;
        sumHigh = zero;
        ((int*)&sumHigh)[1] = ((baseMagnitudeHighWord >> 1) | 0x20000000) + 0x00080000 + (var17 << 18);
        sumLow = baseMagnitude - (sumHigh - gPowerReductionCenters_020e6acc[var17]);
        ratioLow = var13 * ((var12 - ratioHigh * sumHigh) - ratioHigh * sumLow);
        ratioSquared = var10 * var10;
        correction = ratioSquared * ratioSquared * (L1 + ratioSquared * (L2 + ratioSquared * (L3 + ratioSquared * (L4 + ratioSquared * (L5 + ratioSquared * L6)))));
        correction += ratioLow * (ratioHigh + var10);
        ratioSquared = ratioHigh * ratioHigh;
        sumHigh = 3.0 + ratioSquared + correction;
        ((int*)&sumHigh)[0] = 0;
        sumLow = correction - ((sumHigh - 3.0) - ratioSquared);
        var12 = ratioHigh * sumHigh;
        var13 = ratioLow * sumHigh + sumLow * var10;
        productHigh = var12 + var13;
        ((int*)&productHigh)[0] = 0;
        productLow = var13 - (productHigh - var12);
        mantissaLog2High = cp_h * productHigh;
        mantissaLog2Low = cp_l * productHigh + productLow * cp + gPowerCenterLog2LowParts_020e6adc[var17];
        var11 = (double)binaryExponent;
        var7 = (((mantissaLog2High + mantissaLog2Low) + gPowerCenterLog2HighParts_020e6abc[var17]) + var11);
        ((int*)&var7)[0] = 0;
        baseLog2Low = mantissaLog2Low - (((var7 - var11) - gPowerCenterLog2HighParts_020e6abc[var17]) - mantissaLog2High);
    }

    var10 = one;
    if ((((baseHighWord >> 31) + 1) | (exponentParity - 1)) == 0) {
        var10 = -one;
    }

    exponentHighPart = exponent;
    ((int*)&exponentHighPart)[0] = 0;
    productLow = (exponent - exponentHighPart) * var7 + exponent * baseLog2Low;
    productHigh = exponentHighPart * var7;
    result = productLow + productHigh;
    var16 = ((int*)&result)[1];
    var15 = ((int*)&result)[0];
    if (var16 >= 0x40900000) {
        if (((var16 - 0x40900000) | var15) != 0) {
            return var10 * big * big;
        } else {
            if (productLow + ovt > result - productHigh) {
                return var10 * big * big;
            }
        }
    } else if ((var16 & 0x7fffffff) >= 0x4090cc00) {
        if (((var16 - 0xc090cc00) | var15) != 0) {
            return var10 * tiny * tiny;
        } else {
            if (productLow <= result - productHigh) {
                return var10 * tiny * tiny;
            }
        }
    }

    var15 = var16 & 0x7fffffff;
    var17 = (var15 >> 20) - 0x3ff;
    binaryExponent = 0;
    if (var15 > 0x3fe00000) {
        binaryExponent = var16 + (0x00100000 >> (var17 + 1));
        var17 = ((binaryExponent & 0x7fffffff) >> 20) - 0x3ff;
        var11 = zero;
        ((int*)&var11)[1] = (binaryExponent & ~(0x000fffff >> var17));
        binaryExponent = ((binaryExponent & 0x000fffff) | 0x00100000) >> (20 - var17);
        if (var16 < 0) {
            binaryExponent = -binaryExponent;
        }
        productHigh -= var11;
    }
    var11 = productLow + productHigh;
    ((int*)&var11)[0] = 0;
    var12 = var11 * lg2_h;
    var13 = (productLow - (var11 - productHigh)) * lg2 + var11 * lg2_l;
    result = var12 + var13;
    var14 = var13 - (result - var12);
    var11 = result * result;
    var7 = result - var11 * (P1 + var11 * (P2 + var11 * (P3 + var11 * (P4 + var11 * P5))));
    correction = (result * var7) / (var7 - two) - (var14 + result * var14);
    result = one - (correction - result);
    var16 = ((int*)&result)[1];
    var16 += (binaryExponent << 20);
    if ((var16 >> 20) <= 0) {
        result = func_0200aae4(result, binaryExponent);
    } else {
        ((int*)&result)[1] += (binaryExponent << 20);
    }
    return var10 * result;
}
