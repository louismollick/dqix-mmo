#include <globaldefs.h>

extern char gClockState_02111818;

// USA: func_020cf854
extern "C" ARM void func_020cf854(int arg0) {
    *(int*)(&gClockState_02111818 + 0x2c) = arg0;
}
