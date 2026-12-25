#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define data_020ef6d0 data_020ef5c0
#endif
extern char data_020ef6d0;

struct Struct_0202656c;

// USA: SetTreasureMapInfoMinTurns_0202656c
extern "C" ARM void SetTreasureMapInfoMinTurns_0202656c(struct Struct_0202656c* display, int minTurns) {
#if defined(jpn)
    enum { Enum_0202656c_1894 = 0x6ba, Enum_0202656c_1772 = 0x680 };
#else
    enum { Enum_0202656c_1894 = 0x766, Enum_0202656c_1772 = 0x6ec };
#endif
    unsigned char* displayBytes = (unsigned char*)display;
    *(unsigned short*)(displayBytes + Enum_0202656c_1894) = minTurns;
    if (*(unsigned short*)(displayBytes + Enum_0202656c_1894) == 0) return;
    if (*(unsigned short*)(displayBytes + Enum_0202656c_1894) >= 1000) return;
    sprintf((char*)(displayBytes + Enum_0202656c_1772), &data_020ef6d0, minTurns);
}
