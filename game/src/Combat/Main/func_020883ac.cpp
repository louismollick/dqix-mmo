#include <globaldefs.h>

// USA: CanBeConfused_020883ac
extern "C" ARM int CanBeConfused_020883ac(unsigned char* stats) {
    int statusFlags = *(int*)(stats + 0x14);
    if (statusFlags & 1) {
        return 0;
    }
    return (statusFlags & 0x1000000) == 0;
}
