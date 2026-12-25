#include <globaldefs.h>

struct Struct_020bc180_2 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };
struct Struct_020bc2f0 { char unknown_0_[8]; int elapsed_8_; int duration_c_; };

extern "C" ARM void AdvanceVolumeFade_020c0260(struct Struct_020bc180_2* fade);
extern "C" ARM int IsVolumeFadeFinished_020c0278(struct Struct_020bc2f0* fade);
extern "C" ARM int GetVolumeFadeValue_020c022c(struct Struct_020bc180_2* fade);
extern "C" void func_020d1ff0(int arg0, int arg1, int arg2);

extern "C" void func_020bcf3c(void);

extern char data_0210fd74;
extern char data_0210fdbc;

// USA: func_020bceb4
extern "C" ARM void func_020bceb4(void) {
    char* var0 = &data_0210fdbc;
    if (*(int*)(&data_0210fd74 + 0x48) == 0) {
        return;
    }
    if (*(int*)(var0 + 0x4) != 0) {
        return;
    }
    AdvanceVolumeFade_020c0260((struct Struct_020bc180_2*)(var0 + 0x3c));
    if (*(int*)(var0 + 0x4c) != 0) {
        if (IsVolumeFadeFinished_020c0278((struct Struct_020bc2f0*)(var0 + 0x3c)) != 0) {
            func_020bcf3c();
            return;
        }
    }
    int var1 = GetVolumeFadeValue_020c022c((struct Struct_020bc180_2*)(var0 + 0x3c)) >> 8;
    if (var1 == *(int*)(var0 + 0x50)) {
        return;
    }
    func_020d1ff0(*(int*)(var0 + 0x24), var1, 0);
    *(int*)(var0 + 0x50) = var1;
}
