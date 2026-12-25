#include <globaldefs.h>

extern "C" void SetZoneFlag_0201bf98(unsigned char* zone, int flagIndex, int isSet);

// USA: func_0201bf84
extern "C" ARM void func_0201bf84(unsigned char* arg0, int arg1) {
    SetZoneFlag_0201bf98(arg0, 2, arg1);
}
