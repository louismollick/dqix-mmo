#include <globaldefs.h>

extern char gWirelessHostSettings_02101640;

// USA: func_0202d688
extern "C" ARM void func_0202d688(int arg0) {
    *(int*)(&gWirelessHostSettings_02101640 + 0x8) = arg0;
}
