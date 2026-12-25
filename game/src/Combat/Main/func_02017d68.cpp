#include <globaldefs.h>

// USA: RequestBMDJEntryVisibilityRestore_02017d68
extern "C" ARM void RequestBMDJEntryVisibilityRestore_02017d68(void* zone) {
    unsigned char* zoneBytes = (unsigned char*)zone;
#if defined(jpn)
    *(unsigned char*)(zoneBytes + 0x285d) = 1;
#else
    *(unsigned char*)(zoneBytes + 0x281d) = 1;
#endif
#if defined(jpn)
    *(unsigned char*)(zoneBytes + 0x285e) = 1;
#else
    *(unsigned char*)(zoneBytes + 0x281e) = 1;
#endif
}
