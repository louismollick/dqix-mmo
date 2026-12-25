#include <globaldefs.h>

struct Struct_0202ee38;
extern "C" void func_020a0db8(struct Struct_0202ee38*, int*, int*, int);

// USA: EaseCameraTargetTo_0202ee58
extern "C" ARM void EaseCameraTargetTo_0202ee58(char* camera, int destination, int stepDivisor) {
    func_020a0db8((struct Struct_0202ee38*)(camera + 0x194), (int*)(camera + 0x10), (int*)destination, stepDivisor);
    *(int*)(camera + 0x168) &= ~0x2;
}
