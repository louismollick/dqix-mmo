#include <globaldefs.h>
extern "C" int RequestCurrentDate_020cf08c(int, int, int);

extern char gClockState_02111818;
extern "C" void func_020cf864(void);
extern "C" void func_020cf854(int arg0);

// USA: GetCurrentDate_020cf0fc
extern "C" ARM int GetCurrentDate_020cf0fc(int date) {
    int result = RequestCurrentDate_020cf08c((int)(date), (int)(func_020cf854), (int)(0));
    *(int*)(&gClockState_02111818 + 0x2c) = result;
    if (result == 0) {
        func_020cf864();
    }
    return *(int*)(&gClockState_02111818 + 0x2c);
}
