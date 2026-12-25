#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void func_02042764(const char*, char*, int);
extern char gUnknownTreasureMapInfoText_020ef6ca;

// USA: SetTreasureMapInfoDiscoveredBy_020264e4
extern "C" ARM void SetTreasureMapInfoDiscoveredBy_020264e4(char* display, char* discoveredBy) {
#if defined(jpn)
    if (discoveredBy != NULL && *discoveredBy != 0) {
        strcpy(display + 0x688, discoveredBy);
    } else {
        strcpy(display + 0x688, &gUnknownTreasureMapInfoText_020ef6ca);
    }
#else
    if (discoveredBy != NULL && *discoveredBy != 0) {
        func_02042764(discoveredBy, display + 0x6f4, 1);
    } else {
        strcpy(display + 0x6f4, &gUnknownTreasureMapInfoText_020ef6ca);
    }
#endif
}
