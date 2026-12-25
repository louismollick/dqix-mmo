#include <globaldefs.h>

struct Struct_0202ed7c;
extern "C" int StartAcceleratedCameraMotion_020a0d6c(struct Struct_0202ed7c*, int*, int*, int, int, int);

// USA: func_0202ed7c
extern "C" ARM int func_0202ed7c(char* arg0, int arg1, int arg2, int arg3, int arg4) {
    return StartAcceleratedCameraMotion_020a0d6c((struct Struct_0202ed7c*)(arg0 + 0x16c), (int*)(arg0 + 0x4), (int*)arg1, arg2, arg3, arg4);
}
