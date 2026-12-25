#include <globaldefs.h>

#pragma define_section initcode ".init" RX

struct Struct_0208e9f4;
extern "C" ARM void* func_0208f4bc(Struct_0208e9f4*);
extern "C" ARM void* func_0208f4d0(void* arg0);

extern "C" void __register_global_object(int arg0, int arg1, void* arg2);

extern Struct_0208e9f4 gFieldItemSpotMarkers_02109020;
extern int data_02109014;

// USA: func_020e62b4
extern "C" __declspec(initcode) ARM void __sinit_020e62b4(void) {
    func_0208f4bc(&gFieldItemSpotMarkers_02109020);
    __register_global_object((int)&gFieldItemSpotMarkers_02109020, (int)func_0208f4d0, &data_02109014);
}
