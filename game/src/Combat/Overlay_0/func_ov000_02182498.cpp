#include <globaldefs.h>

// USA: HideChainDisplay_ov000_02182498
extern "C" ARM void HideChainDisplay_ov000_02182498(void* chainDisplay, int isDelayed) {
    unsigned char* chainDisplayBytes = (unsigned char*)chainDisplay;
    if (isDelayed != 0) {
        if (chainDisplayBytes[0x6e8] != 0) {
            chainDisplayBytes = chainDisplayBytes + 0x600;
            if (*(short*)(chainDisplayBytes + 0xec) == 0) {
                *(short*)(chainDisplayBytes + 0xec) = *(short*)(chainDisplayBytes + 0xea) + 5;
            }
        }
    } else {
        chainDisplayBytes[0x6e8] = 0;
        chainDisplayBytes[0x6e9] = 0;
    }
}
