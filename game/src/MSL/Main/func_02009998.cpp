#include <globaldefs.h>

#if defined(jpn)
#define data_020ef02c data_020eef8c
#endif

union Struct_020026b4 {
    struct {
        unsigned char isNegative_0_;
        char unknown_1_;
        short exponent_2_;
        unsigned char unknown_4_;
        unsigned char digits_5_[32];
    };
    unsigned short unknown_0_[19];
};

extern "C" void func_020098fc(Struct_020026b4* arg0, const char* arg1, short arg2);
extern "C" void func_02009778(Struct_020026b4* arg0, const Struct_020026b4* arg1, const Struct_020026b4* arg2);

extern const char gTwoToMinus64Digits_020eef74[];
extern const char gTwoToMinus53Digits_020eefa4[];
extern const char gTwoToMinus32Digits_020eefcc[];
extern const char gTwoToMinus16Digits_020eefe4[];
extern const char gTwoToMinus8Digits_020eeff4[];
extern const char gTwoToMinus7Digits_020eeffc[];
extern const char gTwoToMinus6Digits_020ef004[];
extern const char gTwoToMinus5Digits_020ef00c[];
extern const char gTwoToMinus4Digits_020ef014[];
extern const char gTwoToMinus3Digits_020ef018[];
extern const char gTwoToMinus2Digits_020ef01c[];
extern const char data_020ef020[];
extern const char data_020ef024[];
extern const char data_020ef028[];
extern const char data_020ef02c[];
extern const char data_020ef030[];
extern const char gTwoTo4Digits_020ef034[];
extern const char gTwoTo5Digits_020ef038[];
extern const char gTwoTo6Digits_020ef03c[];
extern const char gTwoTo7Digits_020ef040[];
extern const char gTwoTo8Digits_020ef044[];

// USA: ConvertPowerOfTwoToDecimal_02009998
extern "C" ARM void ConvertPowerOfTwoToDecimal_02009998(Struct_020026b4* decimal, long binaryExponent) {
    switch (binaryExponent) {
        case -64:
            func_020098fc(decimal, gTwoToMinus64Digits_020eef74, -20);
            return;
        case -53:
            func_020098fc(decimal, gTwoToMinus53Digits_020eefa4, -16);
            return;
        case -32:
            func_020098fc(decimal, gTwoToMinus32Digits_020eefcc, -10);
            return;
        case -16:
            func_020098fc(decimal, gTwoToMinus16Digits_020eefe4, -5);
            return;
        case -8:
            func_020098fc(decimal, gTwoToMinus8Digits_020eeff4, -3);
            return;
        case -7:
            func_020098fc(decimal, gTwoToMinus7Digits_020eeffc, -3);
            return;
        case -6:
            func_020098fc(decimal, gTwoToMinus6Digits_020ef004, -2);
            return;
        case -5:
            func_020098fc(decimal, gTwoToMinus5Digits_020ef00c, -2);
            return;
        case -4:
            func_020098fc(decimal, gTwoToMinus4Digits_020ef014, -2);
            return;
        case -3:
            func_020098fc(decimal, gTwoToMinus3Digits_020ef018, -1);
            return;
        case -2:
            func_020098fc(decimal, gTwoToMinus2Digits_020ef01c, -1);
            return;
        case -1:
            func_020098fc(decimal, data_020ef020, -1);
            return;
        case 0:
            func_020098fc(decimal, data_020ef024, 0);
            return;
        case 1:
            func_020098fc(decimal, data_020ef028, 0);
            return;
        case 2:
            func_020098fc(decimal, data_020ef02c, 0);
            return;
        case 3:
            func_020098fc(decimal, data_020ef030, 0);
            return;
        case 4:
            func_020098fc(decimal, gTwoTo4Digits_020ef034, 1);
            return;
        case 5:
            func_020098fc(decimal, gTwoTo5Digits_020ef038, 1);
            return;
        case 6:
            func_020098fc(decimal, gTwoTo6Digits_020ef03c, 1);
            return;
        case 7:
            func_020098fc(decimal, gTwoTo7Digits_020ef040, 2);
            return;
        case 8:
            func_020098fc(decimal, gTwoTo8Digits_020ef044, 2);
            return;
    }

    {
        Struct_020026b4 factorDecimal, squaredDecimal;

        ConvertPowerOfTwoToDecimal_02009998(&factorDecimal, ((long)((0x80000000UL & binaryExponent) >> 31) + binaryExponent) >> 1);
        func_02009778(decimal, &factorDecimal, &factorDecimal);

        if (binaryExponent & 1) {
            squaredDecimal = *decimal;

            if (binaryExponent > 0) {
                func_020098fc(&factorDecimal, data_020ef028, 0);
            } else {
                func_020098fc(&factorDecimal, data_020ef020, -1);
            }

            func_02009778(decimal, &squaredDecimal, &factorDecimal);
        }
    }
}
