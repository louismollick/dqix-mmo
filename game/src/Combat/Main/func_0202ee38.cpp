#include <globaldefs.h>

struct Struct_0202ee38;
extern "C" void func_020a0db8(struct Struct_0202ee38*, int*, int*, int);

// USA: EaseCameraEyeTo_0202ee38
extern "C" ARM void EaseCameraEyeTo_0202ee38(char* camera, int destination, int stepDivisor) {
    func_020a0db8((struct Struct_0202ee38*)(camera + 0x16c), (int*)(camera + 0x4), (int*)destination, stepDivisor);
}
