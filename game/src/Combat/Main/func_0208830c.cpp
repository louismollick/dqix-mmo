#include <globaldefs.h>

// USA: CanBePutToSleep_0208830c
extern "C" ARM int CanBePutToSleep_0208830c(unsigned char* stats) {
    int statusFlags = *(int*)(stats + 0x14);
    if (statusFlags & 1) {
        return 0;
    }
    if (statusFlags & 8) {
        return 0;
    }
    return (statusFlags & 0x1000000) == 0;
}
