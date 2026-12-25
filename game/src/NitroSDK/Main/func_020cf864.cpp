#include <globaldefs.h>

extern "C" void BusyWait_020c976c(unsigned int cycles);
extern volatile int data_02111824;

// USA: func_020cf864
/** Waits until the clock has answered. */
extern "C" void func_020cf864(void) {
    while (data_02111824 == 1) BusyWait_020c976c(100);
}
