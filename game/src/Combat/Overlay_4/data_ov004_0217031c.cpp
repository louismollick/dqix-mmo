#include <globaldefs.h>

#pragma define_section initcode ".init" RX

extern "C" void* ConstructFollowCamera_ov004_021633e4(void* camera);
extern "C" void* func_ov004_02163408(void* arg0);
extern "C" void __register_global_object(void*, void*, void*);

extern int data_ov004_021708c8;
extern int data_ov004_0217082c;

// USA: func_ov004_0217031c
extern "C" __declspec(initcode) ARM void __sinit_ov004_0217031c(void) {
    ConstructFollowCamera_ov004_021633e4(&data_ov004_021708c8);
    __register_global_object(&data_ov004_021708c8, (void*)func_ov004_02163408, &data_ov004_0217082c);
}
