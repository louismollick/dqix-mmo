#include <globaldefs.h>

struct Struct_020bc180_2 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };
extern "C" void StartVolumeFade_020c0204(struct Struct_020bc180_2* fade, int targetVolume, int fadeDuration);
extern "C" void func_020bf1a0(void* arg0);

// USA: func_020bf148
extern "C" ARM void func_020bf148(void* arg0, int arg1) {
    char* var0 = (char*)arg0;
    if (((*(int*)(var0 + 0x110) << 30) >> 31) == 0) { func_020bf1a0(arg0); return; }
    if (arg1 == 0) { func_020bf1a0(arg0); return; }
    StartVolumeFade_020c0204((struct Struct_020bc180_2*)(var0 + 0xe8), 0, arg1);
    *(int*)(var0 + 0x110) |= 0x8;
    *(int*)(var0 + 0x150) = 0;
}
