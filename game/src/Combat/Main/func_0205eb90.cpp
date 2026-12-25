#include <globaldefs.h>


extern "C" void func_0203ac40(void*, int, int, int);

// USA: PlayExtraSoundEffect_0205eb90
extern "C" ARM void PlayExtraSoundEffect_0205eb90(void* manager, int soundEffectIndex, int handle) {
    short soundSet = *(short*)((char*)manager + 0xc4);
    if (soundSet >= 0) {
        func_0203ac40(manager, soundSet, soundEffectIndex, handle);
    }
}
