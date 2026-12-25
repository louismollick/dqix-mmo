#include <globaldefs.h>

// USA: CountSetBits64_0200a9cc
extern "C" ARM unsigned char CountSetBits64_0200a9cc(unsigned long long value) {
    value = value - ((value >> 1) & 0x5555555555555555ULL);
    value = (value & 0x3333333333333333ULL) + ((value >> 2) & 0x3333333333333333ULL);
    value = (value + (value >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    value = value + (value >> 8);
    value = value + (value >> 16);
    value = value + (value >> 32);
    return (unsigned char)value;
}
