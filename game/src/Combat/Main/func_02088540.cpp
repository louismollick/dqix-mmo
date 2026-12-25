#include <globaldefs.h>

// USA: CanBeEnvenomated_02088540
extern "C" ARM int CanBeEnvenomated_02088540(unsigned char* stats) {
    int statusFlags = *(int*)(stats + 0x14);
    if (statusFlags & 1) {
        return 0;
    }
    return (statusFlags & 0x1000000) == 0;
}
