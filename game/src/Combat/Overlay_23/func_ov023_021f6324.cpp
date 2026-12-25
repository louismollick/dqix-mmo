#include <globaldefs.h>

extern "C" unsigned long long _ull_mod(unsigned long long arg0, unsigned long long arg1);

// USA: ComputeDownloadCheckRemainder_ov023_021f6324
extern "C" ARM unsigned long long ComputeDownloadCheckRemainder_ov023_021f6324(int downloadSize, unsigned char* downloadBytes) {
    unsigned long long remainder = 0;
    while (downloadSize-- > 0) {
        unsigned char nextByte = *downloadBytes++;
        remainder = (remainder << 8) + nextByte;
        remainder = _ull_mod(remainder, 0xc2a030d4ULL);
    }
    return remainder;
}
