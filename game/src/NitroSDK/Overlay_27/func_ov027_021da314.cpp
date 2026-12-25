#include <globaldefs.h>

extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);
extern "C" void VectorizedInvertedMemcpy(const void* arg0, void* arg1, unsigned int arg2);

struct Struct_ov027_021da314 {
    unsigned int romOffset_0_;
    char* pSourceBase_4_;
    char* pDestinationBase_8_;
    unsigned int size_c_;
};

// USA: func_ov027_021da314
extern "C" ARM void func_ov027_021da314(Struct_ov027_021da314* arg0, unsigned int arg1, unsigned int arg2, int arg3) {
    if (arg1 < 0x4000) arg1 = 0x4000;
    if (arg2 > 0x8000) arg2 = 0x8000;
    if (arg1 < arg0->romOffset_0_) arg1 = arg0->romOffset_0_;
    unsigned int var0 = arg0->romOffset_0_ + arg0->size_c_;
    if (arg2 > var0) arg2 = var0;
    if (arg1 >= arg2) return;
    if (arg3 != 0) {
        VectorizedMemset(arg0->pDestinationBase_8_ + arg1, 0, arg2 - arg1);
        return;
    }
    VectorizedInvertedMemcpy(arg0->pSourceBase_4_ + arg1, arg0->pDestinationBase_8_ + arg1, arg2 - arg1);
}
