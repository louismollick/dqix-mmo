#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void func_02042764(const char*, char*, int);
extern char gUnknownTreasureMapInfoText_020ef6ca;

// USA: SetTreasureMapInfoClearedBy_02026528
extern "C" ARM void SetTreasureMapInfoClearedBy_02026528(char* display, char* clearedBy) {
    if (clearedBy != NULL && *clearedBy != 0) {
        func_02042764(clearedBy, display + 0x724, 1);
    } else {
        strcpy(display + 0x724, &gUnknownTreasureMapInfoText_020ef6ca);
    }
}
