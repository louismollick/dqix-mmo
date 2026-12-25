#include <globaldefs.h>

// USA: RequestBMDJEntryVisibilityRestore_02017d68
extern "C" ARM void RequestBMDJEntryVisibilityRestore_02017d68(void* zone) {
    unsigned char* zoneBytes = (unsigned char*)zone;
    *(unsigned char*)(zoneBytes + 0x281d) = 1;
    *(unsigned char*)(zoneBytes + 0x281e) = 1;
}
