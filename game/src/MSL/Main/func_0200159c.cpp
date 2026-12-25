#include <globaldefs.h>

extern "C" void func_0200edf4(void);
extern "C" void func_020015e8(int arg0);
extern int gExitState_020f2e60;

// USA: ExitProgram_0200159c
extern "C" ARM void ExitProgram_0200159c(int arg0) {
    if (*(int*)((char*)&gExitState_020f2e60 + 0xc) == 0) {
        func_0200edf4();
        void (*exitHook)(void) = *(void (**)(void))((char*)&gExitState_020f2e60 + 0x4);
        if (exitHook != 0) {
            exitHook();
            *(void (**)(void))((char*)&gExitState_020f2e60 + 0x4) = 0;
        }
    }
    func_020015e8(arg0);
}
