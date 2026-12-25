#include <globaldefs.h>

#pragma define_section initcode ".init" RX

struct EffectManager_02058704;
extern "C" void InitEffectManager_02058704(EffectManager_02058704*);
extern "C" void func_0205873c(void* arg0);
extern "C" void __register_global_object(int arg0, int arg1, void* arg2);

extern void* gEffectManager_021079ec;
extern void* data_021079e0;

// USA: func_020e5eb4
extern "C" __declspec(initcode) ARM void __sinit_020e5eb4(void) {
    InitEffectManager_02058704((EffectManager_02058704*)&gEffectManager_021079ec);
    __register_global_object((int)&gEffectManager_021079ec, (int)func_0205873c, &data_021079e0);
}
