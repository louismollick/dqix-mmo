#include <globaldefs.h>

// USA: GetChest_020177a8
extern "C" ARM void* GetChest_020177a8(unsigned char* zone, int index) {
#if defined(jpn)
    if (index < 0 || zone[0x497] <= index) {
#else
    if (index < 0 || zone[0x477] <= index) {
#endif
        return NULL;
    }
#if defined(jpn)
    return *(unsigned char**)(zone + 0x49c) + index * 0x24;
#else
    return *(unsigned char**)(zone + 0x47c) + index * 0x24;
#endif
}
