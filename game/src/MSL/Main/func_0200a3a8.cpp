#include <globaldefs.h>

union Struct_020026b4 {
    struct {
        char isNegative_0_;
        char unknown_1_;
        short exponent_2_;
        unsigned char unknown_4_;
        unsigned char digits_5_[32];
    };
    unsigned short unknown_0_[19];
};

extern "C" double func_02008da4(double arg0, double arg1);
extern "C" double MultiplyByPowerOfTwo_020091d8(double value, int powerOfTwo);
extern "C" double func_020095a4(double arg0, double arg1);
extern "C" void func_020098fc(Struct_020026b4* arg0, const char* arg1, short arg2);
extern "C" int func_02009d1c(const Struct_020026b4* arg0, const Struct_020026b4* arg1);
extern "C" int func_02009dfc(const Struct_020026b4* arg0, const Struct_020026b4* arg1);
extern "C" void func_02009edc(Struct_020026b4* arg0, const Struct_020026b4* arg1, const Struct_020026b4* arg2);
extern "C" void ConvertDoubleToDecimal_0200a180(Struct_020026b4* decimal, double value);
extern "C" int func_0200aa74(double arg0);

extern float data_020eecc4;
extern double data_020eef34[];
extern const char gDoubleOverflowDigits_020ef048[];

// USA: ConvertDecimalToDouble_0200a3a8
extern "C" ARM double ConvertDecimalToDouble_0200a3a8(const Struct_020026b4* decimal) {
    if (decimal->unknown_4_ <= 0) {
        return func_02008da4(0.0, decimal->isNegative_0_ == 0 ? 1.0 : -1.0);
    }

    switch (decimal->digits_5_[0]) {
        case '0':
            return func_02008da4(0.0, decimal->isNegative_0_ == 0 ? 1.0 : -1.0);
        case 'I':
            return func_02008da4(data_020eecc4, decimal->isNegative_0_ == 0 ? 1.0 : -1.0);
        case 'N': {
            double notANumber;
            unsigned long long* notANumberBits = (unsigned long long*)&notANumber;

            *notANumberBits = 0x7FF0000000000000ULL;
            if (decimal->isNegative_0_) {
                *notANumberBits |= 0x8000000000000000ULL;
            }
            *notANumberBits |= 0x0008000000000000ULL;
            return notANumber;
        }
    }

    {
        Struct_020026b4 digitDecimal = *decimal;
        unsigned char* digitCursor = digitDecimal.digits_5_;
        unsigned char* digitsEnd = digitCursor + digitDecimal.unknown_4_;
        double result;
        int remainingExponent;

        for (; digitCursor < digitsEnd; ++digitCursor) {
            *digitCursor -= '0';
        }

        digitDecimal.exponent_2_ += digitDecimal.unknown_4_ - 1;
        remainingExponent = digitDecimal.exponent_2_;

        {
            Struct_020026b4 overflowDecimal;
            func_020098fc(&overflowDecimal, gDoubleOverflowDigits_020ef048, 308);
            if (func_02009dfc(&overflowDecimal, &digitDecimal)) {
                return func_02008da4(data_020eecc4, decimal->isNegative_0_ == 0 ? 1.0 : -1.0);
            }
        }

        digitCursor = digitDecimal.digits_5_;
        result = *digitCursor++;

        while (digitCursor < digitsEnd) {
            unsigned long digitGroup = 0;
            int i;
            double shiftedResult, nextResult;
            int groupLength = (digitsEnd - digitCursor) % 8;

            if (groupLength == 0) {
                groupLength = 8;
            }

            for (i = 0; i < groupLength; ++i, ++digitCursor) {
                digitGroup = digitGroup * 10 + *digitCursor;
            }

            shiftedResult = result * data_020eef34[groupLength - 1];
            nextResult = shiftedResult + digitGroup;
            if (digitGroup != 0 && shiftedResult == nextResult) {
                break;
            }
            result = nextResult;
            remainingExponent -= groupLength;
        }

        if (remainingExponent < 0) {
            result /= func_020095a4(5.0, -remainingExponent);
        } else {
            result *= func_020095a4(5.0, remainingExponent);
        }

        result = MultiplyByPowerOfTwo_020091d8(result, remainingExponent);

        if (func_0200aa74(result) == 2) {
            result = 1.7976931348623157e+308;
        }

        {
            Struct_020026b4 resultDecimal, neighborDecimal, resultDifference, neighborDifference;
            double neighbor;
            unsigned long long* neighborBits = (unsigned long long*)&neighbor;
            int isResultTooSmall = 0;

            ConvertDoubleToDecimal_0200a180(&resultDecimal, result);

            if (func_02009d1c(&resultDecimal, &digitDecimal)) {
                goto done;
            }

            if (func_02009dfc(&resultDecimal, &digitDecimal)) {
                isResultTooSmall = 1;
            }

            neighbor = result;

            while (1) {
                if (isResultTooSmall) {
                    ++*neighborBits;
                    if (func_0200aa74(neighbor) == 2) {
                        goto done;
                    }
                } else {
                    --*neighborBits;
                }

                ConvertDoubleToDecimal_0200a180(&neighborDecimal, neighbor);

                if (isResultTooSmall && !func_02009dfc(&neighborDecimal, &digitDecimal)) {
                    break;
                } else if (!isResultTooSmall && !func_02009dfc(&digitDecimal, &neighborDecimal)) {
                    resultDifference = resultDecimal;
                    resultDecimal = neighborDecimal;
                    neighborDecimal = resultDifference;
                    {
                        double previousResult = result;
                        result = neighbor;
                        neighbor = previousResult;
                    }
                    break;
                }

                resultDecimal = neighborDecimal;
                result = neighbor;
            }

            func_02009edc(&resultDifference, &digitDecimal, &resultDecimal);
            func_02009edc(&neighborDifference, &neighborDecimal, &digitDecimal);

            if (func_02009d1c(&resultDifference, &neighborDifference)) {
                if (*(unsigned long long*)&result & 1) {
                    result = neighbor;
                }
            } else if (!func_02009dfc(&resultDifference, &neighborDifference)) {
                result = neighbor;
            }
        }

    done:
        if (digitDecimal.isNegative_0_) {
            result = -result;
        }

        return result;
    }
}
