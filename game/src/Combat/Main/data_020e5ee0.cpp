#include <globaldefs.h>

#pragma define_section initcode ".init" RX

extern "C" void ConstructSoundEffectManager_0205ec2c(void* manager);
extern "C" void func_0205ec30(void* arg0);
extern "C" void __register_global_object(int arg0, int arg1, void* arg2);

extern void* gSoundEffectManager_02108760;
extern void* data_02108754;

// USA: func_020e5ee0
extern "C" __declspec(initcode) ARM void __sinit_020e5ee0(void) {
    ConstructSoundEffectManager_0205ec2c(&gSoundEffectManager_02108760);
    __register_global_object((int)&gSoundEffectManager_02108760, (int)func_0205ec30, &data_02108754);
}
