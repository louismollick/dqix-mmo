#include <globaldefs.h>

// USA: CountSetBits_020d1ae4
extern "C" ARM int CountSetBits_020d1ae4(unsigned int bits) {
    bits = bits - ((bits >> 1) & 0x55555555);
    bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
    bits = (bits + (bits >> 4)) & 0x0f0f0f0f;
    bits = bits + (bits >> 8);
    bits = bits + (bits >> 16);
    return bits & 0xff;
}
