#include <globaldefs.h>

// USA: CanBeParalysed_0208824c
extern "C" ARM int CanBeParalysed_0208824c(unsigned char* stats) {
    int statusFlags = *(int*)(stats + 0x14);
    if (statusFlags & 1) {
        return 0;
    }
    return (statusFlags & 0x1000000) == 0;
}
