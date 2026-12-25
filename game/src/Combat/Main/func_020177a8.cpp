#include <globaldefs.h>

// USA: GetChest_020177a8
extern "C" ARM void* GetChest_020177a8(unsigned char* zone, int index) {
    if (index < 0 || zone[0x477] <= index) {
        return NULL;
    }
    return *(unsigned char**)(zone + 0x47c) + index * 0x24;
}
