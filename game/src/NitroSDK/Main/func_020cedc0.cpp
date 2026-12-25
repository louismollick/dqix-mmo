#include <globaldefs.h>

extern "C" int func_020ceba8(int arg0, int arg1, int arg2, int arg3);

// USA: SetScreenPower_020cedc0
extern "C" ARM int SetScreenPower_020cedc0(int isOn) {
    if (isOn != 1) isOn = 0;
    return func_020ceba8(isOn, 0, 0, 1);
}
