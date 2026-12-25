#include <globaldefs.h>

#pragma define_section initcode ".init" RX

extern "C" void func_0208b508(void* arg0);

extern char gWalkingEffects_02108f0c;

// USA: func_020e628c
extern "C" __declspec(initcode) ARM void __sinit_020e628c(void) {
    func_0208b508(&gWalkingEffects_02108f0c);
}
