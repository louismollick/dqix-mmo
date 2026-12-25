#include <globaldefs.h>

struct Struct_0200961c {
    char unknown_0_[2];
    short exponent_2_;
};

// USA: RoundUpDecimalDigits_0200961c
extern "C" ARM void RoundUpDecimalDigits_0200961c(struct Struct_0200961c* decimal, int digitCount) {
    unsigned char* digits = (unsigned char*)decimal + 5;
    unsigned char* currentDigit = digits + digitCount - 1;
    for (;;) {
        unsigned char digitValue = *currentDigit;
        if (digitValue < 9) {
            *currentDigit = digitValue + 1;
            return;
        }
        if (currentDigit == digits) {
            *currentDigit = 1;
            decimal->exponent_2_ = decimal->exponent_2_ + 1;
            return;
        }
        *currentDigit-- = 0;
    }
}
