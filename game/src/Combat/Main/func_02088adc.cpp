#include <globaldefs.h>

// USA: SetMistMe_02088adc
extern "C" ARM void SetMistMe_02088adc(unsigned char* stats) {
    unsigned int* statusFlags = (unsigned int*)(stats + 0x14);
    *statusFlags = (*statusFlags | 0x200000) & ~0x100000;
}
