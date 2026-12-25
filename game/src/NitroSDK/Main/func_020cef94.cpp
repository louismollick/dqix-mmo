#include <globaldefs.h>

extern "C" void BusyWait_020c976c(unsigned int id);
extern "C" int func_020cede0(void);
extern "C" int func_020ce6d0(int arg0, int arg1);
extern "C" int SetScreenPower_020cedc0(int isOn);

// USA: func_020cef94
extern "C" ARM void func_020cef94(void) {
    BusyWait_020c976c(0x360000);
    if (func_020cede0() == 1) return;
    if (func_020ce6d0(2, 0) != 0) {
        do {
            BusyWait_020c976c(0xa3a47);
        } while (func_020ce6d0(2, 0) != 0);
    }
    if (SetScreenPower_020cedc0(1) != 0) return;
    do {
        BusyWait_020c976c(0xa);
    } while (SetScreenPower_020cedc0(1) == 0);
}
