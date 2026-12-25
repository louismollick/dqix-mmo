#include <globaldefs.h>
#include "std_library_functions.h"

extern char data_020ef6d0;

struct Struct_0202656c;

// USA: SetTreasureMapInfoMinTurns_0202656c
extern "C" ARM void SetTreasureMapInfoMinTurns_0202656c(struct Struct_0202656c* display, int minTurns) {
    enum { Enum_0202656c_1894 = 0x766, Enum_0202656c_1772 = 0x6ec };
    unsigned char* displayBytes = (unsigned char*)display;
    *(unsigned short*)(displayBytes + Enum_0202656c_1894) = minTurns;
    if (*(unsigned short*)(displayBytes + Enum_0202656c_1894) == 0) return;
    if (*(unsigned short*)(displayBytes + Enum_0202656c_1894) >= 1000) return;
    sprintf((char*)(displayBytes + Enum_0202656c_1772), &data_020ef6d0, minTurns);
}
